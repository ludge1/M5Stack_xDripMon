#ifndef _HAL_LCD154_H
#define _HAL_LCD154_H
#if defined(DEVICE_WS_LCD_154) || defined(DEVICE_SP_LCD_154)

// 1.54" 240x240 ESP32-S3 "AI" boards - two near-twins with different pin maps:
//
//  DEVICE_WS_LCD_154  Waveshare ESP32-S3-LCD-1.54 / ESP32-S3-Touch-LCD-1.54 (SKU 33866-33869):
//                     ESP32-S3R8, 16 MB flash, 8 MB octal PSRAM, 1.54" 240x240 ST7789 IPS on
//                     4-wire SPI, CST816 touch (touch SKUs), ES8311 codec + NS4150B amp,
//                     QMI8658 IMU, microSD on SDMMC (4-bit), PLUS/PWR/BOOT buttons, battery
//                     header with a BAT_EN power latch, native USB.
//                     https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.54
//  DEVICE_SP_LCD_154  Spotpear ESP32-S3-LCD-1.54 "MUMA" N16R8 (touch / no-touch, battery /
//                     no-battery variants; sold on AliExpress as "DeepSeek XiaoZhi AI 1.54
//                     inch LCD N16R8"): same chip class and panel, CST816D touch on its own
//                     I2C bus, ES8311 codec, microSD on SDMMC (1-bit), BOOT button only,
//                     power hold on GPIO3. https://spotpear.com/wiki/ESP32-S3-AI-1.54-inch-LCD-Display-TouchScreen-N16R8-muma-DeepSeek.html
//
// Same port as M5_NightscoutMon's hal_lcd154 (where the shim strategy originated): the
// sketch keeps drawing its unchanged 320x240 landscape UI into an offscreen LGFX_Sprite and
// a background task composes it scaled exactly 0.75x (320x240 -> 240x180, letterboxed with
// 30-pixel black bands top and bottom) into a 240x240 frame pushed whole to the panel at
// 10 Hz. Everything is driven by M5GFX's own LovyanGFX classes (Bus_SPI + Panel_ST7789 +
// Light_PWM + Touch_CST816S) - no extra library.
//
// Buttons: the bottom thirds of the touch surface act as BtnA/B/C exactly as on
// Core2/CoreS3, and the physical buttons are OR-ed in (Waveshare: BOOT = A, PLUS = B,
// PWR = C; Spotpear: BOOT = A). Touch.isEnabled() is always true, so the sketch gives its
// 2-second CONFIG window at boot on the non-touch SKUs as well (press BOOT during it).
//
// Power: no PMIC. Battery level comes from the on-board divider on an ADC pin; power-off
// releases the board's power latch (cuts the battery) and falls back to deep sleep when
// running from USB (BOOT, or PWR on the Waveshare, wakes it up).
//
// xDripMon flavour: no SD card use, but the buttons also report clicks/holds and the
// Power/Rtc/getBoard surface returns the m5:: types the sources name (defined below).

#include <Arduino.h>
#include <M5GFX.h>                            // lgfx::LGFX_Sprite/LGFX_Device + fonts + Bus_SPI/Light_PWM
#include <lgfx/v1/panel/Panel_ST7789.hpp>
#include <lgfx/v1/touch/Touch_CST816S.hpp>

