# Log Processing Service

This is a C++ application that reads a log file in real time and processes logs
using multiple threads on Linux.

## Features
- Reads logs continuously
- Uses two threads (reader and processor)
- Counts log levels (INFO, ERROR, WARNING, DEBUG)
- Writes ERROR logs to error.log
- Graceful shutdown using Ctrl+C
- Runs inside Docker

## Build
```bash
make
