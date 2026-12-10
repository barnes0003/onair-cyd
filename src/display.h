#pragma once
#include <string>

// Screen drawing for the sign. All coordinates are for the 320x240 landscape layout.
void displayBegin();                                                     // init TFT, rotation, backlight on
void displayShowState(bool live);                                        // full ON or OFF background
void displayShowStats(const std::string& uptime, const std::string& viewers);  // redraws only the stats lines
void displayShowWarning(bool on);                                        // small dot, top-right corner
void displayShowSetup();                                                 // "connect to OnAirCYD-Setup" screen
