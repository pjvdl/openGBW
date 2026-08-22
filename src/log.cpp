#include "log.hpp"

#include <RemoteDebug.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

static RemoteDebug Debug;
static SemaphoreHandle_t logMutex = nullptr;

static void lockLog() {
  if (logMutex != nullptr) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
  }
}

static void unlockLog() {
  if (logMutex != nullptr) {
    xSemaphoreGive(logMutex);
  }
}

size_t DualPrint::write(uint8_t c) {
  lockLog();
  Serial.write(c);
  if (Debug.isConnected()) {
    Debug.write(c);
  }
  unlockLog();
  return 1;
}

size_t DualPrint::write(const uint8_t *buffer, size_t size) {
  lockLog();
  Serial.write(buffer, size);
  if (Debug.isConnected()) {
    Debug.write(buffer, size);
  }
  unlockLog();
  return size;
}

DualPrint Log;

void setupRemoteDebug(const char *hostname) {
  if (logMutex == nullptr) {
    logMutex = xSemaphoreCreateMutex();
  }

  Debug.begin(hostname);
  Debug.setSerialEnabled(false);
  Debug.setResetCmdEnabled(true);
  Debug.showDebugLevel(false);
  Debug.showProfiler(false);
  Debug.showColors(false);
  Debug.showRaw(true);
}

void handleRemoteDebug() {
  lockLog();
  Debug.handle();
  unlockLog();
}
