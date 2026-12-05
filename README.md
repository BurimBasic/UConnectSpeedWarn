# UConnectSpeedWarn

> **Release-only public repository.** Active development has moved to a private workspace. The existing source is an archived early development snapshot, not a stable installable release. Future public updates will be reviewed releases only. No proprietary firmware or private research artifacts will be published.

**Open-source offline speed-limit and road-alert assistant for Continental VP2 5-inch Uconnect.**

Независимый проект для штатных мультимедийных систем Fiat/Alfa Romeo с Continental VP2 и Windows CE. Не замена прошивки и не навигатор с картами. Основное приложение, камеры, дорожные ограничения и настройки должны жить на магнитоле. Смартфон не обязателен; готовый NMEA GPS-сервер на iPhone — один из опциональных источников координат, если транспорт окажется совместимым.

## Status / Состояние — 0.1-dev

- [x] Portable C++03 reference engine, no external dependencies.
- [x] NMEA RMC parser with checksum validation and invalid/stale-fix handling.
- [x] Geographical distance, heading filtering and speed-dependent lookahead.
- [x] Speed warning with configurable sound threshold and hysteresis.
- [x] Camera sound on/off, overspeed-only mode and suppression of repeated alerts.
- [x] CSV compiler and read-only compact local camera database.
- [ ] Road-segment speed limits and map matching (currently the limit is an input).
- [ ] GPS hardware/transport discovery; WinCE build and UI integration.
- [ ] Local database update/rollback and real, licensed datasets.
- [ ] Instrument-cluster integration (research only).
- [ ] Bench and parked-car validation.

**No installable head-unit binary yet.** Desktop tests do not certify Windows CE compatibility. The direction-only camera detector may confuse adjacent roads or bends; distance is straight-line, not along-road. The data in this repository are entirely synthetic.

## Quick start / Запуск тестов

Linux/macOS with a C++ compiler supporting C++03, make and Python 3:

```sh
make test
make demo
python3 tools/pack_cameras.py data/synthetic.csv build/cameras.bin
```

Read [architecture](docs/ARCHITECTURE.md), [hardware research](docs/VP2.md), [database format](docs/DATA_FORMAT.md) and [roadmap](docs/ROADMAP.md).

## Safety and privacy

Use actual road signs and vehicle instruments as authoritative. Alerts are advisory and may be wrong or unavailable; a configurable sound offset is not permission to exceed the speed limit. Never operate debugging controls while driving. No raw CAN writes, firmware updates, automatic installers, or attempts to override safety-critical displays are included. Vehicle testing requires exact hardware compatibility, a recovery plan and a stationary vehicle. Do not publish VINs, device serials, journey logs or original manufacturer binaries. No proprietary SDK or third-party datasets are distributed here.

Independent project, not affiliated with Fiat, Stellantis or Continental. Original code: MIT (see LICENSE). External datasets and software retain their own licenses.
