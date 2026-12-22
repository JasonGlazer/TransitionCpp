// Transition: converts EnergyPlus input files to a newer version.
#include "core/Transition.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>

static const char *const usage =
    "Transition [options] <file> [full|diff] [units: yes|no] [keep blanks: yes|no]\n"
    "\n"
    "Converts an EnergyPlus input file to a newer version.  The result replaces the file, and is also saved\n"
    "with \"new\" added to the extension; the original is kept with \"old\" added.\n"
    "\n"
    "  <file>          .idf or .imf file (an .rvi and .mvi file with the same name are converted too),\n"
    "                  or a text file with a list of files, one per line\n"
    "  full | diff     write all objects, or only the ones that changed (diff works for one version step)\n"
    "  units           add the units to the names of the fields (default: yes)\n"
    "  keep blanks     no: fill in the default value for blank fields (default: yes)\n"
    "\n"
    "  --to <version>    version to convert to, for example 9.6 (default: the latest)\n"
    "  --from <version>  version to start from (default: what the file says)\n"
    "  --save-steps      also save the file after each version step, as <name>_V<version>.idf\n"
    "  --rules <folder>  read the .json files of data/rules from this folder, to try a change without building\n"
    "  --quiet           do not show anything but problems with the command\n"
    "  --list            show the versions this program knows\n";

namespace {

struct Settings
{
    std::string from, to;
    bool saveSteps = false;
    ConversionOptions options;
};

bool readFile(std::string const &name, std::string &text)
{
    std::FILE *f = std::fopen(name.c_str(), "rb");
    if (!f) return false;
    std::fseek(f, 0, SEEK_END);
    text.resize(std::ftell(f));
    std::fseek(f, 0, SEEK_SET);
    text.resize(std::fread(&text[0], 1, text.size(), f));
    std::fclose(f);
    return true;
}

bool writeFile(std::string const &name, std::string const &text, const char *mode = "w") // text mode: CR LF line ends on Windows
{
    std::FILE *f = std::fopen(name.c_str(), mode);
    if (!f) {
        std::fprintf(stderr, "Cannot write %s\n", name.c_str());
        return false;
    }
    std::fwrite(text.data(), 1, text.size(), f);
    return std::fclose(f) == 0;
}

// "9", "9.0", "9.0.0" and "9.0.0.001" all mean 9.0.0.  Returns a blank if there is no such version.
std::string fullVersion(std::string const &text)
{
    int p[3] = {0, 0, 0}, n = 0;
    for (char c : text) {
        if (c == '.') ++n;
        else if (c < '0' || c > '9') break;
        else if (n < 3) p[n] = p[n] * 10 + (c - '0');
    }
    std::string start = std::to_string(p[0]) + "." + std::to_string(p[1]) + ".";
    std::vector<std::string> all = Transition::versions();
    for (std::string const &v : all) if (v == start + std::to_string(p[2])) return v;
    for (std::string const &v : all) if (v == start + "0") return v;
    return {};
}

// The version in the Version object, or a blank.
std::string versionInFile(std::string_view text)
{
    std::string token;
    bool isVersion = false;
    for (size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (c == '!') {
            i = text.find('\n', i);
            if (i == std::string_view::npos) break;
        } else if (c == ',' || c == ';') {
            if (isVersion) return ltrim(token);
            isVersion = c == ',' && same(ltrim(token), "VERSION");
            token.clear();
            if (c == ',' && !isVersion) { // go to the next object
                for (++i; i < text.size() && text[i] != ';'; ++i) {
                    if (text[i] == '!') i = std::min(text.find('\n', i), text.size());
                }
            }
        } else token += c == '\n' || c == '\r' || c == '\t' ? ' ' : c;
    }
    return {};
}

bool convertFile(std::string const &name, Settings const &settings, Messages &messages, bool appendAudit)
{
    size_t dot = name.find_last_of('.');
    std::string extension = dot == std::string::npos ? "idf" : lower(name.substr(dot + 1));
    std::string fullName = dot == std::string::npos ? name + ".idf" : name;
    InputFiles files;
    files.path = fullName.substr(0, fullName.find_last_of('.'));
    files.macros = extension == "imf";
    bool isIdf = extension == "idf" || extension == "imf";
    std::string original, text;
    if (!readFile(fullName, original)) {
        std::printf(" File not found=%s\n", fullName.c_str());
        messages.auditLine(" File not found=" + fullName);
        return false;
    }
    if (isIdf) files.idf = original;
    if (readFile(files.path + ".rvi", text)) files.rvi = text;
    if (readFile(files.path + ".mvi", text)) files.mvi = text;
    InputFiles const before = {files.path, files.macros, {}, files.rvi, files.mvi};

    std::string from = settings.from, latest = Transition::versions().back(), to = settings.to.empty() ? latest : settings.to;
    if (from.empty()) {
        std::string found = isIdf ? versionInFile(files.idf) : std::string();
        from = found.empty() ? std::string() : fullVersion(found);
        if (from.empty()) {
            std::string text = found.empty() ? "There is no Version object in " + fullName : "Unknown version " + found + " in " + fullName;
            std::printf(" %s. Use --from to tell which version it is.\n", text.c_str());
            messages.auditLine(" " + text);
            return false;
        }
    }

    std::vector<std::string> all = Transition::versions();
    auto first = std::find(all.begin(), all.end(), from), last = std::find(all.begin(), all.end(), to);
    if (first >= last) {
        std::printf(" %s is already at version %s\n", fullName.c_str(), from.c_str());
        messages.auditLine(" " + fullName + " is already at version " + from);
        return true;
    }
    if (settings.options.changesOnly && last - first > 1) {
        std::printf(" Showing only the differences works for one version step at a time; use --from and --to.\n");
        return false;
    }

    messages.errorFile.clear();
    bool converted = false, stopped = false;
    for (auto step = first; step != last && !stopped; ++step) {
        std::unique_ptr<Transition> transition = Transition::from(*step);
        ConversionOptions options = settings.options;
        options.fieldNames = step + 1 == last || settings.saveSteps;
        messages.begin(transition->title());
        messages.display(transition->title());
        messages.auditLine(transition->title());
        messages.auditLine(appendAudit || step != first ? " Appending to previous Transition.audit" : " Starting new Transition.audit");
        messages.auditLine(options.changesOnly ? " Will create new IDFs with Diff only" : " Will create new full IDFs");
        messages.auditLine(options.units ? " Will create new IDF lines with units where applicable" : " New IDF lines will not include units");
        messages.auditLine(options.leaveBlank ? " Will create new IDF lines leaving blank incoming fields as blank (no default fill)"
                                              : " New IDF lines will have blank fields filled with defaults as applicable");
        messages.display("Processing IDF -- " + fullName);
        messages.auditLine(" Processing IDF -- " + fullName);
        if (dot == std::string::npos) messages.auditLine(" ..assuming file extension of .idf");
        if (files.macros) messages.warning("Note: IMF file being processed.  No guarantee of perfection.  Please check new file carefully.");
        try {
            if (transition->convert(files, options, messages)) converted = true;
            messages.end(files.path);
        } catch (ConversionStopped const &) {
            messages.end(files.path);
            stopped = true;
        }
        transition.reset();
        arenaReset();
        if (settings.saveSteps && !stopped) writeFile(files.path + "_V" + *(step + 1) + "." + extension, files.idf);
    }

    if (!messages.errorFile.empty()) writeFile(files.path + ".VCpErr", messages.errorFile);
    if (stopped) {
        std::printf(" %s was not converted, see %s.VCpErr\n", fullName.c_str(), files.path.c_str());
        return false;
    }
    if (!converted) return true;
    bool good = true;
    auto save = [&](std::string const &ext, std::string const &oldText, std::string const &newText) {
        std::string file = files.path + "." + ext;
        good = writeFile(file + "old", oldText, "wb") && writeFile(file + "new", newText) && writeFile(file, newText) && good;
    };
    if (settings.options.changesOnly) {
        if (isIdf) good = writeFile(files.path + "." + extension + "dif", files.idf);
    } else if (isIdf) save(extension, original, files.idf);
    if (files.rvi) save("rvi", *before.rvi, *files.rvi);
    if (files.mvi) save("mvi", *before.mvi, *files.mvi);
    return good;
}

} // namespace

