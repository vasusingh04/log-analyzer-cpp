#pragma once

#include <string>
#include <ctime>

/*
Represents a single parsed log entry.

Example log line:
2025-01-10 12:32:15 INFO auth 124ms
*/
struct LogEntry {
    std::time_t timestamp;   // seconds since epoch
    std::string level;       // INFO, WARN, ERROR
    std::string module;      // auth, db, api, etc.
    int latency_ms;          // request latency in milliseconds
};
