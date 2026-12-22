#include "Messages.h"
#include <cstdio>

void Messages::begin(std::string programVersion)
{
    programVersion_ = std::move(programVersion);
    totalErrors = warnings = severes = 0;
}

void Messages::display(std::string_view text)
{
    if (!quiet) std::printf(" %.*s\n", static_cast<int>(text.size()), text.data());
}

void Messages::show(const char *kind, std::string_view text, bool toAudit)
{
    if (totalErrors++ == 0) errorFile += "Program Version," + programVersion_ + "\n";
    std::string line = rtrim(std::string(kind) + std::string(text));
    errorFile += "  " + line + "\n";
    if (!quiet) std::printf("%s\n", line.c_str());
    if (toAudit) audit += "  " + line + "\n";
}

void Messages::fatal(std::string_view text, bool toAudit)
{
    show(" **  Fatal  ** ", text, toAudit);
    note("Conversion Terminated--Fatal Error Detected. " + std::to_string(warnings) + " Warning; " + std::to_string(severes) + " Severe Errors");
}

void Messages::end(std::string const &filePath)
{
    if (totalErrors > 0) {
        note("Conversion Completed Successfully-- " + std::to_string(warnings) + " Warning; " + std::to_string(severes) + " Severe Errors");
        display("Error messages saved on " + filePath + ".VCpErr");
    }
    totalErrors = warnings = severes = 0;
}
