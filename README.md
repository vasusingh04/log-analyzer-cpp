# Log Analyzer & Performance Profiler (C++)

A lightweight, high-performance C++ command-line tool for parsing and analyzing application log files.

The tool processes logs in a streaming fashion, extracts structured information, and produces actionable insights such as log-level counts, average latencies, and the Top-K slowest requests — without loading the entire file into memory.

This project focuses on clean design, defensive parsing, and efficient data structures.

---

## Why this project exists

In real systems, logs are large, messy, and performance-critical.

Average metrics are rarely enough. Engineers care about:
- error frequency
- latency patterns
- worst-case (slowest) requests

This tool answers those questions efficiently while keeping the implementation simple, readable, and scalable.

---

## Features

- Streaming log file processing (handles large files)
- Strict, defensive parsing (malformed lines are skipped safely)
- Log level aggregation (INFO / WARN / ERROR)
- Average latency per module
- Top-K slowest requests using a bounded min-heap
- Clean separation of concerns (CLI, parsing, analytics)

---

## Log format

Each log line must follow this format:

YYYY-MM-DD HH:MM:SS LEVEL MODULE LATENCYms

Example:

2025-01-10 12:32:15 INFO auth 124ms

Malformed or incomplete lines are ignored without crashing the program.

---

## Build instructions

Requirements:
- C++17 compatible compiler (g++ or clang)
- make

Build the project:

make clean  
make

This produces the executable:

loganalyzer

---

## Usage

Run the analyzer with a log file:

./loganalyzer <logfile>

Example:

./loganalyzer data/sample.log

---

## Sample output

=== Log Summary ===

Log Level Counts:  
INFO: 3  
WARN: 1  
ERROR: 2  

Average Latency per Module:  
api: 101.50 ms  
auth: 261.33 ms  
db: 532.00 ms  

Top 3 Slowest Requests:  
db | 532 ms | Fri Jan 10 12:32:18 2025  
auth | 450 ms | Fri Jan 10 12:32:20 2025  
auth | 210 ms | Fri Jan 10 12:32:17 2025  

Parsed 6 / 8 lines successfully.

---

## Design notes

- Files are processed line-by-line to avoid unnecessary memory usage
- A bounded min-heap maintains the Top-K slowest requests in O(N log K) time
- Parsing failures return std::optional instead of throwing
- Headers declare intent; source files contain all logic

---

## Project structure

log-analyzer/  
├── include/  
│   ├── CLI.h  
│   ├── LogEntry.h  
│   ├── LogParser.h  
│   └── LogStats.h  
├── src/  
│   ├── main.cpp  
│   ├── CLI.cpp  
│   ├── LogParser.cpp  
│   └── LogStats.cpp  
├── data/  
│   └── sample.log  
├── Makefile  
└── README.md  

---

## Possible extensions

- CLI flag for configurable Top-K ( --top-k N )
- CSV export for analytics
- Time-windowed error and latency analysis
- Support for multiple log formats

---

## Tech stack

- C++17
- STL (unordered_map, priority_queue, optional)
- File I/O with streaming
- Makefile-based build

---

## Author

Vasu Singh.
