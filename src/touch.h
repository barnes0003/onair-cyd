#pragma once

// XPT2046 resistive touch. Only "is the screen being pressed" is needed (for the 5 s hold),
// so there's no calibration.
void touchBegin();
bool touchPressed();
