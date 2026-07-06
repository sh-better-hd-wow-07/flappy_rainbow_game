#include <graphics.h>
#include <conio.h>
#include <math.h>

// If you have a custom declaration of closegraph elsewhere, remove or correct it.
// Make sure you are linking with the correct graphics library for your compiler.

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int midx = getmaxx() / 2;
    int midy = getmaxy();
    int radius = 300;

    // Draw 50 arcs with changing colors
    for (int i = 0; i < 50; i++) {
        int color = i % 15 + 1; // 15 default colors in graphics.h (reused smoothly)
        setcolor(color);

        // Draw an arc segment like a rainbow
        arc(midx, midy, 0, 180, radius - i * 5);

        delay(100); // to see animation while drawing
    }

    // Show message
    closegraph(0); // Close the graphics window
    return 0;
}
