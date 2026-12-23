# PocketCrush

![Animations: tulip, sunflower, rose, Earth and heart](docs/preview.gif)

## What

Arduino firmware for a XIAO ESP32C6 with a 1.8" ST7735 TFT (128x160) and one button. It plays line-drawn animations. Two presses show a random phrase in Spanish for 6 seconds, then the next animation starts.

## How

- **Button:** a GPIO interrupt wakes a FreeRTOS task that debounces the signal and sends valid presses to a queue.
- **Animations:** each one is a non-blocking function that draws a frame for a given time, so a press can interrupt it.
- **Display:** frames are drawn in a RAM buffer at about 30 fps and sent over SPI.

| TFT / button | XIAO pin |
|---|---|
| SCK | D8 |
| MOSI | D10 |
| CS | D3 |
| DC | D2 |
| RST | D1 |
| VCC, LED | 3V3 |
| GND | GND |
| Button | D0 to GND |

Build and upload with PlatformIO Core 6.2 or newer:

```bash
pio run -t upload
```

Phrases are in `include/phrases.h`; pins and timings in `include/config.h`.

## License

[MIT](LICENSE)
