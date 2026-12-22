// Converts files with the functions and with the .json rules, and compares the results.
//
//     compare_rules <rules folder> <list>        each line of the list: new version, tab, file
//
// Each file is converted by the one step that ends at the new version: complete, only the changes, and with
// the blank fields filled in.  The new file, the messages, and the .rvi and .mvi files must be the same.
#include "core/Transition.h"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <set>
#include <sstream>

static bool read(std::string const &name, std::string &text)
{
    std::ifstream f(name, std::ios::binary);
    if (!f) return false;
    text.assign(std::istreambuf_iterator<char>(f), {});
    return true;
}

static std::string convert(std::string const &from, InputFiles files, ConversionOptions const &options, bool data, std::string const &folder, int (&count)[2])
{
    Transition::rulesFolder = data ? folder : "";
    Messages messages;
    messages.quiet = true;
    std::string result;
    try {
        auto t = Transition::from(from);
        messages.begin(t->title());
        t->convert(files, options, messages);
        if (data) { count[0] += t->rulesFromData; count[1] += t->rulesFromCode; }
        result = files.idf;
    } catch (ConversionStopped const &e) { result = "stopped: " + e.reason; }
    catch (std::exception const &e) { result = std::string("error: ") + e.what(); }
    result += "\n==== rvi\n" + files.rvi.value_or("") + "\n==== mvi\n" + files.mvi.value_or("") + "\n==== messages\n" + messages.errorFile + "\n==== audit\n" + messages.audit;
    arenaReset();
    return result;
}

int main(int argc, char **argv)
{
    if (argc < 3) return 2;
    std::ifstream list(argv[2]);
    std::vector<std::string> const versions = Transition::versions();
    const char *const modes[] = {"full", "diff", "filled"};
    int same = 0, different = 0, count[2] = {0, 0}, seen = 0;
    for (std::string line; std::getline(list, line);) {
        size_t tab = line.find('\t');
        std::string to = line.substr(0, tab), name = line.substr(tab + 1), from;
        for (size_t i = 1; i < versions.size(); ++i) if (versions[i] == to) from = versions[i - 1];
        InputFiles files;
        if (from.empty() || !read(name, files.idf)) { std::printf("cannot use %s\n", line.c_str()); continue; }
        files.path = "x";
        files.macros = name.find(".imf") != std::string::npos;
        std::string const base = name.substr(0, name.find_last_of('.'));
        std::string text;
        if (read(base + ".rviold", text) || read(base + ".rvi", text)) files.rvi = text;
        if (read(base + ".mviold", text) || read(base + ".mvi", text)) files.mvi = text;
        ++seen;
        for (int mode = 0; mode < 3; ++mode) {
            ConversionOptions options;
            options.changesOnly = mode == 1;
            options.leaveBlank = mode != 2;
            std::string a = convert(from, files, options, false, argv[1], count), b = convert(from, files, options, true, argv[1], count);
            if (a == b) { ++same; continue; }
            ++different;
            std::printf("##### %s %s %s\n", to.c_str(), modes[mode], name.c_str());
            std::istringstream p(a), q(b);
            std::string x, y, object;
            for (int shown = 0, n = 1; shown < 4; ++n) {
                bool more = static_cast<bool>(std::getline(p, x)), more2 = static_cast<bool>(std::getline(q, y));
                if (!more && !more2) break;
                if (!more) x = "<end>";
                if (!more2) y = "<end>";
                if (x == y) { if (x.size() > 2 && x[0] == ' ' && x[2] != ' ') object = x; continue; }
                std::printf("  %d in %s\n   code |%s\n   data |%s\n", n, object.c_str(), x.c_str(), y.c_str());
                ++shown;
            }
        }
    }
    std::printf("%d files; conversions: %d the same, %d different; objects converted by data %d, by code %d\n", seen, same, different, count[0], count[1]);
    std::set<std::string> const &used = Transition::rulesUsed;
    std::printf("%d rules used\n", static_cast<int>(used.size()));
    if (argc > 3) {
        std::ofstream f(argv[3]);
        for (std::string const &u : used) f << u << '\n';
    }
    return different ? 1 : 0;
}
