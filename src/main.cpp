#include <iostream>
#include <fstream>
#include <string>

#include "CLI.h"
#include "LogParser.h"
#include "LogStats.h"

// Entry point.
// This file only wires components together.
// All real logic lives in dedicated classes.
int main(int argc, char* argv[]) {
    try {
        // Parse command-line arguments
        CLI cli(argc, argv);

        // Open the input log file
        std::ifstream file(cli.getLogFile());
        if (!file.is_open()) {
            std::cerr << "Failed to open log file: "
                      << cli.getLogFile() << '\n';
            return 1;
        }

        // Core components
        LogParser parser;
        LogStats stats(3);   // Track top-3 slowest requests

        std::string line;
        long long totalLines  = 0;
        long long parsedLines = 0;

        // Stream the file line-by-line to avoid loading everything into memory
        while (std::getline(file, line)) {
            ++totalLines;

            // Parse the line; skip silently if malformed
            auto entry = parser.parseLine(line);
            if (entry.has_value()) {
                stats.add(entry.value());
                ++parsedLines;
            }
        }

        // Print results (default behavior)
        if (cli.showSummary()) {
            stats.printSummary();
            stats.printTopKSlow();

            std::cout << "\nParsed "
                      << parsedLines << " / "
                      << totalLines << " lines successfully.\n";
        }

    } catch (const std::exception& ex) {
        // Centralized failure path
        std::cerr << "Error: " << ex.what() << '\n';
        std::cerr << "Usage: ./loganalyzer <logfile> [--summary]\n";
        return 1;
    }

    return 0;
}
