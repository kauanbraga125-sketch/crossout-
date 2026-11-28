# PS4 USB Link Fixer v1.3 beta

Independent homebrew for maintaining Itemzflow symbolic links. Never moves or rewrites PKG files.

## 14.02 compatibility investigation
- Validate existing GoldHEN access response and error flags; no guessed SDK ABI.
- Require read-only directory and link API probes before repair.
- Scan canonical USB0-7; report mount and alternate /usbN paths separately (alternate paths are diagnostic only).
- Refuse repair when a possible target cannot be read or validated.
- Preserve original backup, verification, rollback, title filters, game/update/DLC handling.
- Log to /data/ULFX00001-v13-scan.txt when writable; each title shows the link, original target and per-USB errno (-1 not probed, 0 success).
- Host CI tests the native directory adapter with fake kernel responses (not real console syscalls). The package validator checks both version fields against the Makefile.

## Test on console
Enable GoldHEN, open app, press Triangle. Check SDK, CF, FS probe, USB counts. Compare to file manager. Test one HD then two, and inspect FIFA details. Only repair a uniquely validated canonical destination. Keep the log if access fails.

14.02 hardware compatibility is NOT confirmed by host tests. Previous version remains in Git history.

Build: OpenOrbis SDK 0.5.4 / GitHub Actions.
