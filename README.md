# Kaleidoscopic Symmetry

A small C++ animation made with `graphics.h`. A ring of coloured circles rotates around the centre of the window, and every circle is mirrored into all four quarters, so the picture always looks like a kaleidoscope. You can change the number of circles, the speed and the size while it runs.

![A frame of the animation](docs/frame.png)

## Controls

| Key         | Action                                     |
| ----------- | ------------------------------------------ |
| Up arrow    | More circles (up to 36)                    |
| Down arrow  | Fewer circles (down to 2)                  |
| Right arrow | Faster                                     |
| Left arrow  | Slower                                     |
| `+`         | Bigger ring (up to the edge of the window) |
| `-`         | Smaller ring                               |
| Esc         | Quit                                       |

## Building

You need a compiler with WinBGIm, the Windows version of the old Borland `graphics.h`, for example Code::Blocks or Dev-C++ set up for it. With MinGW on the command line:

```
g++ anim.cpp -o anim -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
```

Then run `anim.exe`. The program uses only `graphics.h` and the standard library, so don't add `conio.h`: its `getch()` and `kbhit()` clash with the ones in `graphics.h` and read the console instead of the window.

## Checks

`graphics.h` isn't available on Linux, so CI builds `anim.cpp` against a small stand-in in `ci/fake-bgi/graphics.h` that draws into memory. It runs the program with some key presses, saves the last frame, and `ci/check_frame.py` checks that something was drawn and that the frame is mirrored left-right and top-bottom.

## License

[MIT](LICENSE)
