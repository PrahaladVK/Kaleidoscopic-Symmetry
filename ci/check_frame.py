"""Checks the frame written by the fake graphics.h: something was drawn, and
the picture is mirrored left-right and top-bottom like a kaleidoscope."""

import sys


def read_ppm(path):
    with open(path, "rb") as f:
        data = f.read()
    parts = data.split(maxsplit=4)
    if parts[0] != b"P6" or parts[3] != b"255":
        sys.exit(f"{path}: not a P6 image")
    width, height = int(parts[1]), int(parts[2])
    pixels = parts[4]
    if len(pixels) != width * height * 3:
        sys.exit(f"{path}: expected {width * height * 3} bytes of pixels, got {len(pixels)}")
    return width, height, pixels


def main():
    width, height, pixels = read_ppm(sys.argv[1])

    def pixel(x, y):
        i = (y * width + x) * 3
        return pixels[i : i + 3]

    drawn = sum(1 for i in range(0, len(pixels), 3) if pixels[i : i + 3] != b"\0\0\0")
    if drawn < 500:
        sys.exit(f"only {drawn} pixels were drawn")

    for y in range(height):
        for x in range(width):
            if pixel(x, y) != pixel(width - 1 - x, y):
                sys.exit(f"not mirrored left-right at ({x}, {y})")
            if pixel(x, y) != pixel(x, height - 1 - y):
                sys.exit(f"not mirrored top-bottom at ({x}, {y})")

    print(f"ok: {drawn} pixels drawn, mirrored both ways")


main()
