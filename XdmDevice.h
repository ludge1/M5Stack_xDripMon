#ifndef XDMDEVICE_H
#define XDMDEVICE_H

// Single include point for the device layer. M5Stack boards go through M5Unified
// (auto-detect Basic/Fire/Core2); the 1.54" ESP32-S3 boards (Waveshare ESP32-S3-LCD-1.54,
// Spotpear ESP32-S3-LCD-1.54) get a shim that exposes the same `M5` object surface
// (Lcd/BtnA-C/Speaker/Power/Rtc/getBoard/begin/update) plus the few m5:: types the
// sources name, so everything else compiles unchanged for every target.
// Select a shim with -DDEVICE_WS_LCD_154 / -DDEVICE_SP_LCD_154 (Scripts\build.ps1 does).

#if defined(DEVICE_WS_LCD_154) || defined(DEVICE_SP_LCD_154)
  #include "hal_lcd154.h"
#else
  #include <M5Unified.h>
#endif

#endif
