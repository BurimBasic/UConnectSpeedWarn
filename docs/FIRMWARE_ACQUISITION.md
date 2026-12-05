# VP2 firmware acquisition (research only)

Target candidate: **VP2_334_13.00.65.02** for Fiat 500X. Not verified compatible with the target hardware. Do not install VP2_CO merely because the version number matches.

Sources (checked 2026-12-05):
- [FIAT Forum archive](https://www.fiatforum.com/downloads/uconnect-firmware-13-00-65-02.461/): marked VP2 334, RAR, 320.9 MB, published hash `85d1ed54402a23a71377c215fe5a1604` (32 hex characters, likely MD5; not a vendor signature). Download permission required.
- [Original source discussion](https://www.fiatforum.com/threads/uconnect-5-firmware-update-13-00-80-01.455993/page-3): identifies Fiat project 334, original [Fiat server ZIP](http://download.witexedi.aftersales.fiat.com/VP/VP2_334_13.00.65.02.zip) and [Google Drive mirror](https://drive.google.com/open?id=1p7y50Pn8yXW8_is9nO3RplWJ96f4SNog). Mirror and original package contents not independently verified.
- [13.00.57.05 discussion](https://www.fiatforum.com/threads/uconnect-5-firmware-update-13-00-80-01.455993/): earlier candidate, useful for comparison.
- [Enhance Uconnect 5 firmware research](https://github.com/moppeeer/enhance-uconnect-5/tree/main/firmware): tools and methodology for a different hardware family (CO), not firmware binaries.

Prefer obtaining a matching archive through authorized Fiat service or original update media. The public repository stores provenance, original analysis scripts, checksums and notes only. Save vendor binaries in the ignored `local/firmware/` directory, never Git, Git LFS or public releases.

## Once obtained
1. Record source, filename and size; compute SHA-256 (`sha256sum FILE` or PowerShell `Get-FileHash FILE -Algorithm SHA256`). The forum RAR hash does not necessarily apply to a ZIP or different packing of the same contents.
2. Inspect archive listing and compatibility manifests offline. Do not run executables from the archive or put it in the vehicle.
3. Compare the candidate against exact hardware part number, market and current 12.00.08.02. Identify platform libraries, launch method and NAV/non-NAV distinctions.
4. Keep original package and extracted binaries local. Publish only non-sensitive metadata and original analysis.
5. No installation until compatibility, backup/recovery and safe power procedure are established.