// ---- Pin maps -------------------------------------------------------------------------
#if defined(DEVICE_WS_LCD_154)
  // docs.waveshare.com/ESP32-S3-Touch-LCD-1.54 + github.com/waveshareteam/ESP32-S3-Touch-LCD-1.54
  #define LCD154_NAME        "WS-LCD154"
  #define LCD154_LCD_CS       21
  #define LCD154_LCD_SCK      38
  #define LCD154_LCD_MOSI     39
  #define LCD154_LCD_DC       45
  #define LCD154_LCD_RST      40
  #define LCD154_LCD_BL       46
  #define LCD154_BL_INVERT    false      // active high
  #define LCD154_SPI_MODE     3
  #define LCD154_TP_I2C_PORT  0          // CST816 shares the Wire bus with codec + IMU
  #define LCD154_TP_SDA       42
  #define LCD154_TP_SCL       41
  #define LCD154_TP_RST       47
  #define LCD154_TP_INT       48
  #define LCD154_I2C_SDA      42         // Wire: ES8311 (0x18), ES7210 (0x40), QMI8658 (0x6B), CST816 (0x15)
  #define LCD154_I2C_SCL      41
  #define LCD154_PA_EN         7         // NS4150B amplifier enable
  #define LCD154_I2S_MCLK      8
  #define LCD154_I2S_BCLK      9
  #define LCD154_I2S_LRCK     10
  #define LCD154_I2S_DOUT     12         // ESP -> codec DSDIN
  #define LCD154_BTN_A         0         // BOOT (KEY_MINUS)
  #define LCD154_BTN_B         4         // PLUS
  #define LCD154_BTN_C         5         // PWR
  #define LCD154_PWR_HOLD      2         // BAT_EN: HIGH keeps the battery switched on
  #define LCD154_BAT_ADC       1         // battery / 3
  #define LCD154_BAT_DIV       3.0f
  #define LCD154_CHG_PIN       3         // CHG_STAT, open-drain, LOW while charging
  #define LCD154_CHG_ACTIVE    LOW
  #define LCD154_WAKE_PIN      5         // PWR button wakes from deep sleep
#else
  // Spotpear wiki pin table + xiaozhi-esp32 main/boards/spotpear/sp-esp32-s3-1.54-muma/config.h
  #define LCD154_NAME        "SP-LCD154"
  #define LCD154_LCD_CS        5
  #define LCD154_LCD_SCK       4
  #define LCD154_LCD_MOSI      2
  #define LCD154_LCD_DC       47
  #define LCD154_LCD_RST      38
  #define LCD154_LCD_BL       42
  #define LCD154_BL_INVERT    true       // active LOW
  #define LCD154_SPI_MODE     0
  #define LCD154_TP_I2C_PORT  1          // CST816D on its own bus (Wire1)
  #define LCD154_TP_SDA       11
  #define LCD154_TP_SCL        7
  #define LCD154_TP_RST        6
  #define LCD154_TP_INT       12
  #define LCD154_I2C_SDA      15         // Wire: ES8311 (0x18), QMI8658
  #define LCD154_I2C_SCL      14
  #define LCD154_PA_EN        46
  #define LCD154_I2S_MCLK     16
  #define LCD154_I2S_BCLK      9
  #define LCD154_I2S_LRCK     45
  #define LCD154_I2S_DOUT      8         // ESP -> codec DIN
  #define LCD154_BTN_A         0         // BOOT
  #define LCD154_BTN_B        -1         // (the PLUS key's GPIO is not documented)
  #define LCD154_BTN_C        -1         // no PWR key: the side switch is the EN line
  #define LCD154_PWR_HOLD      3         // HIGH keeps the board powered from the battery
  #define LCD154_BAT_ADC       1         // ADC1_CH0; the vendor firmware maps raw counts to %
  #define LCD154_BAT_DIV       2.0f      // divider ratio is not documented: 1:2 assumed for the voltage read-out
  #define LCD154_CHG_PIN      41         // HIGH while charging (vendor firmware)
  #define LCD154_CHG_ACTIVE    HIGH
  #define LCD154_WAKE_PIN      0         // BOOT wakes from deep sleep
#endif

#define LCD154_ES8311_ADDR  0x18
#define LCD154_TP_ADDR      0x15

// Panel native size and the sketch's UI size. 240x180 = exactly 0.75 * 320x240.
#define LCD154_PANEL_W     240
#define LCD154_PANEL_H     240
#define LCD154_UI_W        320
#define LCD154_UI_H        240
#define LCD154_UI_ZOOM     0.75f
#define LCD154_UI_TOP      30          // (240 - 180) / 2 letterbox band

#define LCD154_BL_LEDC_CHANNEL 7       // sketch's vibration uses LEDC channel 14 - no clash

// The sketch's UI: any drawing API it uses comes straight from LGFX_Sprite.
// Only rotation, brightness and invert need device-specific handling.
class LCD154_Lcd : public lgfx::LGFX_Sprite {
public:
  // cfg.display_rotation carries M5-panel values 1/3/5/7 ("buttons down/up" x mirror).
  // The UI sprite is landscape-native, so those map to sprite rotations 0/2/4/6.
  void setRotation(uint_fast8_t r) { lgfx::LGFX_Sprite::setRotation(r & ~1u); }
  void setBrightness(uint8_t b);      // backlight PWM via the LGFX device
  void invertDisplay(bool i);         // panel command, forwarded to the device under the gfx mutex
};

