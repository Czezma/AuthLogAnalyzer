#include "utilities.h"
#include "log_reader.h"
#include "log_parser.h"
#include "log_analyzer.h"
#include <iostream>
#include <string>
#include <vector>

int main() {

    // Holds user's
    // choice.
    int choice;

    do {
        std::string logFileName;

        // Display the program name.
        printBar(50);
        centerText("SENTINEL - Authentication Log Analyzer", 50);
        printBar(50);

        displayMenu();

        // Receive user input with built-in input validation.
        choice = getIntegerInput("Please enter a number from the menu choices.\n");

        // Menu choices:
        switch (choice) {

            case 1: {

                // Prompt for file.
                std::cout << "\nPlease enter the log file's name: ";
                std::getline(std::cin, logFileName);

                std::vector<std::string> logLines;

                ReadResult fileReadResult = readLogFile(logFileName, logLines);

                switch (fileReadResult) {

                    case ReadResult::FAILED_TO_OPEN: 
                        std::cout << "The log file failed to open. Please try again.\n";
                        break;

                    case ReadResult::EMPTY_FILE:
                        std::cout << "The log file is empty. Please populate the file with log information and try again.\n";
                        break;

                    case ReadResult::SUCCESS: {

                        // Holds the valid entries
                        std::vector<LogEntry> entries = parseLogLines(logLines);

                        if (entries.empty()) {

                            std::cout << "The list of valid entries is empty. Please try again.\n";
                            break;
                        }

                        std::cout << "Parsed " << entries.size() << " of " << logLines.size() << " entries.\n";

                        // Gather the threshold criteria for log analysis. 
                        int failureThreshold = getPositiveIntegerInput("Please enter the failure threshold.\n");
                        int usernameThreshold = getPositiveIntegerInput("Please enter the attempted usernames threshold.\n");

                        // Analyze valid entries for brute-force and username enumeration, then store the report.
                        AnalysisReport report = analyzeLogs(entries, failureThreshold, usernameThreshold);

                        // Display the analysis summary.
                        std::cout << std::endl;
                        printBar(50);
                        centerText("Log Analysis Summary/Report", 50);
                        printBar(50);

                        std::cout << "\n" << report.totalFailedLogins << " failed logins, " 
                                  << report.totalAcceptedLogins << " accepted logins, and " 
                                  << report.uniqueIPsSeen << " unique IPs identified.\n\n";

                        // Display the suspicious activity
                        printBar(50);
                        centerText("Suspicious Activity Report", 50);
                        printBar(50);
                        std::cout << std::endl;

                        if (report.flaggedIPs.empty()) { std::cout << "No suspicious activity detected.\n"; }

                        for (const IPStats& ipStat : report.flaggedIPs) {

                            std::cout << "Source IP (" << ipStat.ip << ") | " 
                                      << ipStat.failedLoginCount << " failed logins | " 
                                      << ipStat.acceptedLoginCount << " accepted logins.\n";

                            if (ipStat.bruteForce) { std::cout << "Alert: BRUTE FORCE\n"; }

                            if (ipStat.tooManyUsernames) { std::cout << "Alert: USERNAME ENUMERATION / SPRAYING\n"; }

                            if (!ipStat.uniqueUsernames.empty()) {

                                std::cout << "Usernames used: ";

                                for (const std::string& user : ipStat.uniqueUsernames) {

                                    std::cout << user << ", ";
                                }

                                std::cout << std::endl;
                            }

                            std::cout << std::endl;
                        }

                        printBar(50);
                        std::cout << std::endl;
                        break;
                    }
                }
                break;
            }
            case 2:
                sentinelDescription();
                break;

            case 3:
                std::cout << "Exiting program...\n";
                break;
                

            default: 
                std::cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 3);


    return 0;
}