// Converts files and writes one line with a checksum of the result for each, to compare two versions of the program.
//
//     snapshot <list> <output>         each line of the list: new version, tab, file
//     snapshot <list> <output> <text>  also writes every result with <text> in its line to the console
//
// Each file is converted by the one step that ends at the new version: complete, only the changes, and with
// the blank fields filled in.  The checksum covers the new file, the messages, and the .rvi and .mvi files.
#include "core/Transition.h"
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>

static bool read(std::string const &name, std::string &text)
{
    std::ifstream f(name, std::ios::binary);
    if (!f) return false;
    text.assign(std::istreambuf_iterator<char>(f), {});
    return true;
}

static std::string convert(std::string const &from, InputFiles files, ConversionOptions const &options)
{
    Messages messages;
    messages.quiet = true;
    std::string stopped;
    try {
        auto t = Transition::from(from);
        messages.begin(t->title());
        t->convert(files, options, messages);
    } catch (ConversionStopped const &e) {
        stopped = "stopped: " + e.reason;
        files.idf.clear();
    } catch (std::exception const &e) {
        stopped = std::string("error: ") + e.what();
        files.idf.clear();
    }
    arenaReset();
    return stopped + files.idf + "\n==== rvi\n" + files.rvi.value_or("") + "\n==== mvi\n" + files.mvi.value_or("") + "\n==== messages\n" +
           messages.errorFile + "\n==== audit\n" + messages.audit;
}

int main(int argc, char **argv)
{
    if (argc < 3) return 2;
    std::ifstream list(argv[1]);
    std::ofstream output(argv[2], std::ios::binary);
    std::vector<std::string> const versions = Transition::versions();
    const char *const modes[] = {"full", "diff", "filled"};
    int conversions = 0, errors = 0;
    for (std::string line; std::getline(list, line);) {
        size_t const tab = line.find('\t');
        std::string const to = line.substr(0, tab), name = line.substr(tab + 1);
        std::string from, text;
        for (size_t i = 1; i < versions.size(); ++i)
            if (versions[i] == to) from = versions[i - 1];
        InputFiles files;
        if (from.empty() || !read(name, files.idf)) {
            std::printf("cannot use %s\n", line.c_str());
            ++errors;
            continue;
        }
        files.path = "x";
        files.macros = name.find(".imf") != std::string::npos;
        std::string const base = name.substr(0, name.find_last_of('.'));
        if (read(base + ".rviold", text) || read(base + ".rvi", text)) files.rvi = text;
        if (read(base + ".mviold", text) || read(base + ".mvi", text)) files.mvi = text;
        for (int mode = 0; mode < 3; ++mode) {
            ConversionOptions options;
            options.changesOnly = mode == 1;
            options.leaveBlank = mode != 2;
            std::string const result = convert(from, files, options);
            if (result.compare(0, 7, "error: ") == 0) ++errors;
            std::uint64_t sum = 14695981039346656037u; // FNV-1a
            for (unsigned char c : result) sum = (sum ^ c) * 1099511628211u;
            char checksum[20];
            std::snprintf(checksum, sizeof checksum, "%016llx", static_cast<unsigned long long>(sum));
            std::string const id = to + " " + modes[mode] + " " + name;
            output << checksum << ' ' << id << '\n';
            if (argc > 3 && id.find(argv[3]) != std::string::npos) std::printf("######## %s\n%s", id.c_str(), result.c_str());
            ++conversions;
        }
    }
    std::printf("%d conversions, %d errors\n", conversions, errors);
    return errors ? 1 : 0;
}
