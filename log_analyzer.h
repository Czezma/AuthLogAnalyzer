#ifndef LOG_ANALYZER_H
#define LOG_ANALYZER_H
#include "log_parser.h"
#include <vector>
#include <set>
#include <string>

// Holds the facts about 
// one IP address.
struct IPStats {

    std::string ip;

    int failedLoginCount = 0;

    int acceptedLoginCount = 0; 

    std::set<std::string> uniqueUsernames; 

    // Two rules it trips.
    bool bruteForce = false;

    bool tooManyUsernames = false;
};

// The overall report.
struct AnalysisReport {

    int totalFailedLogins = 0;

    int totalAcceptedLogins = 0;

    int uniqueIPsSeen = 0;

    std::vector<IPStats> flaggedIPs;
};

// Analyzes the parsed logs, with a failure and username threshold. If tripped, it will count towards suspicious.
AnalysisReport analyzeLogs(const std::vector<LogEntry>& entries, int failureThreshold, int usernameThreshold);

#endif