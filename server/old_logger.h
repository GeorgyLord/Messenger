// Copyright 2024 BlueBird Team

#pragma once

#include <chrono>
#include <sstream>
#include <iomanip>
#include <string>
#include <fstream>

const char kLogFileName[] = "log.txt";

void write_log(const std::string& message);
std::string return_current_time_and_date();
