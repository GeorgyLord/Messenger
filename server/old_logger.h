// Copyright 2026 BlueBird Team

#pragma once

#include <iostream>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <string>
#include <fstream>

#define LOG_FILE_NAME "log.txt"

enum LogLevel {
    LOG_DEBUG = 0,
    LOG_INFO = 1,
    LOG_WARN = 2,
    LOG_ERROR = 3
};

// Новая функция
void write_log(const std::string& message, LogLevel level);

// Старая функция
inline void write_log(const std::string& message) {
    write_log(message, LOG_DEBUG);
}

std::string return_current_time_and_date();
