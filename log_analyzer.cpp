#include "log_analyzer.h"
#include <unordered_map> // Faster Big O (O(1)) than <map> (log_n)

// Analyzes the parsed logs, with a failure and username threshold. If tripped, it will count towards suspicious.
AnalysisReport analyzeLogs(const std::vector<LogEntry>& entries, int failureThreshold, int usernameThreshold) {

    AnalysisReport report;

    // Pairs individual IPs and their stats together.
    std::unordered_map<std::string, IPStats> ipMap;

    // Going through each entry,
    for (const LogEntry& entry : entries) {

        // Reference to the IP's stats.
        IPStats& stats = ipMap[entry.ipAddress];

        stats.ip = entry.ipAddress;

        if (entry.status == AuthStatus::FAILED) {

            // Add one to the fail counters.
            stats.failedLoginCount++;
            report.totalFailedLogins++;

            // Log the username.
            stats.uniqueUsernames.insert(entry.username);
        } 

        if (entry.status == AuthStatus::ACCEPTED) {

            // Add one to success counters.
            stats.acceptedLoginCount++;
            report.totalAcceptedLogins++;
        }
    }

    // To evaluate the thresholds for each IP.
    for (auto& [ip, stats] : ipMap) {

        // Brute force if threshold is met.
        if (failureThreshold > 0 && stats.failedLoginCount >= failureThreshold) { stats.bruteForce = true; }

        // Username enumeration if threshold is met.
        if (usernameThreshold > 0 && static_cast<int>(stats.uniqueUsernames.size()) >= usernameThreshold) { stats.tooManyUsernames = true; }

        // Push flagged IPs into the vector.
        if (stats.bruteForce || stats.tooManyUsernames) { report.flaggedIPs.push_back(stats); }

    }

    // Gather the unique IP seen in the logs.
    report.uniqueIPsSeen = static_cast<int>(ipMap.size());

    // Return the entire report.
    return report;
}