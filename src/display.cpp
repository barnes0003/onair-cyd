#include "display.h"

#include <TFT_eSPI.h>

#include "assets/bg_off.h"
#include "assets/bg_on.h"
#include "assets/stat_font.h"

namespace {

TFT_eSPI tft;
TFT_eSprite stats(&tft);

// Stats area: must match STATS_BOX in tools/make_backgrounds.py (blank white there).
constexpr int STATS_X = 136, STATS_Y = 178, STATS_W = 184, STATS_H = 58;
// Text is right-aligned to this x, on these baselines (screen coordinates, from the mockups).
constexpr int TEXT_RIGHT = 305, UPTIME_BASELINE = 201, VIEWERS_BASELINE = 226;

constexpr int WARN_X = 313, WARN_Y = 7, WARN_R = 4;

std::string lastUptime, lastViewers;

}  // namespace

void displayBegin() {
  tft.init();
  tft.setRotation(1);
  tft.setSwapBytes(true);  // background arrays are plain RGB565
  tft.fillScreen(TFT_WHITE);

  stats.setColorDepth(16);
  stats.createSprite(STATS_W, STATS_H);
  stats.setFreeFont(&StatFont);
  stats.setTextColor(TFT_BLACK);
  stats.setTextDatum(R_BASELINE);
}

void displayShowState(bool live) {
  tft.pushImage(0, 0, 320, 240, live ? bg_on : bg_off);
  // The background wipes the stats, so force the next displayShowStats to redraw.
  lastUptime.clear();
  lastViewers.clear();
}

void displayShowStats(const std::string& uptime, const std::string& viewers) {
  if (uptime == lastUptime && viewers == lastViewers) return;
  lastUptime = uptime;
  lastViewers = viewers;

  // Draw into an off-screen sprite, then push it in one go (no flicker).
  stats.fillSprite(TFT_WHITE);
  const std::string up = "Uptime: " + uptime;
  const std::string vc = "Viewer Count:  " + viewers;
  stats.drawString(up.c_str(), TEXT_RIGHT - STATS_X, UPTIME_BASELINE - STATS_Y);
  stats.drawString(vc.c_str(), TEXT_RIGHT - STATS_X, VIEWERS_BASELINE - STATS_Y);
  stats.pushSprite(STATS_X, STATS_Y);
}

void displayShowWarning(bool on) {
  if (on) {
    tft.fillCircle(WARN_X, WARN_Y, WARN_R, TFT_ORANGE);
  } else {
    tft.fillRect(WARN_X - WARN_R - 1, 0, 2 * WARN_R + 3, WARN_Y + WARN_R + 2, TFT_WHITE);
  }
}

void displayShowSetup() {
  tft.fillScreen(TFT_WHITE);
  tft.setTextColor(TFT_BLACK, TFT_WHITE);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Connect to Wi-Fi", 160, 70, 4);
  tft.setTextColor(TFT_RED, TFT_WHITE);
  tft.drawString("OnAirCYD-Setup", 160, 115, 4);
  tft.setTextColor(TFT_BLACK, TFT_WHITE);
  tft.drawString("on your phone to set up the sign.", 160, 165, 2);
  tft.drawString("Hold the screen 5 sec any time to reopen setup.", 160, 190, 2);
}
