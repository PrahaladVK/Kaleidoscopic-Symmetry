// Kaleidoscopic Symmetry: a ring of coloured circles that rotates and is
// mirrored into all four quarters of the window. Uses graphics.h (WinBGIm).

#include <graphics.h>

#include <algorithm>
#include <cmath>

namespace {

const double PI = 3.14159265358979323846;
const int KEY_ESCAPE = 27;

const int MIN_REFLECTIONS = 2;
const int MAX_REFLECTIONS = 36;
const int REFLECTION_STEP = 2;

const int MIN_SPEED = 2;  // degrees per frame
const int MAX_SPEED = 30;
const int SPEED_STEP = 2;

const int MIN_RADIUS = 10;
const int RADIUS_STEP = 10;

const int FRAME_DELAY_MS = 20;

struct Settings {
  int reflections = 12;
  int speed = 8;
  int radius = 100;
  int maxRadius = 100;
};

int colourFor(int index) {
  int shade = index * 16;
  return COLOR(shade % 255, (shade * 2) % 255, (shade * 3) % 255);
}

void drawKaleidoscope(int angle, const Settings &settings, int width, int height) {
  int centreX = width / 2;
  int centreY = height / 2;
  double step = 360.0 / settings.reflections;

  for (int i = 0; i < settings.reflections; i++) {
    double radians = (angle + i * step) * PI / 180;
    int x = centreX + static_cast<int>(settings.radius * std::cos(radians));
    int y = centreY + static_cast<int>(settings.radius * std::sin(radians));
    int size = 10 + static_cast<int>(5 * std::cos(radians));

    int colour = colourFor(i);
    setcolor(colour);
    setfillstyle(SOLID_FILL, colour);

    fillellipse(x, y, size, size);
    fillellipse(width - x, y, size, size);
    fillellipse(x, height - y, size, size);
    fillellipse(width - x, height - y, size, size);
  }
}

// Reads one key press and applies it. Returns false when the user presses Esc.
// graphics.h reports arrow keys as 0 followed by KEY_UP, KEY_DOWN and so on.
bool handleKey(Settings &settings) {
  int key = getch();

  if (key == 0) {
    switch (getch()) {
      case KEY_UP:
        settings.reflections = std::min(settings.reflections + REFLECTION_STEP, MAX_REFLECTIONS);
        break;
      case KEY_DOWN:
        settings.reflections = std::max(settings.reflections - REFLECTION_STEP, MIN_REFLECTIONS);
        break;
      case KEY_LEFT:
        settings.speed = std::max(settings.speed - SPEED_STEP, MIN_SPEED);
        break;
      case KEY_RIGHT:
        settings.speed = std::min(settings.speed + SPEED_STEP, MAX_SPEED);
        break;
    }
    return true;
  }

  switch (key) {
    case KEY_ESCAPE:
      return false;
    case '+':
    case '=':
      settings.radius = std::min(settings.radius + RADIUS_STEP, settings.maxRadius);
      break;
    case '-':
      settings.radius = std::max(settings.radius - RADIUS_STEP, MIN_RADIUS);
      break;
  }
  return true;
}

}  // namespace

int main() {
  int driver = DETECT;
  int mode = 0;
  char driverPath[] = "";
  initgraph(&driver, &mode, driverPath);

  int width = getmaxx();
  int height = getmaxy();

  Settings settings;
  settings.maxRadius = std::min(width, height) / 2 - 20;

  int angle = 0;
  int page = 0;
  bool running = true;

  while (running) {
    while (running && kbhit()) {
      running = handleKey(settings);
    }

    // Draw on the hidden page, then show it, so the animation doesn't flicker.
    setactivepage(page);
    cleardevice();
    drawKaleidoscope(angle, settings, width, height);
    setvisualpage(page);
    page = 1 - page;

    angle = (angle + settings.speed) % 360;
    delay(FRAME_DELAY_MS);
  }

  closegraph();
  return 0;
}
