# USW1 camera store (prototype)

Little endian, no padding, WGS84. 8-byte header (ASCII USW1 + uint32 count), followed by N fixed-size 16-byte records sorted by (latitude, longitude, ID).

| Offset | Bytes | Type | Meaning |
|---|---:|---|---|
| 0 | 4 | uint32 | nonzero unique camera ID |
| 4 | 4 | int32 | latitude in millionths of degrees |
| 8 | 4 | int32 | longitude in millionths of degrees |
| 12 | 2 | uint16 | direction of travel in degrees 0–359; 65535 unknown |
| 14 | 1 | uint8 | speed limit km/h, 0 unknown |
| 15 | 1 | uint8 | reserved, must be 0 |

The compiler checks range/unique IDs and sorts records. Reader checks header/length, reads records on demand, binary-searches latitude and scans the bounded candidate band; aborts if candidate density exceeds protective bounds. Reader is not a full-package validator; validate SHA-256, sorted order, duplicate IDs and all records before activation in production. Future tiled index avoids large horizontal sweeps. No actual road topology or non-speed camera types in USW1.

100,000 points: 1,600,008 bytes (~1.53 MiB); 500,000: ~7.63 MiB. This is a format calculation, not a camera population estimate.

## Data sources (investigate rights first)

- [OpenStreetMap](https://www.openstreetmap.org/copyright): road geometry and maxspeed tags; ODbL attribution and derivative database obligations apply. Road limits may be missing, conditional or out of date.
- [MapCam](https://mapcam.info/) and [SpeedCamOnline](https://speedcamonline.ru/): investigate export access, direction conventions, update terms and redistribution license. Do not scrape, redistribute or bundle data unless permitted.
- Keep sources and licenses separate wherever required; normalized metadata: source ID, timestamp, type, confidence, direction, applicable road segment. Merge duplicates only with source lineage preserved.

Repository only ships fictional coordinates as test data, not verified cameras. Production packages will be separate from code releases.
