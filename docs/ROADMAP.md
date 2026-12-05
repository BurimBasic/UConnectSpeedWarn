# Roadmap

- **0.1-dev**: desktop testable core, NMEA RMC, compact point database, synthetic fixture. Done.
- **P0 / hardware**: exact 334 package research, reversible launch proof, GPS options (factory/external/optional existing iPhone app). No mandatory telephone software.
- **P0 / data**: permitted pilot dataset for Moscow and Moscow Oblast, spatial tiled road segments, current-limit map matching with confidence, data volume and performance benchmarks.
- **P1 / warning engine**: camera types and average speed zones, road/direction-aware geometry, event grouping and global cooldown, independently configurable audio, no alarms for unrelated or unconfirmed objects.
- **P1 / WinCE UI**: simple original high-contrast screen, day/night, speed, limit sign, nearest camera distance, GPS status, one-touch mute while parked for initial tests; native/managed shell compatibility, sound mixing and resource measurements.
- **P1 / updates**: offline USB data imports, rollback, checksums and manifests; no flashing.
- **P2 / instrument cluster**: supported navigation repetition research, no raw CAN injection; if no verified interface, leave stock cluster unchanged.
- **Release gate**: build reproducible, no proprietary binaries or personal data, bench/parked validation, restore procedure, compatibility matrix, controlled usability testing. Main is development baseline; tag stable only after validation.
