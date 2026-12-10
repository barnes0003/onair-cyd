#pragma once

// On-board RGB LED (active LOW: R=GPIO4, G=GPIO16, B=GPIO17).
void ledBegin();              // all off
void ledSetLive(bool live);   // green while live, off otherwise
