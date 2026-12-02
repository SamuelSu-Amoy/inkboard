// ============================================================
//  5.83 寸三色墨水屏点亮测试固件
//  屏幕 IC：JD79686（黑白红 648x480）
//  驱动：GxEPD2（GD7965 命令集兼容类 GxEPD2_583c_Z83）
//  基于 GxEPD2 + Adafruit GFX + U8g2 中文字体
// ============================================================
#include <Arduino.h>
#include <SPI.h>
#include "config.h"
#include <GxEPD2_3C.h>
#include <GxEPD2_BW.h>
#include <U8g2_for_Adafruit_GFX.h>

// ============================================================
//  驱动类选择（三色屏用分页缓冲，每页 120 行）
// ============================================================
#if defined(EPD_MODEL_583C_Z83)
GxEPD2_3C<GxEPD2_583c_Z83, 120> epd(
GxEPD2_583c_Z83(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
#define EPD_HAS_COLOR 1
#elif defined(EPD_MODEL_583C)
GxEPD2_3C<GxEPD2_583c, GxEPD2_583c::HEIGHT / 4> epd(
GxEPD2_583c(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
#define EPD_HAS_COLOR 1
#elif defined(EPD_MODEL_583C_GDEQ)
GxEPD2_3C<GxEPD2_583c_GDEQ0583Z31, GxEPD2_583c_GDEQ0583Z31::HEIGHT / 4> epd(
GxEPD2_583c_GDEQ0583Z31(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
#define EPD_HAS_COLOR 1
#elif defined(EPD_MODEL_BW_583T7)
GxEPD2_BW<GxEPD2_583, GxEPD2_583::HEIGHT> epd(
GxEPD2_583(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
#define EPD_HAS_COLOR 0
#else
#error "请在 config.h 中选择一个屏幕型号！"
#endif
U8G2_FOR_ADAFRUIT_GFX u8g2;

// ---------- 状态 ----------
static int   currentPage = 0;
static const int TOTAL_PAGES = 5;
static unsigned long lastRefresh = 0;
static bool  buttonPressed = false;

// ---------- 颜色 ----------
#if EPD_HAS_COLOR
#define CLR_BG   GxEPD_WHITE
#define CLR_FG   GxEPD_BLACK
#define CLR_HL   GxEPD_RED
#else
#define CLR_BG   GxEPD_WHITE
#define CLR_FG   GxEPD_BLACK
#define CLR_HL   GxEPD_BLACK
#endif

// ============================================================
//  工具函数
// ============================================================
static void drawCN(const char* text, int16_t x, int16_t y, uint16_t color, const uint8_t* font) {
u8g2.setFont(font);
u8g2.setForegroundColor(color);
u8g2.setBackgroundColor(CLR_BG);
u8g2.drawUTF8(x, y, text);
}

static void drawCard(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
epd.drawRect(x, y, w, h, color);
epd.drawLine(x, y, x + w, y + h, color);
epd.drawLine(x + w, y, x, y + h, color);
}

// ============================================================
//  页面内容
// ============================================================
static void drawBootInfo() {
epd.fillScreen(CLR_BG);
epd.fillRect(0, 0, EPD_WIDTH, 64, CLR_FG);
epd.setTextColor(CLR_BG);
epd.setTextSize(3);
epd.setCursor(24, 20);
epd.print("E-PAPER 5.83\" TEST");
drawCN("墨水屏点亮测试", 24, 120, CLR_FG, u8g2_font_wqy16_t_gb2312);
drawCN("JD79686 三色驱动", 24, 160, CLR_HL, u8g2_font_wqy12_t_gb2312);
drawCN("分辨率 648 x 480", 24, 195, CLR_FG, u8g2_font_wqy12_t_gb2312);
drawCard(24, 225, EPD_WIDTH - 48, 190, CLR_FG);
drawCN("驱动: GxEPD2 / GD7965 兼容类", 40, 262, CLR_FG, u8g2_font_wqy12_t_gb2312);
drawCN("芯片: ESP32-S3 (N16R8)", 40, 297, CLR_FG, u8g2_font_wqy12_t_gb2312);
drawCN("按键: IO7 短按切页", 40, 332, CLR_FG, u8g2_font_wqy12_t_gb2312);
drawCN("电源: 3.3V / 必须共地", 40, 367, CLR_FG, u8g2_font_wqy12_t_gb2312);
drawCN("能看清文字即说明驱动成功", 24, 445, CLR_HL, u8g2_font_wqy12_t_gb2312);
}

static void drawGraphics() {
epd.fillScreen(CLR_BG);
epd.setTextColor(CLR_FG);
epd.setTextSize(3);
epd.setCursor(24, 30);
epd.print("GRAPHICS TEST");
drawCN("图形绘制测试", 24, 80, CLR_FG, u8g2_font_wqy16_t_gb2312);
epd.fillRect(24, 110, 120, 60, CLR_FG);
epd.drawRect(160, 110, 120, 60, CLR_FG);
epd.fillCircle(340, 140, 30, CLR_FG);
epd.drawCircle(430, 140, 30, CLR_FG);
epd.drawLine(490, 110, 610, 170, CLR_FG);
epd.drawLine(610, 110, 490, 170, CLR_FG);
epd.drawFastHLine(24, 200, EPD_WIDTH - 48, CLR_FG);
drawCN("红色高亮测试", 24, 235, CLR_HL, u8g2_font_wqy12_t_gb2312);
#if EPD_HAS_COLOR
epd.fillRect(24, 250, 180, 60, CLR_HL);
epd.drawRect(220, 250, 180, 60, CLR_HL);
epd.fillCircle(480, 280, 30, CLR_HL);
epd.drawCircle(570, 280, 30, CLR_HL);
#else
drawCN("当前为黑白驱动，无红色", 24, 280, CLR_FG, u8g2_font_wqy12_t_gb2312);
#endif
epd.drawFastHLine(24, 340, EPD_WIDTH - 48, CLR_FG);
drawCN("检查黑色和红色是否都清晰", 24, 380, CLR_FG, u8g2_font_wqy12_t_gb2312);
drawCN("三色屏刷新约需 20 秒，属正常", 24, 420, CLR_FG, u8g2_font_wqy12_t_gb2312);
}

static void drawText() {
epd.fillScreen(CLR_BG);
epd.setTextColor(CLR_FG);
epd.setTextSize(3);
epd.setCursor(24, 30);
epd.print("TEXT & FONT TEST");
drawCN("中文字体测试", 24, 80, CLR_FG, u8g2_font_wqy16_t_gb2312);
drawCN("大字号 - 水墨屏 5.83 寸", 24, 130, CLR_FG, u8g2_font_wqy16_t_gb2312);
drawCN("中字号 - 天气预报 日历 时钟", 24, 175, CLR_HL, u8g2_font_wqy14_t_gb2312);
drawCN("小字号 - 一二三四五六七八九十 年月日", 24, 215, CLR_FG, u8g2_font_wqy12_t_gb2312);
epd.drawFastHLine(24, 245, EPD_WIDTH - 48, CLR_FG);
epd.setTextSize(2);
epd.setCursor(24, 285);
epd.print("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
epd.setCursor(24, 320);
epd.print("abcdefghijklmnopqrstuvwxyz");
epd.setCursor(24, 355);
epd.print("0123456789 !@#$%^&*()_+-=");
drawCN("复刻第一步：先点亮屏幕，确认接线正确", 24, 405, CLR_FG, u8g2_font_wqy12_t_gb2312);
drawCN("第二步：再移植原固件的页面和联网功能", 24, 440, CLR_FG, u8g2_font_wqy12_t_gb2312);
}

static void drawInvert() {
epd.fillScreen(CLR_FG);
epd.setTextColor(CLR_BG);
epd.setTextSize(4);
epd.setCursor(24, 60);
epd.print("INVERT TEST");
u8g2.setFont(u8g2_font_wqy16_t_gb2312);
u8g2.setForegroundColor(CLR_BG);
u8g2.setBackgroundColor(CLR_FG);
u8g2.drawUTF8(24, 130, "反色显示测试");
epd.fillRect(24, 160, 200, 120, CLR_BG);
epd.fillCircle(340, 220, 60, CLR_BG);
u8g2.setFont(u8g2_font_wqy12_t_gb2312);
u8g2.drawUTF8(24, 330, "检查黑色区域是否均匀、有无残影或坏点");
u8g2.drawUTF8(24, 370, "按 IO7 切换到下一页");
}

static void drawColorBar() {
epd.fillScreen(CLR_BG);
epd.setTextColor(CLR_FG);
epd.setTextSize(3);
epd.setCursor(24, 30);
epd.print("COLOR TEST");
drawCN("三色显示测试", 24, 80, CLR_FG, u8g2_font_wqy16_t_gb2312);
epd.fillRect(24, 120, 190, 100, CLR_FG);
#if EPD_HAS_COLOR
epd.fillRect(229, 120, 190, 100, CLR_HL);
#endif
epd.fillRect(434, 120, 190, 100, CLR_BG);
epd.drawRect(434, 120, 190, 100, CLR_FG);
drawCN("黑色", 90, 250, CLR_FG, u8g2_font_wqy12_t_gb2312);
#if EPD_HAS_COLOR
drawCN("红色", 295, 250, CLR_HL, u8g2_font_wqy12_t_gb2312);
#endif
drawCN("白色", 500, 250, CLR_FG, u8g2_font_wqy12_t_gb2312);
epd.drawFastHLine(24, 290, EPD_WIDTH - 48, CLR_FG);
drawCN("若三色都正常，屏幕驱动完全可用", 24, 330, CLR_FG, u8g2_font_wqy14_t_gb2312);
drawCN("接下来可以移植 Web 后台和天气页面", 24, 380, CLR_HL, u8g2_font_wqy12_t_gb2312);
drawCN("复刻进度：硬件验证阶段", 24, 420, CLR_FG, u8g2_font_wqy12_t_gb2312);
}

// ============================================================
//  页面调度
// ============================================================
static void showPage(int page) {
Serial.printf("[INFO] 刷新页面 %d/%d\n", page + 1, TOTAL_PAGES);
epd.setFullWindow();
epd.firstPage();
do {
switch (page) {
case 0: drawBootInfo();  break;
case 1: drawGraphics();  break;
case 2: drawText();      break;
case 3: drawInvert();    break;
case 4: drawColorBar();  break;
default: drawBootInfo(); break;
}
} while (epd.nextPage());
Serial.println("[INFO] 刷新完成");
}

// ============================================================
//  初始化
// ============================================================
void setup() {
Serial.begin(115200);
delay(300);
Serial.println("\n========================================");
Serial.println("  5.83 inch 3-Color E-Paper Test v1.0");
Serial.println("  IC: JD79686 / 648x480");
Serial.println("========================================");

// ★ 关键修复：显式初始化 SPI 引脚
//   GxEPD2 构造函数只接 CS/DC/RST/BUSY，SCK/MOSI 必须由 SPI.begin 指定。
//   S3 上 MISO=-1 会回落到 GPIO13(=DC)，所以用 dummy 脚 21。
Serial.printf("[SPI] SCK=%d MISO=%d MOSI=%d CS=%d\n",
              PIN_SPI_SCK, PIN_SPI_MISO, PIN_SPI_MOSI, PIN_EPD_CS);
SPI.begin(PIN_SPI_SCK, PIN_SPI_MISO, PIN_SPI_MOSI, PIN_EPD_CS);

pinMode(PIN_BUTTON, INPUT_PULLUP);
#if PIN_LED >= 0
pinMode(PIN_LED, OUTPUT);
digitalWrite(PIN_LED, LOW);
#endif

Serial.println("[INFO] 正在初始化屏幕...");
epd.init(0, true, 10);
epd.setRotation(0);
u8g2.begin(epd);

showPage(0);
lastRefresh = millis();
Serial.println("[INFO] 初始化完成。按 IO7 切页。");
}

void loop() {
if (digitalRead(PIN_BUTTON) == LOW && !buttonPressed) {
buttonPressed = true;
delay(80);
currentPage = (currentPage + 1) % TOTAL_PAGES;
Serial.printf("[KEY] 切换到页面 %d\n", currentPage + 1);
showPage(currentPage);
lastRefresh = millis();
#if PIN_LED >= 0
digitalWrite(PIN_LED, HIGH);
delay(100);
digitalWrite(PIN_LED, LOW);
#endif
}
if (digitalRead(PIN_BUTTON) == HIGH && buttonPressed) {
buttonPressed = false;
}
if (millis() - lastRefresh > TEST_PAGE_INTERVAL_MS) {
currentPage = (currentPage + 1) % TOTAL_PAGES;
Serial.printf("[AUTO] 自动切换到页面 %d\n", currentPage + 1);
showPage(currentPage);
lastRefresh = millis();
}
delay(20);
}
