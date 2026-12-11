#!/usr/bin/env python3
"""Capas PNG 320x240, sem dependências além da biblioteca padrão."""

import struct
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1] / "games"
W, H = 320, 240
BG = (20, 18, 16)
AMBER = (232, 163, 23)
DIM = (58, 52, 44)
TEXT = (244, 240, 230)

# 5x7, deslocado para caber em 8x8 visual.
FONT = {
    "A": ["01110", "10001", "10001", "11111", "10001", "10001", "10001"],
    "B": ["11110", "10001", "10001", "11110", "10001", "10001", "11110"],
    "C": ["01111", "10000", "10000", "10000", "10000", "10000", "01111"],
    "D": ["11110", "10001", "10001", "10001", "10001", "10001", "11110"],
    "E": ["11111", "10000", "10000", "11110", "10000", "10000", "11111"],
    "G": ["01111", "10000", "10000", "10111", "10001", "10001", "01111"],
    "H": ["10001", "10001", "10001", "11111", "10001", "10001", "10001"],
    "I": ["11111", "00100", "00100", "00100", "00100", "00100", "11111"],
    "L": ["10000", "10000", "10000", "10000", "10000", "10000", "11111"],
    "N": ["10001", "11001", "10101", "10011", "10001", "10001", "10001"],
    "O": ["01110", "10001", "10001", "10001", "10001", "10001", "01110"],
    "P": ["11110", "10001", "10001", "11110", "10000", "10000", "10000"],
    "R": ["11110", "10001", "10001", "11110", "10100", "10010", "10001"],
    "S": ["01111", "10000", "10000", "01110", "00001", "00001", "11110"],
    "T": ["11111", "00100", "00100", "00100", "00100", "00100", "00100"],
    "U": ["10001", "10001", "10001", "10001", "10001", "10001", "01110"],
}


def png(path: Path, pixels: bytes) -> None:
    def chunk(tag: bytes, data: bytes) -> bytes:
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    ihdr = struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0)
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", zlib.compress(pixels, 9)) + chunk(b"IEND", b""))


def canvas() -> bytearray:
    raw = bytearray()
    for _ in range(H):
        raw.append(0)
        raw.extend(BG * W)
    return raw


def put(raw: bytearray, x: int, y: int, color: tuple[int, int, int]) -> None:
    if not (0 <= x < W and 0 <= y < H):
        return
    i = y * (1 + W * 3) + 1 + x * 3
    raw[i : i + 3] = bytes(color)


def rect(raw: bytearray, x: int, y: int, w: int, h: int, color: tuple[int, int, int]) -> None:
    for yy in range(y, y + h):
        for xx in range(x, x + w):
            put(raw, xx, yy, color)


def stroke(raw: bytearray, x: int, y: int, w: int, h: int, color: tuple[int, int, int]) -> None:
    rect(raw, x, y, w, 1, color)
    rect(raw, x, y + h - 1, w, 1, color)
    rect(raw, x, y, 1, h, color)
    rect(raw, x + w - 1, y, 1, h, color)


def text(raw: bytearray, phrase: str, y: int, color: tuple[int, int, int], scale: int = 3) -> None:
    width = len(phrase) * 6 * scale
    x0 = (W - width) // 2
    for i, ch in enumerate(phrase):
        glyph = FONT.get(ch)
        if not glyph:
            continue
        for row, bits in enumerate(glyph):
            for col, bit in enumerate(bits):
                if bit == "1":
                    rect(raw, x0 + i * 6 * scale + col * scale, y + row * scale, scale, scale, color)


def diamond(raw: bytearray, cx: int, cy: int, r: int, color: tuple[int, int, int]) -> None:
    for i in range(r):
        w = i + 1
        rect(raw, cx - w, cy - r + i, w * 2, 1, color)
        rect(raw, cx - w, cy + r - i, w * 2, 1, color)


def cover_ragdoll() -> bytearray:
    raw = canvas()
    stroke(raw, 16, 16, W - 32, H - 32, DIM)
    rect(raw, 118, 78, 84, 36, AMBER)
    rect(raw, 146, 114, 16, 28, AMBER)
    rect(raw, 188, 58, 22, 22, AMBER)
    text(raw, "RAGDOLL", 168, TEXT, 3)
    return raw


def cover_aster() -> bytearray:
    raw = canvas()
    stroke(raw, 16, 16, W - 32, H - 32, DIM)
    diamond(raw, 160, 96, 36, AMBER)
    rect(raw, 156, 92, 8, 8, BG)
    text(raw, "ASTERLITE", 168, TEXT, 2)
    return raw


def cover_luchada() -> bytearray:
    raw = canvas()
    stroke(raw, 16, 16, W - 32, H - 32, DIM)
    stroke(raw, 108, 62, 104, 78, AMBER)
    rect(raw, 132, 86, 56, 28, AMBER)
    rect(raw, 112, 96, 18, 12, AMBER)
    rect(raw, 190, 96, 18, 12, AMBER)
    text(raw, "LUCHADA", 168, TEXT, 3)
    return raw


def cover_signal() -> bytearray:
    raw = canvas()
    stroke(raw, 16, 16, W - 32, H - 32, DIM)
    heights = [18, 36, 58, 28, 70, 42, 22]
    for i, h in enumerate(heights):
        rect(raw, 78 + i * 24, 130 - h, 12, h, AMBER)
    text(raw, "SIGNAL", 168, TEXT, 3)
    return raw


def main() -> None:
    jobs = {
        "ragdoll-sports": cover_ragdoll,
        "asterlite": cover_aster,
        "luchada": cover_luchada,
        "signal": cover_signal,
    }
    for name, draw in jobs.items():
        path = ROOT / name / "cover.png"
        png(path, bytes(draw()))
        print(path)


if __name__ == "__main__":
    main()
