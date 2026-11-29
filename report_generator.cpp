#include "report_generator.h"
#include "utilities.h"
#include <iostream>
#include <fstream>

void writeReport(std::ostream& out, const AnalysisReport& report, const std::string& sourceFile, int parsedCount, int totalLines) {

    // Display the analysis summary.
    out << std::endl;
    printBar(50, out);
    centerText("Log Analysis Summary/Report", 50, out);
    printBar(50, out);
    out << std::endl;
    
    out << "Source File: " << sourceFile << "\n";
    out << "Parsed " << parsedCount << " of " << totalLines << " lines.\n";

    out << "\n" << report.totalFailedLogins << " failed logins, " 
    << report.totalAcceptedLogins << " accepted logins, and " 
    << report.uniqueIPsSeen << " unique IPs identified.\n\n";

    // Display the suspicious activity
    printBar(50, out);
    centerText("Suspicious Activity Report", 50, out);
    printBar(50, out);
    out << std::endl;

    if (report.flaggedIPs.empty()) { out << "No suspicious activity detected.\n\n"; }

    for (const IPStats& ipStat : report.flaggedIPs) {

        out << "Source IP (" << ipStat.ip << ") | " 
        << ipStat.failedLoginCount << " failed logins | " 
        << ipStat.acceptedLoginCount << " accepted logins.\n";

        if (ipStat.bruteForce) { out << "Alert: BRUTE FORCE\n"; }

        if (ipStat.tooManyUsernames) { out << "Alert: USERNAME ENUMERATION / SPRAYING\n"; }

        if (!ipStat.uniqueUsernames.empty()) {

            bool first = true;

            out << "Usernames used: ";

            for (const std::string& user : ipStat.uniqueUsernames) {

                if (!first) 
                    out << ", ";
                
                out << user;

                first = false;
            }

            out << std::endl;
        }

        out << std::endl;
    }

    printBar(50, out);
    out << std::endl;
}

// True if saved, false if the file couldn't be opened.
bool saveReportToFile(const std::string& outputPath, const AnalysisReport& report, const std::string& sourceFile, int parsedCount, int totalLines) {

    std::ofstream outFile(outputPath);

    if (!outFile.is_open()) { return false; }

    writeReport(outFile, report, sourceFile, parsedCount, totalLines);

    // Confirm writing did
    // not hit an I/O error.
    return outFile.good();
}