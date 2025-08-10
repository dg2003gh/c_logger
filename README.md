# c_logger

A lightweight, easy-to-use C logging header-only library.

!["Messages screenshot"](./screenshots/logging.png)


## Features

- Log messages with levels: `INFO`, `WARN`, `ERROR`, and `DEBUG`.
- Color-coded console output for easy log level identification.
- Optional logging to a file with configurable file path.
- Thread-safe, minimal dependencies (only standard C library).
- Simple macros for logging calls.

## Usage

### Include the header

```c
#include "c_logger.h"
```

### Basic logging calls

```c
c_logger_info("This is an info message: %d", 123);
c_logger_warn("Warning! Low disk space.");
c_logger_error("Error occurred: %s", strerror(errno));
c_logger_debug("Debug data: x=%f", 3.14);
```

### Enable logging to a file

By default, logging to file is disabled. You can enable it and specify a custom file path:

```c
// Enable file logging
c_logger_to_file(true);

// Optionally set a custom log file path
c_logger_file_path("/tmp/my_custom_log.log");

// Log messages will now also be appended to the file
c_logger_info("Logging to file enabled.");
```

## Log Format

Each log entry is printed as:

```
[HH:MM:SS][LEVEL] Your message here
```

- `HH:MM:SS`: current local time.
- `LEVEL`: log level (`INFO`, `WARN`, `ERROR`, `DEBUG`).
- Console output is color-coded:
  - INFO: Green
  - WARN: Yellow
  - ERROR: Red
  - DEBUG: Cyan

## Installation

Simply copy `c_logger.h` into your project and include it where needed. No compilation required since it is header-only.

## API Reference

### Macros for logging

- `c_logger_info(fmt, ...)`  
- `c_logger_warn(fmt, ...)`  
- `c_logger_error(fmt, ...)`  
- `c_logger_debug(fmt, ...)`  

### Configuration

- `void c_logger_to_file(bool enabled)`  
  Enable or disable logging to file.

- `void c_logger_file_path(const char *file_path)`  
  Set the file path for the log file.

## License

MIT License
# c_logger
# c_logger
