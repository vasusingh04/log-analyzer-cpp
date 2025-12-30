#include "LogStats.h"
#include <iostream>
#include <iomanip>

// Comparator for the Top-K heap.
// We keep the *smallest* latency on top so it can be evicted
// when a slower request comes in.
bool SlowCmp::operator()(const SlowEntry& a, const SlowEntry& b) const {
    return a.latency_ms > b.latency_ms;
}

// Initialize stats tracker with a fixed K for Top-K slow requests.
LogStats::LogStats(std::size_t k)
    : K(k) {}

// Consume a single parsed log entry and update all aggregates.
// This function is intentionally hot-path friendly.
void LogStats::add(const LogEntry& entry) {
    // Count log levels
    levelCount[entry.level]++;

    // Aggregate latency per module
    latencySum[entry.module] += entry.latency_ms;
    latencyCount[entry.module]++;

    // Candidate for Top-K slow requests
    SlowEntry s{entry.module, entry.latency_ms, entry.timestamp};

    // Maintain a bounded min-heap of size K
    if (slowHeap.size() < K) {
        slowHeap.push(s);
    } else if (entry.latency_ms > slowHeap.top().latency_ms) {
        slowHeap.pop();
        slowHeap.push(s);
    }
}

// Print high-level aggregated statistics.
// No formatting logic leaks outside this function.
void LogStats::printSummary() const {
    std::cout << "\n=== Log Summary ===\n";

    std::cout << "\nLog Level Counts:\n";
    for (const auto& [level, count] : levelCount) {
        std::cout << "  " << level << ": " << count << '\n';
    }

    std::cout << "\nAverage Latency per Module:\n";
    for (const auto& [module, sum] : latencySum) {
        double avg = static_cast<double>(sum) / latencyCount.at(module);
        std::cout << "  " << module << ": "
                  << std::fixed << std::setprecision(2)
                  << avg << " ms\n";
    }
}

// Print the Top-K slowest requests seen so far.
// The heap is copied so internal state remains untouched.
void LogStats::printTopKSlow() const {
    std::cout << "\nTop " << K << " Slowest Requests:\n";

    auto copy = slowHeap;
    std::vector<SlowEntry> result;

    // Extract heap contents (unordered)
    while (!copy.empty()) {
        result.push_back(copy.top());
        copy.pop();
    }

    // Print from slowest to fastest
    for (auto it = result.rbegin(); it != result.rend(); ++it) {
        std::cout << "  "
                  << it->module << " | "
                  << it->latency_ms << " ms | "
                  << std::ctime(&it->timestamp);
    }
}
