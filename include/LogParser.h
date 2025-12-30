#pragma once

#include <string>
#include <optional>
#include "LogEntry.h"

/*
Responsible for parsing a single log line into a LogEntry.
Returns std::nullopt if the line is malformed.
*/
class LogParser {
public:
    std::optional<LogEntry> parseLine(const std::string& line) const;
};
