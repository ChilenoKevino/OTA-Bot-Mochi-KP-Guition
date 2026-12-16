/** @file guition-4848s040.h @brief Hardware profile; preserve verified wiring and persistent identities. */
#pragma once
#define MOCHI_BOARD_NAME "GUITION 4848S040"
#define MOCHI_BOARD_ID "guition-4848s040"
#define MOCHI_BATTERY_EMPTY_PERCENT 0
#define MOCHI_BATTERY_FULL_PERCENT 100
#define MOCHI_IMU_CALIBRATION_ID 4
#define MOCHI_DISPLAY_ST7789 0
#define MOCHI_DISPLAY_CO5300 0
#define MOCHI_DISPLAY_ST7701 1
#define MOCHI_TOUCH_GT911 1
#define MOCHI_HAS_AXP2101 0
#define MOCHI_HAS_ES8311 0
#define MOCHI_HAS_I2S_AMP 1
#define MOCHI_HAS_SD_AUDIO 0
#define MOCHI_POWER_LATCH 0
#define MOCHI_POWER_NONE 1
#define MOCHI_PANEL_EXPANDER 0
#define MOCHI_CHRONOS_SCREEN CS_410x494_200_RTF
#define MOCHI_PANEL_OFFSET_X 0
#define MOCHI_PANEL_OFFSET_Y 0
#define MOCHI_OTA_MARKER "MOCHI-OTA-v1:guition-4848s040:16m-v1:END"
#define MOCHI_OTA_FILENAME "mochi-guition-4848s040-app.bin"
#define MOCHI_DEFAULT_MOOD 254	/* KP_RACER: a fresh install wakes up as Kevin's character. */
#define MOCHI_FACE_LOCK 254	/* KP_RACER only in a fresh install's library; the owner can re-enable faces. */
// ST7701S initialisation bus: a software SPI whose lines are shared with the
// microSD slot (SCK/MOSI double as TF_CLK/MCU_MOSI). The panel reset is an RC
// network on the board, not an MCU GPIO.
#define LCD_CS     39  /**< ST7701S init-bus chip select */
#define LCD_SCK    48  /**< ST7701S init-bus clock */
#define LCD_MOSI   47  /**< ST7701S init-bus data */
#define LCD_RST    -1  /**< No MCU reset: RC power-on reset */
#define LCD_BL     38  /**< Backlight driver control (BL_CTR), PWM capable */
// RGB panel signals, ST7701S 480x480 RGB565. Pin order and porch timings are
// the GFX library's own ESP32-4848S040 device definition, cross-checked
// against the factory schematic.
#define LCD_DE     18  /**< RGB data enable */
#define LCD_VSYNC  17  /**< RGB vertical sync */
#define LCD_HSYNC  16  /**< RGB horizontal sync */
#define LCD_PCLK   21  /**< RGB pixel clock */
#define LCD_R0     11
#define LCD_R1     12
#define LCD_R2     13
#define LCD_R3     14
#define LCD_R4     0
#define LCD_G0     8
#define LCD_G1     20
#define LCD_G2     3
#define LCD_G3     46
#define LCD_G4     9
#define LCD_G5     10
#define LCD_B0     4
#define LCD_B1     5
#define LCD_B2     6
#define LCD_B3     7
#define LCD_B4     15
#define LCD_HSYNC_POLARITY 1
#define LCD_HSYNC_FRONT_PORCH 10
#define LCD_HSYNC_PULSE_WIDTH 8
#define LCD_HSYNC_BACK_PORCH 50
#define LCD_VSYNC_POLARITY 1
#define LCD_VSYNC_FRONT_PORCH 10
#define LCD_VSYNC_PULSE_WIDTH 8
#define LCD_VSYNC_BACK_PORCH 20
#define LCD_PCLK_ACTIVE_NEG 0
#define LCD_RGB_SPEED 12000000
#ifndef LCD_WIDTH
#define LCD_WIDTH  480 /**< LCD width in pixels */
#endif
#ifndef LCD_HEIGHT
#define LCD_HEIGHT 480 /**< LCD height in pixels */
#endif
#define TP_RST     -1  /**< Touch reset shares the board RC reset net */
#define TP_INT     -1  /**< Not read by the firmware; the GT911 is polled */
#define TP_SDA     19  /**< Touch SDA (I2C data) */
#define TP_SCL     45  /**< Touch SCL (I2C clock) */
#define IIC_SDA    19  /**< Generic I2C SDA: the touch bus is the only bus */
#define IIC_SCL    45  /**< Generic I2C SCL */
// No QMI8658 IMU and no PCF85063 RTC are fitted. The defines keep the
// shared-bus contract; the drivers probe and report the devices missing.
#define QMI_SDA    19
#define QMI_SCL    45
#define RTC_SDA    19
#define RTC_SCL    45
#define RTC_INT    -1  /**< No RTC interrupt line */
#define USB_DN     -1  /**< USB-C feeds the CH340 UART; native USB is not wired */
#define USB_DP     -1
#define UART_TX    43  /**< UART0 TX via CH340C */
#define UART_RX    44  /**< UART0 RX via CH340C */
#define BUZZER     -1  /**< No buzzer: the NS4168 I2S amplifier is the sound backend */
#define I2S_BCK_IO 1   /**< NS4168 bit clock, via jumper R23 (factory schematic) */
#define I2S_WS_IO  2   /**< NS4168 LRCLK, via jumper R22 */
#define I2S_DO_IO  40  /**< NS4168 data in, via jumper R21 */
#define SYS_EN     -1  /**< No MCU power latch: charger IC and slide switch own power */
#define SYS_OUT    -1
#define BAT_ADC    -1  /**< No battery divider: readings settle on NOT MEASURED */
#define BOOT_BUTTON 0  /**< Board BOOT key on GPIO0; runtime page shortcut only. */
