# VP2 hardware research

Initial target under investigation: Fiat 500X (2016), Continental VP2 5-inch EU, family 334 candidate, software 12.00.08.02. Next candidate 13.00.65.02 (334), not verified for installation. Do not confuse with modern Uconnect 5 branding or VP2 CO 13.00.78.01. No firmware image or device-specific private identifiers published.

Owner-reported engineering-menu free resources: approximately 46.5 MiB RAM and 73.6 MiB storage. Partition writability, physical RAM and actual display viewport are TBD. Factory GPS presence is unknown.

Reference: [Enhance Uconnect 5](https://github.com/moppeeer/enhance-uconnect-5) documents its own Alfa Romeo MiTo VP2 CO 13.00.78.01, WinCE/.NET CF plugin, factory AutoLauncher and read-only Continental SDK. Its PCF phone bridge uses Android and is not evidence of iPhone GPS compatibility. Its project is AGPL-3.0-only; no source imported here. If reused later, review license compatibility and preserve attribution.

## Research acceptance criteria

- Verify part number, hardware/market, package manifest and manufacturer compatibility; compare originals 12.x and exact 334 13.x offline.
- Locate SDK/OS references and prove executable/plugin launch in a controlled bench or parked-car test; obtain matching files legitimately and keep them local.
- Establish backup/recovery and a reversible application-only installation. No flash or installer bundled.
- Determine GPS receiver presence, actual exposed serial ports and supported wireless/USB profiles. Show a fresh valid fix and loss-of-fix state.
- Test read-only speed SDK and compare against dashboard while stationary/controlled test.
- Investigate navigation repetition capability of combination instrument; read-only observation first. If unsupported, keep display on head unit.
- Prove audio coexistence with radio, calls and warning sounds.
