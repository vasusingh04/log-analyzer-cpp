#pragma once

#include <unordered_map>
#include <string>
#include <queue>
#include <vector>
#include <ctime>
#include <cstddef>

#include "LogEntry.h"

// Represents a candidate for the Top-K slow requests.
// Stored in a bounded heap to avoid keeping all log entries.
struct SlowEntry {
    std::string module;
    int latency_ms;
    std::time_t timestamp;
};

// Comparator for the Top-K heap.
// Orders entries by latency so the smallest can be evicted first.
struct SlowCmp {
    bool operator()(const SlowEntry& a, const SlowEntry& b) const;
};

// Collects aggregated statistics from parsed log entries.
// This class owns all analytics logic and remains independent of I/O.
class LogStats {
public:
    // Initialize with a fixed K for Top-K slow request tracking
    explicit LogStats(std::size_t k = 5);

    // Consume a validated log entry and update all statistics
    void add(const LogEntry& entry);

    // Print aggregated counts and average latencies
    void printSummary() const;

    // Print the Top-K slowest requests observed so far
    void printTopKSlow() const;

private:
    // Maximum number of slow requests to track
    std::size_t K;

    // Log level → count
    std::unordered_map<std::string, int> levelCount;

    // Module → cumulative latency
    std::unordered_map<std::string, long long> latencySum;

    // Module → number of requests
    std::unordered_map<std::string, int> latencyCount;

    // Bounded min-heap maintaining the Top-K slowest requests
    std::priority_queue<
        SlowEntry,
        std::vector<SlowEntry>,
        SlowCmp
    > slowHeap;
};
