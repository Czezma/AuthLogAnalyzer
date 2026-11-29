#include "utilities.h"
#include "log_reader.h"
#include "log_parser.h"
#include "log_analyzer.h"
#include "report_generator.h"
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
        std::cout << std::endl;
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

                        // Gather the threshold criteria for log analysis. 
                        int failureThreshold = getPositiveIntegerInput("Please enter the failure threshold.\n");
                        int usernameThreshold = getPositiveIntegerInput("Please enter the attempted usernames threshold.\n");

                        // Analyze valid entries for brute-force and username enumeration, then store the report.
                        AnalysisReport report = analyzeLogs(entries, failureThreshold, usernameThreshold);

                        // Write the report.
                        writeReport(std::cout, report, logFileName, static_cast<int>(entries.size()), static_cast<int>(logLines.size()));

                        std::string saveToFileChoice, saveFileName;

                        std::cout << "Save the report to a file? (y/n): ";
                        std::getline(std::cin, saveToFileChoice);

                        if (saveToFileChoice == "y" || saveToFileChoice == "Y" ) {

                            std::cout << "Please enter the file name to save to: ";
                            std::getline(std::cin, saveFileName);
                            
                            if (saveFileName.empty()) { 
                                
                                std::cout << "Save file name cannot be empty. Please try again.\n"; 
                                break;
                            }
                            
                            // If the save report is successful,
                            if (saveReportToFile(saveFileName, report, logFileName, static_cast<int>(entries.size()), static_cast<int>(logLines.size()))) {
                                
                                std::cout << "\nReport has been successfully saved to " << saveFileName << ".\n\n";
                            } else {

                                std::cout << "\nReport failed to save to " << saveFileName << ". Please try again.\n\n";
                            }
                        }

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