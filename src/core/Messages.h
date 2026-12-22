// Warnings and errors shown to the user, and the two log files: Transition.audit and <file>.VCpErr.
#pragma once
#include "Text.h"
#include <string>

class Messages
{
public:
    bool quiet = false;           // do not write anything to the console
    std::string audit;            // contents of Transition.audit
    std::string errorFile;        // contents of <file>.VCpErr
    int totalErrors = 0, warnings = 0, severes = 0;

    void begin(std::string programVersion); // start of one version step for one file
    void end(std::string const &filePath);  // summary line, if anything was reported

    void display(std::string_view text);    // progress on the console
    void auditLine(std::string_view text) { audit.append(rtrim(text)); audit += '\n'; }

    // Every message goes to the console and the .VCpErr file, and usually to the audit file too.
    void warning(std::string_view text, bool toAudit = true) { ++warnings; show(" ** Warning ** ", text, toAudit); }
    void severe(std::string_view text, bool toAudit = true) { ++severes; show(" ** Severe  ** ", text, toAudit); }
    void more(std::string_view text, bool toAudit = true) { show(" **   ~~~   ** ", text, toAudit); }
    void note(std::string_view text, bool toAudit = false) { show(" ************* ", text, toAudit); }
    void fatal(std::string_view text, bool toAudit = false);

private:
    std::string programVersion_;
    void show(const char *kind, std::string_view text, bool toAudit);
};
