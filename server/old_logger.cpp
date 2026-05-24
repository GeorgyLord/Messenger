// Copyright 2024 BlueBird Team

#include "old_logger.h"  // NOLINT(build/include_subdir)

#include <fstream>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <string>

void write_log(const std::string& message) {
  std::ofstream ofs;

  ofs.open(kLogFileName, std::ofstream::out | std::ofstream::app);
  ofs << return_current_time_and_date() + " :: " + message + "\n";

  ofs.close();
}

std::string return_current_time_and_date() {
  auto now = std::chrono::system_clock::now();
  auto in_time_t = std::chrono::system_clock::to_time_t(now);

  std::stringstream ss;

  ss << std::put_time(std::localtime(&in_time_t), "%d-%m-%Y %X");
  return ss.str();
}