static int run(int argc, char **argv)
{
    Settings settings;
    Messages messages;
    std::vector<std::string> words;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto version = [&](std::string &v) {
            v = i + 1 < argc ? fullVersion(argv[++i]) : std::string();
            if (!v.empty()) return;
            std::fprintf(stderr, "%s needs a version; --list shows the ones this program knows\n", a.c_str());
            std::exit(2);
        };
        if (a == "--from") version(settings.from);
        else if (a == "--to") version(settings.to);
        else if (a == "--save-steps") settings.saveSteps = true;
        else if (a == "--quiet") messages.quiet = true;
        else if (a == "--rules" && i + 1 < argc) Transition::rulesFolder = argv[++i];
        else if (a == "--list") {
            for (std::string const &v : Transition::versions()) std::printf("%s\n", v.c_str());
            return 0;
        } else if (a.compare(0, 2, "--") == 0) {
            std::fputs(usage, a == "--help" ? stdout : stderr);
            return a == "--help" ? 0 : 2;
        } else words.push_back(a);
    }
    if (words.empty() || words.size() > 4) {
        std::fputs(usage, stderr);
        return 2;
    }
    auto starts = [&](size_t i, char c) { return words.size() > i && upperChar(words[i][0]) == c; };
    settings.options.changesOnly = starts(1, 'D');
    settings.options.units = words.size() < 3 || starts(2, 'Y');
    settings.options.leaveBlank = words.size() < 4 || starts(3, 'Y');

    // The version updater that comes with EnergyPlus sets this to collect the messages of several runs.
    const char *several = std::getenv("MULTIPLETRANSITIONS");
    bool append = several && upperChar(several[0]) == 'Y';

    std::string const &name = words[0];
    size_t dot = name.find_last_of('.');
    std::string extension = dot == std::string::npos ? "" : lower(name.substr(dot + 1));
    bool good = true;
    if (extension == "idf" || extension == "imf" || extension == "rvi" || extension == "mvi") good = convertFile(name, settings, messages, append);
    else {
        std::ifstream list(name);
        if (!list) {
            std::printf(" No file=%s\n", name.c_str());
            messages.auditLine(" No file=" + name);
            good = false;
        } else messages.auditLine(" ListProcessing with file=" + name);
        for (std::string line; std::getline(list, line);) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            line = ltrim(line);
            if (!line.empty() && line[0] != '!') good = convertFile(line, settings, messages, append) && good;
        }
    }
    writeFile("Transition.audit", messages.audit, append ? "a" : "w");
    return good ? 0 : 1;
}

int main(int argc, char **argv)
{
    try {
        return run(argc, argv);
    } catch (std::exception const &e) { // a mistake in data/rules
        std::fprintf(stderr, "Transition stopped: %s\n", e.what());
        return 3;
    }
}
