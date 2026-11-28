
#include <gba.h>

#define SCREEN ((volatile unsigned short*)0x6000000)

void pixel(int x, int y, unsigned short color) {
    if (x >= 0 && x < 240 && y >= 0 && y < 160) {
        SCREEN[y * 240 + x] = color;
    }
}

void rectangle(int x, int y, int w, int h,
               unsigned short color) {
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) {
            pixel(x + i, y + j, color);
        }
    }
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    // Fondo verde
    rectangle(0, 0, 240, 160, RGB5(10, 20, 10));

    // Suelo
    rectangle(0, 115, 240, 45, RGB5(5, 12, 5));

    // Gato naranja
    rectangle(85, 55, 70, 55, RGB5(31, 15, 2));

    // Orejas
    rectangle(88, 43, 18, 22, RGB5(31, 15, 2));
    rectangle(134, 43, 18, 22, RGB5(31, 15, 2));

    // Interior de orejas
    rectangle(94, 49, 7, 10, RGB5(31, 5, 12));
    rectangle(139, 49, 7, 10, RGB5(31, 5, 12));

    // Ojos
    rectangle(101, 72, 8, 8, RGB5(0, 0, 0));
    rectangle(132, 72, 8, 8, RGB5(0, 0, 0));

    // Nariz
    rectangle(117, 88, 7, 5, RGB5(31, 5, 15));

    while (1) {
        VBlankIntrWait();
    }

    return 0;
}
