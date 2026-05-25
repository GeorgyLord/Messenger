// Copyright 2026 BlueBird Team

#include "server/old_logger.h"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>

// Текущий уровень логирования
static LogLevel current_log_level = LOG_DEBUG;

std::string level_to_string(LogLevel level) {
    switch (level) {
        case LOG_DEBUG: return "DEBUG";
        case LOG_INFO: return "INFO";
        case LOG_WARN: return "WARN";
        case LOG_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

void write_log(const std::string& message, LogLevel level) {
    if (level < current_log_level) return;

    std::ofstream ofs(LOG_FILE_NAME, std::ofstream::out | std::ofstream::app);
    if (!ofs.is_open()) return;

    ofs << return_current_time_and_date()
        << " [" << level_to_string(level) << "] "
        << message
        << std::endl;

    ofs.close();
}

std::string return_current_time_and_date() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);

    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %X");
    return ss.str();
}
