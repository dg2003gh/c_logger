#include "../clogger.h"

int main(void) {
  c_logger_to_file(true);
  c_logger_file_path("my_log.log");

  c_logger_error("it is too simple to be used in C");
  c_logger_warn("it is too simple to be used in C");
  c_logger_info("it is too simple to be used in C");
  c_logger_debug("it is too simple to be used in C");
}
