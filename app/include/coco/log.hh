#pragma once

namespace coco {

enum class log_level {
    ERROR,
    WARN,
    INFO,
    DEBUG,
};

void log_init();
void log_setlevel(log_level level);
void log_write(log_level level, const char *fmt, ...) __attribute__((format(printf, 2, 3)));

#define LOG_ERROR(...) log_write(log_level::ERROR, __VA_ARGS__)
#define LOG_WARN(...)  log_write(log_level::WARN, __VA_ARGS__)
#define LOG_INFO(...)  log_write(log_level::INFO, __VA_ARGS__)
#define LOG_DEBUG(...) log_write(log_level::DEBUG, __VA_ARGS__)

} // namespace coco

