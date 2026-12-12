#ifndef ESP32C3_TVOUT_H
#define ESP32C3_TVOUT_H

#include <Arduino.h>
#include "driver/spi_master.h"
#include "esp_heap_caps.h"

// Стандартный растровый шрифт 5x7 (ASCII 32..126)
static const uint8_t tvout_font5x7[] PROGMEM = {
    0x00, 0x00, 0x00, 0x00, 0x00, // (space)
    0x00, 0x00, 0x5F, 0x00, 0x00, // !
    0x00, 0x07, 0x00, 0x07, 0x00, // "
    0x14, 0x7F, 0x14, 0x7F, 0x14, // #
    0x24, 0x2A, 0x7F, 0x2A, 0x12, // $
    0x23, 0x13, 0x08, 0x64, 0x62, // %
    0x36, 0x49, 0x55, 0x22, 0x50, // &
    0x00, 0x05, 0x03, 0x00, 0x00, // '
    0x00, 0x1C, 0x22, 0x41, 0x00, // (
    0x00, 0x41, 0x22, 0x1C, 0x00, // )
    0x08, 0x2A, 0x1C, 0x2A, 0x08, // *
    0x08, 0x08, 0x3E, 0x08, 0x08, // +
    0x00, 0x50, 0x30, 0x00, 0x00, // ,
    0x08, 0x08, 0x08, 0x08, 0x08, // -
    0x00, 0x60, 0x60, 0x00, 0x00, // .
    0x20, 0x10, 0x08, 0x04, 0x02, // /
    0x3E, 0x51, 0x49, 0x45, 0x3E, // 0
    0x00, 0x42, 0x7F, 0x40, 0x00, // 1
    0x42, 0x61, 0x51, 0x49, 0x46, // 2
    0x21, 0x41, 0x45, 0x4B, 0x31, // 3
    0x18, 0x14, 0x12, 0x7F, 0x10, // 4
    0x27, 0x45, 0x45, 0x45, 0x39, // 5
    0x3C, 0x4A, 0x49, 0x49, 0x30, // 6
    0x01, 0x71, 0x09, 0x05, 0x03, // 7
    0x36, 0x49, 0x49, 0x49, 0x36, // 8
    0x06, 0x49, 0x49, 0x29, 0x1E, // 9
    0x00, 0x36, 0x36, 0x00, 0x00, // :
    0x00, 0x56, 0x36, 0x00, 0x00, // ;
    0x00, 0x08, 0x14, 0x22, 0x41, // <
    0x14, 0x14, 0x14, 0x14, 0x14, // =
    0x41, 0x22, 0x14, 0x08, 0x00, // >
    0x02, 0x01, 0x51, 0x09, 0x06, // ?
    0x32, 0x49, 0x79, 0x41, 0x3E, // @
    0x7E, 0x11, 0x11, 0x11, 0x7E, // A
    0x7F, 0x49, 0x49, 0x49, 0x36, // B
    0x3E, 0x41, 0x41, 0x41, 0x22, // C
    0x7F, 0x41, 0x41, 0x22, 0x1C, // D
    0x7F, 0x49, 0x49, 0x49, 0x41, // E
    0x7F, 0x09, 0x09, 0x01, 0x01, // F
    0x3E, 0x41, 0x41, 0x51, 0x32, // G
    0x7F, 0x08, 0x08, 0x08, 0x7F, // H
    0x00, 0x41, 0x7F, 0x41, 0x00, // I
    0x20, 0x40, 0x41, 0x3F, 0x01, // J
    0x7F, 0x08, 0x14, 0x22, 0x41, // K
    0x7F, 0x40, 0x40, 0x40, 0x40, // L
    0x7F, 0x02, 0x04, 0x02, 0x7F, // M
    0x7F, 0x04, 0x08, 0x10, 0x7F, // N
    0x3E, 0x41, 0x41, 0x41, 0x3E, // O
    0x7F, 0x09, 0x09, 0x09, 0x06, // P
    0x3E, 0x41, 0x51, 0x21, 0x5E, // Q
    0x7F, 0x09, 0x19, 0x29, 0x46, // R
    0x46, 0x49, 0x49, 0x49, 0x31, // S
    0x01, 0x01, 0x7F, 0x01, 0x01, // T
    0x3F, 0x40, 0x40, 0x40, 0x3F, // U
    0x1F, 0x20, 0x40, 0x20, 0x1F, // V
    0x7F, 0x20, 0x18, 0x20, 0x7F, // W
    0x63, 0x14, 0x08, 0x14, 0x63, // X
    0x03, 0x04, 0x78, 0x04, 0x03, // Y
    0x61, 0x51, 0x49, 0x45, 0x43, // Z
    0x00, 0x00, 0x7F, 0x41, 0x41, // [
    0x02, 0x04, 0x08, 0x10, 0x20, // backslash
    0x41, 0x41, 0x7F, 0x00, 0x00, // ]
    0x04, 0x02, 0x01, 0x02, 0x04, // ^
    0x40, 0x40, 0x40, 0x40, 0x40, // _
    0x00, 0x01, 0x02, 0x04, 0x00, // `
    0x20, 0x54, 0x54, 0x54, 0x78, // a
    0x7F, 0x48, 0x44, 0x44, 0x38, // b
    0x38, 0x44, 0x44, 0x44, 0x20, // c
    0x38, 0x44, 0x44, 0x48, 0x7F, // d
    0x38, 0x54, 0x54, 0x54, 0x18, // e
    0x08, 0x7E, 0x09, 0x01, 0x02, // f
    0x08, 0x14, 0x54, 0x54, 0x3C, // g
    0x7F, 0x08, 0x04, 0x04, 0x78, // h
    0x00, 0x44, 0x7D, 0x40, 0x00, // i
    0x20, 0x40, 0x44, 0x3D, 0x00, // j
    0x00, 0x7F, 0x10, 0x28, 0x44, // k
    0x00, 0x41, 0x7F, 0x40, 0x00, // l
    0x7C, 0x04, 0x18, 0x04, 0x78, // m
    0x7C, 0x08, 0x04, 0x04, 0x78, // n
    0x38, 0x44, 0x44, 0x44, 0x38, // o
    0x7C, 0x14, 0x14, 0x14, 0x08, // p
    0x08, 0x14, 0x14, 0x18, 0x7C, // q
    0x7C, 0x08, 0x04, 0x04, 0x08, // r
    0x48, 0x54, 0x54, 0x54, 0x20, // s
    0x04, 0x3F, 0x44, 0x40, 0x20, // t
    0x3C, 0x40, 0x40, 0x20, 0x7C, // u
    0x1C, 0x20, 0x40, 0x20, 0x1C, // v
    0x3C, 0x40, 0x30, 0x40, 0x3C, // w
    0x44, 0x28, 0x10, 0x28, 0x44, // x
    0x0C, 0x50, 0x50, 0x50, 0x3C, // y
    0x44, 0x64, 0x54, 0x4C, 0x44, // z
    0x00, 0x08, 0x36, 0x41, 0x00, // {
    0x00, 0x00, 0x7F, 0x00, 0x00, // |
    0x00, 0x41, 0x36, 0x08, 0x00, // }
    0x08, 0x08, 0x2A, 0x1C, 0x08  // ~
};

