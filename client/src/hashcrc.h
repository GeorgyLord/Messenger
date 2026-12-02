// Copyright 2026 BlueBird Team

#ifndef CLIENT_APP_APP_HASHCRC_H_
#define CLIENT_APP_APP_HASHCRC_H_

#include <QObject>
#include <array>
#include <cstdint>
#include <string>

class HashCRC : public QObject {
  Q_OBJECT

 public:
  explicit HashCRC(QObject* parent = nullptr);

  Q_INVOKABLE uint32_t calculate_crc32(const QString& data);
  Q_INVOKABLE uint32_t calculate_crc32_incremental(const char* data,
                                                   size_t length,
                                                   uint32_t previous_crc = 0);
};

#endif  // CLIENT_APP_APP_HASHCRC_H_
