#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H
#include "log_analyzer.h"
#include <ostream>
#include <string>


void writeReport(std::ostream& out, const AnalysisReport& report, const std::string& sourceFile, int parsedCount, int totalLines);

// True if saved, false if the file couldn't be opened.
bool saveReportToFile(const std::string& outputPath, const AnalysisReport& report, const std::string& sourceFile, int parsedCount, int totalLines);

#endif