#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    
    initgraph(&gd, &gm, ""); // initialize graphics window

    line(100, 100, 200, 200);       // draw a line
    circle(250, 150, 50);           // draw a circle
    outtextxy(100, 50, "Hello C!"); // display text

    getch(); // wait for a key press
    closegraph(); // close graphics window
    return 0;
}
