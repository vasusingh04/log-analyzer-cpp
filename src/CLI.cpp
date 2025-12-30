#include "CLI.h"

#include <stdexcept>

// Minimal command-line parser.
// Assumes a single positional argument (log file path)
// and a small set of optional flags.
CLI::CLI(int argc, char* argv[]) {
    // At least one argument (log file) is required
    if (argc < 2) {
        throw std::runtime_error("No log file provided");
    }

    // First positional argument is treated as the log file path
    logFile = argv[1];

    // Parse supported flags
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--summary") {
            summaryRequested = true;
        }
    }

    // Default behavior: show summary if no explicit flags are given
    if (!summaryRequested) {
        summaryRequested = true;
    }
}

// Return the resolved log file path
const std::string& CLI::getLogFile() const {
    return logFile;
}

// Whether summary output should be printed
bool CLI::showSummary() const {
    return summaryRequested;
}
