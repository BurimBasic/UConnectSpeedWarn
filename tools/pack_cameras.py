"""Compile authorized CSV camera data into deterministic little-endian USW1."""
import argparse
import csv
import math
import struct
from pathlib import Path

HEADER = struct.Struct("<4sI")
RECORD = struct.Struct("<IiiHBB")

def pack(source, target):
    rows = []
    ids = set()
    with Path(source).open(encoding="utf-8-sig", newline="") as stream:
        reader = csv.DictReader(stream)
        required = {"id", "lat", "lon", "heading", "limit"}
        if set(reader.fieldnames or []) != required:
            raise ValueError("expected CSV fields: id,lat,lon,heading,limit")
        for row in reader:
            cid = int(row["id"])
            lat, lon = float(row["lat"]), float(row["lon"])
            heading, limit = int(row["heading"]), int(row["limit"])
            if (not 1 <= cid <= 0xffffffff or cid in ids
                or not math.isfinite(lat) or not math.isfinite(lon)
                or not -90 <= lat <= 90 or not -180 <= lon <= 180
                or not (heading == -1 or 0 <= heading < 360)
                or not 0 <= limit <= 200):
                raise ValueError(f"invalid or duplicate record: {cid}")
            ids.add(cid)
            rows.append((cid, round(lat*1e6), round(lon*1e6), 65535 if heading == -1 else heading, limit, 0))
    if len(rows) > 10_000_000:
        raise ValueError("database exceeds record limit")
    rows.sort(key=lambda r: (r[1], r[2], r[0]))
    path = Path(target)
    with path.open("wb") as stream:
        stream.write(HEADER.pack(b"USW1", len(rows)))
        for row in rows:
            stream.write(RECORD.pack(*row))
    return len(rows)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source")
    parser.add_argument("target")
    args = parser.parse_args()
    print(f"Packed {pack(args.source, args.target)} cameras")