class ESP32C3_TVout : public Print {
public:
    static const int WIDTH = 160;
    static const int HEIGHT = 96;

    ESP32C3_TVout(int videoPin = 6, int syncPin = 2, int dummyClkPin = 5)
        : _videoPin(videoPin), _syncPin(syncPin), _clkPin(dummyClkPin),
          _cursorX(0), _cursorY(0), _idx(0), _started(false) {}

    bool begin() {
        btStop();
        _dmaBuffer = (uint8_t*)heap_caps_malloc(FRAME_BYTES, MALLOC_CAP_DMA);
        if (!_dmaBuffer) return false;

        _initPalSyncBuffer();

        spi_bus_config_t buscfg = {};
        buscfg.mosi_io_num = _videoPin;
        buscfg.miso_io_num = _syncPin;
        buscfg.sclk_io_num = _clkPin;
        buscfg.quadwp_io_num = -1;
        buscfg.quadhd_io_num = -1;
        buscfg.max_transfer_sz = FRAME_BYTES + 64;
        buscfg.flags = SPICOMMON_BUSFLAG_DUAL;
        if (spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO) != ESP_OK) return false;

        spi_device_interface_config_t devcfg = {};
        devcfg.clock_speed_hz = 4000000;
        devcfg.mode = 0;
        devcfg.spics_io_num = -1;
        devcfg.queue_size = 3;
        devcfg.flags = SPI_DEVICE_HALFDUPLEX;
        if (spi_bus_add_device(SPI2_HOST, &devcfg, &_spi) != ESP_OK) return false;

