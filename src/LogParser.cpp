#include "LogParser.h"

#include <sstream>
#include <iomanip>
#include <cctype>

// This parser is intentionally strict.
// Any deviation from the expected format results in a skipped line.
//
// Expected format:
// YYYY-MM-DD HH:MM:SS LEVEL MODULE LATENCYms
// Example:
// 2025-01-10 12:32:15 INFO auth 124ms
std::optional<LogEntry> LogParser::parseLine(const std::string& line) const {
    std::istringstream iss(line);

    std::string date;
    std::string time;
    std::string level;
    std::string module;
    std::string latencyStr;

    // Tokenize the line; fail fast if the structure is incomplete
    if (!(iss >> date >> time >> level >> module >> latencyStr)) {
        return std::nullopt;
    }

    // Parse timestamp using a fixed format.
    // This avoids manual string slicing and catches invalid times.
    std::tm tm{};
    std::istringstream ts(date + " " + time);
    ts >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");
    if (ts.fail()) {
        return std::nullopt;
    }

    // Latency must end with "ms"; anything else is treated as malformed
    if (latencyStr.size() < 3 ||
        latencyStr.substr(latencyStr.size() - 2) != "ms") {
        return std::nullopt;
    }

    // Strip the "ms" suffix and convert to integer
    int latency = 0;
    try {
        latency = std::stoi(latencyStr.substr(0, latencyStr.size() - 2));
    } catch (...) {
        return std::nullopt;
    }

    // Construct a validated log entry
    LogEntry entry;
    entry.timestamp  = std::mktime(&tm);
    entry.level      = level;
    entry.module     = module;
    entry.latency_ms = latency;

    return entry;
}