// M5Unified Button_Class semantics, as far as the sources use them: wasPressed (press edge),
// wasClicked (released before the hold time), wasHold (held HOLD_MS, once), pressedFor(ms).
class LCD154_Button {
public:
  void setRawState(bool pressed, uint32_t ms);
  bool wasPressed()  { bool e = _pressEdge; _pressEdge = false; return e; }
  bool wasClicked()  { bool e = _clickEdge; _clickEdge = false; return e; }
  bool wasHold()     { bool e = _holdEdge;  _holdEdge  = false; return e; }
  bool isPressed()   { return _stable; }
  bool pressedFor(uint32_t ms) { return _stable && (millis() - _pressStart) >= ms; }
private:
  bool _raw = false, _stable = false;
  bool _pressEdge = false, _clickEdge = false, _holdEdge = false, _holdSent = false;
  uint32_t _lastChange = 0, _pressStart = 0;
  static const uint32_t DEBOUNCE_MS = 20;
  static const uint32_t HOLD_MS = 500;     // M5Unified default
};

class LCD154_Touch {
public:
  bool isEnabled() { return true; }   // also on no-touch SKUs: keeps the boot-time CONFIG window
  uint8_t getCount();
};

class LCD154_Speaker {
public:
  void setVolume(uint8_t v) { _volume = v; }
  void tone(uint16_t freq, uint32_t duration_ms);
  bool isPlaying();
  void mute();
private:
  uint8_t _volume = 128;
  friend class LCD154_M5;
};

// The m5:: names the sources use, with M5Unified's values.
namespace m5 {
  struct Power_Class {
    enum is_charging_t { is_discharging = 0, is_charging = 1, charge_unknown = 2 };
  };
  enum board_t { board_unknown = 0, board_M5Stack = 1, board_M5StackCore2 = 2, board_lcd154 = 200 };
  struct rtc_date_t { int16_t year = 2000; int8_t month = 1; int8_t date = 1; int8_t weekDay = 0; };
  struct rtc_time_t { int8_t hours = 0; int8_t minutes = 0; int8_t seconds = 0; };
  struct rtc_datetime_t { rtc_date_t date; rtc_time_t time; };
}

class LCD154_Power {
public:
  int32_t getBatteryLevel();   // % from the battery ADC, -1 when no battery is seen (sketch hides the icon)
  int  getBatteryVoltage();    // mV
  m5::Power_Class::is_charging_t isCharging();
  void powerOff();             // release the power latch (battery) / deep sleep (USB)
};

// No RTC on these boards: the clock lives in the ESP32's system time only (like Basic/Fire).
class LCD154_Rtc {
public:
  bool isEnabled() { return false; }
  m5::rtc_datetime_t getDateTime() { return m5::rtc_datetime_t(); }
  void setDateTime(const m5::rtc_datetime_t &) {}
};

struct LCD154_Config {
  bool clear_display = true;
  bool internal_spk  = true;
};

class LCD154_M5 {
public:
  LCD154_Config config() { return LCD154_Config(); }
  void begin(const LCD154_Config &cfg);
  void update();                             // touch + physical buttons -> BtnA/B/C
  m5::board_t getBoard() { return m5::board_t::board_lcd154; }   // neither Basic/Fire nor Core2: LedStrip keeps off its pins

  LCD154_Lcd  Lcd;
  LCD154_Lcd  &Display = Lcd;
  LCD154_Button BtnA, BtnB, BtnC;
  LCD154_Touch  Touch;
  LCD154_Speaker Speaker;
  LCD154_Power   Power;
  LCD154_Rtc     Rtc;
};

extern LCD154_M5 M5;

// The display/SD pins of these boards overlap every Grove pin the LED strip menu offers:
// LedStrip.cpp keeps the strip hardware off when this is defined.
#define XDM_NO_LED_STRIP 1

#endif // DEVICE_WS_LCD_154 || DEVICE_SP_LCD_154
#endif // _HAL_LCD154_H
