# Cyrillic font generation

`app/core/FontData.h` contains the X11 misc-fixed `6x10`, `6x13` and `6x13B`
fonts converted to U8g2 bitmap arrays. The generated range includes printable
Latin-1 (`32–255`) and Cyrillic (`1024–1279`). The X11 misc-fixed fonts are
public domain.

Requirements:

- the three original BDF files: `6x10.bdf`, `6x13.bdf`, `6x13B.bdf`;
- `bdfconv` from [U8g2](https://github.com/olikraus/u8g2/tree/master/tools/font/bdfconv);
- Python 3.

From the repository root:

```sh
python tools/fonts/build_fonts.py --bdf-dir /path/to/bdf --bdfconv /path/to/bdfconv
```

To verify that the committed header is reproducible without changing it:

```sh
python tools/fonts/build_fonts.py --bdf-dir /path/to/bdf --bdfconv /path/to/bdfconv --check
```

The converter command for each source is equivalent to:

```sh
bdfconv -f 1 -b 0 -m '32-255,1024-1279' 6x10.bdf
```

Emoji are rendered separately by `app/core/Emoji.cpp`; they are not part of
these bitmap font arrays.
