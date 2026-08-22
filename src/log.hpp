#pragma once

#include <Arduino.h>
#include <Print.h>

// Mirrors Serial to RemoteDebug telnet when a client is connected.
class DualPrint : public Print {
public:
  size_t write(uint8_t c) override;
  size_t write(const uint8_t *buffer, size_t size) override;
};

extern DualPrint Log;

void setupRemoteDebug(const char *hostname);
void handleRemoteDebug();
