# Architecture / Архитектура

**Offline first.** All warning computation and the database reside on the head unit. A workshop PC prepares and validates data packages. USB updates are a future feature; do not use firmware update mechanisms for data updates.

```mermaid
flowchart TD
  GPS[GPS source] --> Normal[Normalized fix]
  Normal --> Match[Road matching]
  DB[Local camera and road database] --> Match
  Match --> Core[Warning engine]
  Normal --> Core
  Core --> UI[Head-unit UI and audio]
  Core -. research .-> IPC[Instrument cluster]
  PC[PC data compiler] --> DB
```

## Interfaces

- GPS provider: WGS84 coordinates, speed km/h, course degrees clockwise from true north, validity, trusted monotonic fix age. NMEA RMC parser implemented; transport and end-to-end freshness tracking are not yet implemented. Must detect replayed timestamps, disconnects and bad accuracy (GGA/GST if available).
- Road matcher: current segment, direction, speed limit, confidence and freshness. Unknown = 0 in initial engine; do not substitute a camera's limit for the entire road. Need direction-specific and conditional limits, defaults by road class and jurisdiction only when justified. GPS uncertainty, parallel streets and intersections must yield unknown if ambiguous.
- Database: USW1 camera point store; bounded seek/query, no whole country loaded in RAM. Use a stable candidate window larger than the audible range so one camera is announced at most once per encounter. Road geometry and spatial tiles will be a separate format. Actual nationwide size must be measured.
- Output: speed, known/unknown limit, overspeed flag, nearest eligible camera ID/distance and one-shot sound events. Initial candidate filtering uses course and bearing; no guaranteed road membership yet.
- Audio: default quiet for cameras when at/below their documented limit; one-shot when over. Speed sound threshold configurable, default 0 km/h above posted limit, optional +20 preference; visual indication always flags any exceedance. Hysteresis prevents rapid repeats. A simultaneous speed alert takes precedence over camera alert. Separate mute controls and global cooldown/grouping for dense clusters are planned.
- Instrument cluster: only supported factory navigation data channel after research. Never replace required vehicle telltales, speedometer or warnings; fail silent on loss of data. No raw CAN TX.
- WinCE shell: investigate existing Uconnect LIVE plugin lifecycle, SDK read-only signal access, UI/audio APIs. Consider C#/.NET CF shell with native core only once compatibility/build tooling is proved; if necessary port tested algorithm to managed code using shared test vectors.

## GPS providers (planned)
1. Factory GPS if physically available and accessible.
2. External GNSS via confirmed USB serial or Bluetooth Classic SPP.
3. Optional existing phone GPS app (e.g. GPS2IP) over a verified network/BLE transport or bridge. No custom mobile app required. BLE, Wi-Fi and PCF are different transports.
4. Replay of synthetic RMC for development (explicit simulator flag).

No GPS: display unavailable; no stale speed limit or camera alarm. CAN vehicle speed may supplement GPS but cannot identify location by itself.

## Target budgets (provisional)
- Head-unit engine + UI working memory target 8 MiB or less, measure on device.
- Keep at least 20 MiB head-unit storage free after install/update; never assume free space in one partition is available to apps.
- Camera record 16 bytes (100k records ~1.53 MiB), road geometry independent. Regional packages first.
- Updates via explicit USB data import, schema version, source/date manifest, SHA-256 integrity, validation, previous-version rollback and power-loss-safe activation. Hash alone does not prove authenticity.
