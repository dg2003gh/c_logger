#ifndef C_LOGGER_H
#define C_LOGGER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define C_LOGGER_COLOR_RESET "\x1b[0m"
#define C_LOGGER_COLOR_INFO "\x1b[32m"  // Green
#define C_LOGGER_COLOR_WARN "\x1b[33m"  // Yellow
#define C_LOGGER_COLOR_ERROR "\x1b[31m" // Red
#define C_LOGGER_COLOR_DEBUG "\x1b[36m" // Cyan

#define C_LOGGER_DEFAULT_FILE_PATH "/var/logs/c_logger_default.log";

#define c_logger_info(...) c_logger_msg(C_LOGGER_INFO, __VA_ARGS__)
#define c_logger_warn(...) c_logger_msg(C_LOGGER_WARN, __VA_ARGS__)
#define c_logger_error(...) c_logger_msg(C_LOGGER_ERROR, __VA_ARGS__)
#define c_logger_debug(...) c_logger_msg(C_LOGGER_DEBUG, __VA_ARGS__)

typedef enum {
  C_LOGGER_INFO,
  C_LOGGER_WARN,
  C_LOGGER_ERROR,
  C_LOGGER_DEBUG
} C_LOGGER_LOGLEVEL_TYPE;

static inline bool *c_logger_to_file_ptr(void) {
  static bool enabled = false;
  return &enabled;
}

static inline char *c_logger_file_path_ptr(void) {
  static char path[64] = C_LOGGER_DEFAULT_FILE_PATH;
  return path;
}

// INFO: Enable logging to file
static inline void c_logger_to_file(bool enabled) {
  *c_logger_to_file_ptr() = enabled;
}

// INFO: Define logging file path
static inline void c_logger_file_path(const char *file_path) {
  strncpy(c_logger_file_path_ptr(), file_path, 63);
  c_logger_file_path_ptr()[63] = '\0';
}

static inline const char *c_logger_timestamp(void) {
  static char buffer[9];
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d", t->tm_hour, t->tm_min,
           t->tm_sec);
  return buffer;
}

static inline const char *c_logger_color(C_LOGGER_LOGLEVEL_TYPE level) {
  switch (level) {
  case C_LOGGER_INFO:
    return C_LOGGER_COLOR_INFO;
  case C_LOGGER_WARN:
    return C_LOGGER_COLOR_WARN;
  case C_LOGGER_ERROR:
    return C_LOGGER_COLOR_ERROR;
  case C_LOGGER_DEBUG:
    return C_LOGGER_COLOR_DEBUG;
  default:
    return C_LOGGER_COLOR_RESET;
  }
}

static inline const char *c_logger_level(C_LOGGER_LOGLEVEL_TYPE level) {
  switch (level) {
  case C_LOGGER_INFO:
    return "INFO";
  case C_LOGGER_WARN:
    return "WARN";
  case C_LOGGER_ERROR:
    return "ERROR";
  case C_LOGGER_DEBUG:
    return "DEBUG";
  default:
    return "LOG";
  }
}

static inline bool c_logger_write_into_file(C_LOGGER_LOGLEVEL_TYPE level,
                                            const char *message) {
  FILE *file = fopen(c_logger_file_path_ptr(), "a");
  if (!file)
    return false;

  fprintf(file, "[%s][%s] %s\n", c_logger_timestamp(), c_logger_level(level),
          message);
  fclose(file);
  return true;
}

static inline void c_logger_msg(C_LOGGER_LOGLEVEL_TYPE level, const char *fmt,
                                ...) {
  FILE *out = (level == C_LOGGER_ERROR) ? stderr : stdout;

  fprintf(out, "%s[%s][%s]%s ", c_logger_color(level), c_logger_timestamp(),
          c_logger_level(level), C_LOGGER_COLOR_RESET);

  va_list args;
  va_start(args, fmt);
  vfprintf(out, fmt, args);
  va_end(args);

  fprintf(out, "\n");
  fflush(out);

  if (*c_logger_to_file_ptr()) {
    char message[1024];
    va_start(args, fmt);
    vsnprintf(message, sizeof(message), fmt, args);
    va_end(args);

    c_logger_write_into_file(level, message);
  }
}

#ifdef __cplusplus
}
#endif

#endif // C_LOGGER_H
