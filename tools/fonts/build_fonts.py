#!/usr/bin/env python3
"""Regenerate app/core/FontData.h from the X11 misc-fixed BDF fonts."""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

FONTS = (
    ("6x10.bdf", "u8g2_font_6x10_tf"),
    ("6x13.bdf", "u8g2_font_6x13_tf"),
    ("6x13B.bdf", "u8g2_font_6x13B_tf"),
)
UNICODE_MAP = "32-255,1024-1279"  # printable Latin-1 and the Cyrillic block
HEADER = f"""#pragma once
// Latin-1 + Cyrillic bitmap fonts generated from the X11 misc-fixed BDF sources
// with U8g2 bdfconv (-f 1 -b 0 -m '{UNICODE_MAP}').
// X11 misc-fixed fonts are public domain. Format: U8g2, rendered by lgfx::U8g2font.
#include <stdint.h>

"""
ARRAY_RE = re.compile(
    r"const\s+uint8_t\s+(u8g2_font_[A-Za-z0-9_]+)\s*"
    r"\[\s*(\d+)\s*\]\s*=\s*"
    r'((?:"(?:\\.|[^"\\])*"\s*)+);',
    re.DOTALL,
)


def convert(bdfconv: str, source: Path) -> str:
    command = [bdfconv, "-f", "1", "-b", "0", "-m", UNICODE_MAP, str(source)]
    try:
        result = subprocess.run(command, check=True, capture_output=True, text=True, encoding="ascii")
    except FileNotFoundError as exc:
        raise RuntimeError(f"bdfconv not found: {bdfconv}") from exc
    except subprocess.CalledProcessError as exc:
        detail = (exc.stderr or exc.stdout or "").strip()
        raise RuntimeError(f"bdfconv failed for {source.name}: {detail}") from exc

    matches = list(ARRAY_RE.finditer(result.stdout))
    if len(matches) != 1:
        raise RuntimeError(f"expected one U8g2 font array in bdfconv output for {source.name}")
    match = matches[0]
    if match.group(1) != dict((src, name) for src, name in FONTS)[source.name]:
        raise RuntimeError(f"unexpected array name {match.group(1)} for {source.name}")
    # bdfconv already emits portable C string literals, including octal escapes.
    # Only its declaration is made static; bytes and array sizes remain untouched.
    return "static " + match.group(0).strip() + "\n"


def generate(bdf_dir: Path, bdfconv: str) -> str:
    chunks = [HEADER]
    for filename, _ in FONTS:
        source = bdf_dir / filename
        if not source.is_file():
            raise RuntimeError(f"missing BDF source: {source}")
        chunks.append(convert(bdfconv, source) + "\n")
    return "".join(chunks)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bdf-dir", type=Path, required=True, help="directory containing 6x10.bdf, 6x13.bdf and 6x13B.bdf")
    parser.add_argument("--bdfconv", default="bdfconv", help="path to the U8g2 bdfconv executable")
    parser.add_argument("--output", type=Path, default=Path(__file__).resolve().parents[2] / "app/core/FontData.h")
    parser.add_argument("--check", action="store_true", help="do not write; fail if the output differs from the generated file")
    args = parser.parse_args()

    try:
        generated = generate(args.bdf_dir, args.bdfconv)
        if args.check:
            current = args.output.read_text(encoding="ascii") if args.output.exists() else ""
            if current != generated:
                print(f"out of date: {args.output}", file=sys.stderr)
                return 1
            print(f"up to date: {args.output}")
        else:
            args.output.parent.mkdir(parents=True, exist_ok=True)
            args.output.write_text(generated, encoding="ascii", newline="\n")
            print(f"generated: {args.output}")
    except (OSError, RuntimeError, UnicodeError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
