# OnAirCYD

A desk sign for a Twitch streaming studio, built on an ESP32-2432S028R "Cheap Yellow Display"
(2.8" 320x240 touchscreen). It's bread themed: **"The oven is ON"** while the channel is live
(with stream uptime and viewer count) and **"The oven is OFF"** when it isn't.
It checks Twitch on its own every 30 seconds; nobody has to touch it.

## What it does

- **ON**: oven with bread baking, green **ON**, `Uptime: 2h05m`, `Viewer Count: 1,234`, RGB LED green.
- **OFF**: empty oven, red **OFF**, `---` for both stats, LED off.
- **Orange dot** (top-right): the last Twitch check failed. It clears after the next good check.
  If checks keep failing for 5 minutes, the sign switches to OFF so it never sticks on ON.
- **Setup screen**: shown on first boot, or after holding the screen for 5 seconds.

## Build and flash

Uses [PlatformIO](https://platformio.org/). From this folder:

```
pio run -e cyd -t upload
pio device monitor -e cyd
```

| Environment | Use for |
|---|---|
| `cyd` | Default (ILI9341 display driver). Works on the USB-C "ESP32-32E" board. |
| `cyd-2usb` | Two-USB boards (USB-C + micro-USB, marked ESP32-2432S028): ILI9341 with color inversion on. Use this if `cyd` shows inverted colors. |
| `cyd-st7789` | Boards with an ST7789 display, if `cyd` shows a blank or wrong-colored screen. |
| `native` | Unit tests for the logic in `lib/core` (`pio test -e native`). |

Notes:
- `platform = espressif32@6.9.0` is pinned on purpose: TFT_eSPI doesn't build on the 3.x core.
- The touch library comes from GitHub; the registry release lacks `begin(SPIClass&)`.
- If the picture doesn't fill the screen after flashing over other firmware, unplug the board
  for a few seconds and plug it back in (the display has no hardware reset line).

## First-time setup (from a phone)

1. Power the sign. It shows **Connect to Wi-Fi OnAirCYD-Setup**.
2. On a phone, join the Wi-Fi network **OnAirCYD-Setup**. If no page opens, browse to `192.168.4.1`.
3. Tap **Configure WiFi**, pick the home network (2.4 GHz only) and enter its password.
4. Fill in the Twitch fields: **username** (defaults to `bbreadman`), **Client ID**, **Client Secret**.
5. Tap **Save**. The sign joins Wi-Fi and shows OFF or ON within 30 seconds.

To change anything later (new Wi-Fi, different channel, new secret), **hold a finger on the screen
for 5 seconds** to reopen setup. Leave the Client Secret blank to keep the saved one.

If the saved Wi-Fi can't be reached at power-on (router down, moved house), the setup network
opens for 3 minutes, then the sign restarts and tries the saved Wi-Fi again, over and over until it connects.

## Getting a Twitch Client ID and Secret

1. Log in at <https://dev.twitch.tv/console> and choose **Register Your Application**.
2. Name: anything (e.g. `OnAirCYD`). OAuth Redirect URL: `http://localhost`. Category: **Other**.
   Client Type: **Confidential**.
3. Open the app and copy the **Client ID**. Click **New Secret** and copy the **Client Secret**
   (Twitch shows it only once).

The sign uses Twitch's app access token (client-credentials) flow and only reads public live status.

## Secrets

**No credentials belong in this repo.** Wi-Fi details, the Twitch username, Client ID and Client
Secret are entered in the setup portal and stored only on the board (ESP32 Preferences,
namespace `onair`). The serial log never prints the secret or the access token.
`src/twitch_ca.h` holds public root certificates, not secrets.

## Layout

```
lib/core/     pure logic, unit-tested on the PC (formatting, Twitch JSON, status tracker, hold detector)
src/          board code: display, LED, touch, settings, Wi-Fi setup, Twitch client, main loop
src/assets/   generated artwork and font (don't edit by hand)
tools/        make_backgrounds.py, make_font.py (regenerate src/assets from assets_src/)
assets_src/   mockup PNGs, Anton font (OFL)
test/         Unity tests for lib/core
```

Regenerate the artwork after changing the mockups:

```
python tools/make_backgrounds.py
python tools/make_font.py
```
