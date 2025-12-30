#pragma once

#include <string>

/*
Parses command-line arguments and exposes user intent.
*/
class CLI {
public:
    CLI(int argc, char* argv[]);

    const std::string& getLogFile() const;
    bool showSummary() const;

private:
    std::string logFile;
    bool summaryRequested = false;
};