        for (int i = 0; i < 2; i++) {
            memset(&_trans[i], 0, sizeof(spi_transaction_t));
            _trans[i].length = FRAME_BYTES * 8;
            _trans[i].tx_buffer = _dmaBuffer;
            _trans[i].flags = SPI_TRANS_MODE_DIO;
            spi_device_queue_trans(_spi, &_trans[i], portMAX_DELAY);
        }
        _started = true;
        return true;
    }

    void syncFrame() {
        if (!_started) return;
        spi_transaction_t* rtrans;
        spi_device_get_trans_result(_spi, &rtrans, portMAX_DELAY);

        memset(&_trans[_idx], 0, sizeof(spi_transaction_t));
        _trans[_idx].length = FRAME_BYTES * 8;
        _trans[_idx].tx_buffer = _dmaBuffer;
        _trans[_idx].flags = SPI_TRANS_MODE_DIO;
        spi_device_queue_trans(_spi, &_trans[_idx], portMAX_DELAY);
        _idx = (_idx + 1) % 2;
    }

    void clearScreen() {
        for (int y = 0; y < HEIGHT; y++) {
            int line1 = 46 + y * 2;
            memset(_dmaBuffer + line1 * BYTES_PER_LINE + 12, 0xAA, WIDTH / 4);
            memset(_dmaBuffer + (line1 + 1) * BYTES_PER_LINE + 12, 0xAA, WIDTH / 4);
        }
        _cursorX = 0;
        _cursorY = 0;
    }

    void drawPixel(int x, int y, bool color = true) {
        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
        int qUs = 48 + x;
        int line1 = 46 + y * 2;
        _setSample(line1, qUs, 1, color);
        _setSample(line1 + 1, qUs, 1, color);
    }

    void drawLine(int x0, int y0, int x1, int y1, bool color = true) {
        int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
        int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
        int err = dx + dy, e2;
        while (true) {
            drawPixel(x0, y0, color);
            if (x0 == x1 && y0 == y1) break;
            e2 = 2 * err;
            if (e2 >= dy) { err += dy; x0 += sx; }
            if (e2 <= dx) { err += dx; y0 += sy; }
        }
    }

    void drawRect(int x, int y, int w, int h, bool color = true, bool fill = false) {
        if (fill) {
            for (int py = y; py < y + h; py++) {
                drawLine(x, py, x + w - 1, py, color);
            }
        } else {
            drawLine(x, y, x + w - 1, y, color);
            drawLine(x + w - 1, y, x + w - 1, y + h - 1, color);
            drawLine(x + w - 1, y + h - 1, x, y + h - 1, color);
            drawLine(x, y + h - 1, x, y, color);
        }
    }

    void drawCircle(int xm, int ym, int r, bool color = true, bool fill = false) {
        int x = -r, y = 0, err = 2 - 2 * r;
        do {
            if (fill) {
                drawLine(xm - x, ym + y, xm + x, ym + y, color);
                drawLine(xm - x, ym - y, xm + x, ym - y, color);
            } else {
                drawPixel(xm - x, ym + y, color);
                drawPixel(xm - y, ym - x, color);
                drawPixel(xm + x, ym - y, color);
                drawPixel(xm + y, ym + x, color);
            }
            r = err;
            if (r <= y) err += ++y * 2 + 1;
            if (r > x || err > y) err += ++x * 2 + 1;
        } while (x < 0);
    }

    void cat(int x, int y, bool color = true) {
        static const uint16_t catSprite[14] PROGMEM = {
            0b0010000000100000,
            0b0011000001100000,
            0b0011111111100000,
            0b0011011101100000,
            0b0011111111100000,
            0b0001110111000000,
            0b0000111110000000,
            0b0001111111000000,
            0b0011111111100001,
            0b0011111111100010,
            0b0011111111111100,
            0b0011111111100000,
            0b0011001100110000,
            0b0111011101110000
        };
        for (int row = 0; row < 14; row++) {
            uint16_t line = pgm_read_word(&catSprite[row]);
            for (int col = 0; col < 16; col++) {
                if (line & (0x8000 >> col)) drawPixel(x + col, y + row, color);
            }
        }
    }

    void setCursor(int x, int y) {
        _cursorX = x;
        _cursorY = y;
    }

    void drawChar(int x, int y, char c, bool color = true) {
        if (c < 32 || c > 126) c = '?';
        int idx = (c - 32) * 5;
        for (int col = 0; col < 5; col++) {
            uint8_t line = pgm_read_byte(&tvout_font5x7[idx + col]);
            for (int row = 0; row < 7; row++) {
                drawPixel(x + col, y + row, (line & (1 << row)) ? color : !color);
            }
        }
        for (int row = 0; row < 7; row++) drawPixel(x + 5, y + row, !color);
    }

    size_t write(uint8_t c) override {
        if (c == '\n') {
            _cursorX = 0;
            _cursorY += 8;
            if (_cursorY >= HEIGHT - 7) _cursorY = 0;
            return 1;
        }
if (c == '\r') return 1;
if (_cursorX + 6 > WIDTH) {
_cursorX = 0;
_cursorY += 8;
if (_cursorY >= HEIGHT - 7) _cursorY = 0;
}
drawChar(_cursorX, _cursorY, (char)c, true);
_cursorX += 6;
return 1;
}
private:
static const int BYTES_PER_LINE = 64;
static const int TOTAL_LINES = 312;
static const int FRAME_BYTES = BYTES_PER_LINE * TOTAL_LINES;
int _videoPin, _syncPin, _clkPin;
int _cursorX, _cursorY;
uint8_t* _dmaBuffer = nullptr;
spi_device_handle_t _spi;
spi_transaction_t _trans[2];
int _idx;
bool _started;
inline void _setSample(int line, int quarterUs, bool syncLevel, bool videoLevel) {
if (line < 0 || line >= TOTAL_LINES || quarterUs < 0 || quarterUs >= 256) return;
int byteIdx = line * BYTES_PER_LINE + (quarterUs / 4);
int shift = (3 - (quarterUs % 4)) * 2;
uint8_t bits = ((syncLevel ? 1 : 0) << 1) | (videoLevel ? 1 : 0);
_dmaBuffer[byteIdx] = (_dmaBuffer[byteIdx] & ~(0x03 << shift)) | (bits << shift);
}
void _initPalSyncBuffer() {
memset(_dmaBuffer, 0, FRAME_BYTES);
for (int line = 0; line < TOTAL_LINES; line++) {
if (line < 3) {
for (int q = 0; q < 236; q++) _setSample(line, q, 0, 0);
for (int q = 236; q < 256; q++) _setSample(line, q, 1, 0);
} else {
for (int q = 0; q < 19; q++) _setSample(line, q, 0, 0);
for (int q = 19; q < 256; q++) _setSample(line, q, 1, 0);
}
}
}
};
#endif