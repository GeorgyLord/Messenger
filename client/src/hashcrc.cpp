// Copyright 2026 BlueBird Team

#include "hashcrc.h"  // NOLINT

HashCRC::HashCRC(QObject* parent) : QObject(parent) {}

constexpr std::array<std::uint32_t, 256> generate_crc32_table() {
  std::array<std::uint32_t, 256> table{};

  for (std::uint32_t i = 0; i < 256; i++) {
    std::uint32_t crc = i;

    for (std::uint32_t j = 0; j < 8; j++) {
      crc = (crc >> 1) ^ ((crc & 1) ? 0xEDB88320 : 0);  // Стандартный полином
    }
    table[i] = crc;
  }
  return table;
}

// Расчет CRC32 для блока файла общего доступа (все байты блока в строке)
std::uint32_t HashCRC::calculate_crc32(const QString& data) {
  static const auto table = generate_crc32_table();
  std::uint32_t crc = 0xFFFFFFFF;
  QByteArray bytes = data.toUtf8();

  for (unsigned char byte : bytes) {
    crc = (crc >> 8) ^ table[(crc ^ byte) & 0xFF];
  }

  return crc ^ 0xFFFFFFFF;
}

// Расчет CRC32 для блока файла общего доступа (байты блока в буфере "data";
// число байт - в аргументе "length")
std::uint32_t HashCRC::calculate_crc32_incremental(const char* data,
                                                   std::size_t length,
                                                   std::uint32_t previous_crc) {
  static const auto table = generate_crc32_table();
  std::uint32_t crc = previous_crc ^ 0xFFFFFFFF;

  for (std::size_t i = 0; i < length; i++) {
    crc = (crc >> 8) ^ table[(crc ^ (std::uint8_t)data[i]) & 0xFF];
  }

  return crc ^ 0xFFFFFFFF;
}
