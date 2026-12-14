// A small stand-in for WinBGIm's graphics.h, used only by CI so anim.cpp can
// be built and run on Linux. It draws into memory instead of a window.
//
// FAKE_BGI_KEYS  keys to press, space-separated: up down left right + - esc
// FAKE_BGI_FRAMES  frames to draw after the keys before pressing Esc (default 50)
// FAKE_BGI_OUT  where closegraph() writes the last shown frame, as a PPM image

#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <sstream>
#include <string>
#include <vector>

#define DETECT 0
#define SOLID_FILL 1
#define COLOR(r, g, b) ((((r) & 255) << 16) | (((g) & 255) << 8) | ((b) & 255))

#define KEY_UP 72
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_DOWN 80

namespace fake_bgi {

const int WIDTH = 640;
const int HEIGHT = 480;

struct State {
  std::vector<int> pages[2];
  int activePage = 0;
  int visualPage = 0;
  int fillColour = 0;
  std::deque<int> keys;
  int framesLeft = 50;
};

inline State &state() {
  static State s;
  return s;
}

inline void loadKeys() {
  State &s = state();
  if (const char *frames = std::getenv("FAKE_BGI_FRAMES"))
    s.framesLeft = std::atoi(frames);
  const char *keys = std::getenv("FAKE_BGI_KEYS");
  std::istringstream words(keys ? keys : "");
  std::string word;
  while (words >> word) {
    int arrow = word == "up"      ? KEY_UP
                : word == "down"  ? KEY_DOWN
                : word == "left"  ? KEY_LEFT
                : word == "right" ? KEY_RIGHT
                                  : -1;
    if (arrow >= 0) {
      s.keys.push_back(0);
      s.keys.push_back(arrow);
    } else if (word == "esc") {
      s.keys.push_back(27);
    } else {
      s.keys.push_back(word[0]);
    }
  }
}

}  // namespace fake_bgi

inline void initgraph(int *, int *, char *) {
  fake_bgi::State &s = fake_bgi::state();
  for (auto &page : s.pages)
    page.assign(fake_bgi::WIDTH * fake_bgi::HEIGHT, 0);
  fake_bgi::loadKeys();
}

inline int getmaxx() {
  return fake_bgi::WIDTH - 1;
}
inline int getmaxy() {
  return fake_bgi::HEIGHT - 1;
}
inline void setactivepage(int page) {
  fake_bgi::state().activePage = page & 1;
}
inline void setvisualpage(int page) {
  fake_bgi::state().visualPage = page & 1;
}
inline void setcolor(int) {}
inline void setfillstyle(int, int colour) {
  fake_bgi::state().fillColour = colour;
}

inline void cleardevice() {
  fake_bgi::State &s = fake_bgi::state();
  std::fill(s.pages[s.activePage].begin(), s.pages[s.activePage].end(), 0);
}

inline void fillellipse(int cx, int cy, int rx, int ry) {
  if (rx <= 0 || ry <= 0)
    return;
  fake_bgi::State &s = fake_bgi::state();
  std::vector<int> &page = s.pages[s.activePage];
  for (int y = cy - ry; y <= cy + ry; y++) {
    for (int x = cx - rx; x <= cx + rx; x++) {
      if (x < 0 || y < 0 || x >= fake_bgi::WIDTH || y >= fake_bgi::HEIGHT)
        continue;
      double dx = double(x - cx) / rx, dy = double(y - cy) / ry;
      if (dx * dx + dy * dy <= 1.0)
        page[y * fake_bgi::WIDTH + x] = s.fillColour;
    }
  }
}

inline int kbhit() {
  fake_bgi::State &s = fake_bgi::state();
  return !s.keys.empty() || s.framesLeft <= 0;
}

inline int getch() {
  fake_bgi::State &s = fake_bgi::state();
  if (s.keys.empty())
    return 27;
  int key = s.keys.front();
  s.keys.pop_front();
  return key;
}

inline void delay(int) {
  fake_bgi::State &s = fake_bgi::state();
  if (s.keys.empty())
    s.framesLeft--;
}

inline void closegraph() {
  fake_bgi::State &s = fake_bgi::state();
  const char *path = std::getenv("FAKE_BGI_OUT");
  if (!path)
    return;
  FILE *out = std::fopen(path, "wb");
  if (!out)
    return;
  std::fprintf(out, "P6\n%d %d\n255\n", fake_bgi::WIDTH, fake_bgi::HEIGHT);
  for (int pixel : s.pages[s.visualPage]) {
    unsigned char rgb[3] = {(unsigned char)(pixel >> 16), (unsigned char)(pixel >> 8),
                            (unsigned char)pixel};
    std::fwrite(rgb, 1, 3, out);
  }
  std::fclose(out);
}
