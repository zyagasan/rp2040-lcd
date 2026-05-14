#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <Arduino.h>
#include <AnimatedGIF.h>
#include "gif_data.h"

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_GC9A01 _panel;
  lgfx::Bus_SPI     _bus;
public:
  LGFX(void) {
    { auto c = _bus.config();
      c.spi_host = 1; c.spi_mode = 0;
      c.freq_write = 62500000;
      c.pin_sclk = 10; c.pin_mosi = 11; c.pin_miso = -1; c.pin_dc = 8;
      _bus.config(c); _panel.setBus(&_bus);
    }
    { auto c = _panel.config();
      c.pin_cs = 9; c.pin_rst = 12; c.pin_busy = -1;
      c.panel_width = 240; c.panel_height = 240;
      c.invert = true; c.readable = false; c.bus_shared = false;
      _panel.config(c);
    }
    setPanel(&_panel);
  }
};

LGFX tft;
LGFX_Sprite canvas(&tft);
AnimatedGIF gif;

void GIFDraw(GIFDRAW *pDraw) {
  uint16_t *usPalette = pDraw->pPalette;
  uint16_t usTemp[240];
  int iWidth = pDraw->iWidth;
  if (iWidth > 240) iWidth = 240;
  int y = pDraw->iY + pDraw->y;
  if (y < 0 || y >= 240) return;
  uint8_t *s = pDraw->pPixels;

  if (pDraw->ucHasTransparency) {
    uint8_t ucTransparent = pDraw->ucTransparent;
    int x = 0;
    while (x < iWidth) {
      int run = 0;
      while (x + run < iWidth && s[x + run] != ucTransparent) {
        usTemp[run] = usPalette[s[x + run]];
        run++;
      }
      if (run) {
        canvas.pushImage(pDraw->iX + x, y, run, 1, usTemp);
        x += run;
      }
      while (x < iWidth && s[x] == ucTransparent) x++;
    }
  } else {
    for (int x = 0; x < iWidth; x++) usTemp[x] = usPalette[s[x]];
    canvas.pushImage(pDraw->iX, y, iWidth, 1, usTemp);
  }
}

void setup() {
  pinMode(25, OUTPUT);
  digitalWrite(25, HIGH);
  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);

  canvas.setColorDepth(16);
  canvas.createSprite(240, 240);
  canvas.fillScreen(TFT_BLACK);

  gif.begin(GIF_PALETTE_RGB565_BE);
}

void loop() {
  if (gif.open((uint8_t *)movie_opt_gif, movie_opt_gif_len, GIFDraw)) {
    canvas.fillScreen(TFT_BLACK);
    while (gif.playFrame(false, NULL)) {
      canvas.pushSprite(0, 0);
    }
    gif.close();
  }
}
