#!/usr/bin/env python3
"""Extract every file from a PS1 data track (raw MODE2/2352 BIN) using ISO9660.

Usage: python tools/extract_disc.py "original_rom/usa/Cool Boarders 2 (Track 01).bin" disc/
"""
import os
import struct
import sys

RAW = 2352
USER_OFF = 24  # 12 sync + 4 header + 8 subheader (Mode 2 Form 1)
USER = 2048


def read_sector(f, lba):
    f.seek(lba * RAW + USER_OFF)
    return f.read(USER)


def track_sectors(f):
    f.seek(0, os.SEEK_END)
    return f.tell() // RAW


def read_extent(f, lba, size):
    out = bytearray()
    while len(out) < size:
        chunk = read_sector(f, lba)
        if not chunk:
            break
        out += chunk
        lba += 1
    return bytes(out[:size])


def parse_dir(f, lba, size):
    data = read_extent(f, lba, size)
    pos = 0
    while pos < len(data):
        rec_len = data[pos]
        if rec_len == 0:
            pos = (pos // USER + 1) * USER  # skip to next sector
            continue
        rec = data[pos:pos + rec_len]
        ext_lba = struct.unpack_from("<I", rec, 2)[0]
        ext_size = struct.unpack_from("<I", rec, 10)[0]
        flags = rec[25]
        name_len = rec[32]
        name = rec[33:33 + name_len]
        pos += rec_len
        if name in (b"\x00", b"\x01"):
            continue
        yield name.decode("ascii").split(";")[0], ext_lba, ext_size, bool(flags & 2)


def walk(f, lba, size, outdir, listing, prefix=""):
    os.makedirs(outdir, exist_ok=True)
    for name, ext_lba, ext_size, is_dir in parse_dir(f, lba, size):
        path = prefix + name
        if is_dir:
            walk(f, ext_lba, ext_size, os.path.join(outdir, name), listing, path + "/")
        elif ext_lba >= track_sectors(f):
            # Points into a CD audio track (e.g. CDDA/*.DA): not data, skip it.
            listing.append((path + "  [CD audio, skipped]", ext_lba, ext_size))
        else:
            with open(os.path.join(outdir, name), "wb") as o:
                o.write(read_extent(f, ext_lba, ext_size))
            listing.append((path, ext_lba, ext_size))


def main():
    src, outdir = sys.argv[1], sys.argv[2]
    with open(src, "rb") as f:
        pvd = read_sector(f, 16)
        assert pvd[1:6] == b"CD001", "not an ISO9660 data track"
        root = pvd[156:156 + 34]
        root_lba = struct.unpack_from("<I", root, 2)[0]
        root_size = struct.unpack_from("<I", root, 10)[0]
        listing = []
        walk(f, root_lba, root_size, outdir, listing)
    for path, lba, size in sorted(listing, key=lambda x: x[1]):
        print(f"{lba:8d}  {size:10d}  {path}")


if __name__ == "__main__":
    main()
