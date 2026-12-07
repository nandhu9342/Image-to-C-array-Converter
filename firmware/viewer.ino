// Shows the image stored in the "img" partition (written by the web flasher).
// 1) In TFT_eSPI User_Setup.h pick your driver + pins.  2) Put partitions.csv next to this .ino.
// 3) Arduino IDE: Sketch > Export Compiled Binary, then flash the *.merged.bin from the website.
#include <TFT_eSPI.h>
#include <esp_partition.h>

TFT_eSPI tft = TFT_eSPI();
static uint16_t row[800];

void setup() {
  tft.begin();
  tft.setSwapBytes(true);
  tft.fillScreen(TFT_BLACK);
  const esp_partition_t* p = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, (esp_partition_subtype_t)0x40, "img");
  uint8_t h[12];
  if (!p || esp_partition_read(p, 0, h, 12) != ESP_OK || memcmp(h, "TFTI", 4) != 0) {
    tft.drawString("No image flashed", 4, 4, 2);
    return;
  }
  uint16_t w = h[4] | (h[5] << 8), ht = h[6] | (h[7] << 8);
  if (w > 800) return;
  tft.setRotation(h[10]);
  for (uint16_t y = 0; y < ht; y++) {
    esp_partition_read(p, 12 + (size_t)y * w * 2, row, w * 2);
    tft.pushImage(0, y, w, 1, row);
  }
}

void loop() {}
