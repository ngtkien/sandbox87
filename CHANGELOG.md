# SandBox87 Vial v1.0.0

First stable release for the **Fox Lab Sand Glass Ergo 80%**, Leo Deng SandBox87 hot-swap PCB with STM32F303CCT6 (`de29:7335`). Not for the 70% or SandAT.

- Native Vial support for all 90 keys, four layers and physical unlock with Esc + Backspace.
- White backlight with steady, breathing, heartbeat and reactive modes. Menu + F8 changes the effect. Menu + F9 changes the speed.
- Optional CachyOS profile: Scroll Lock cycles layers, Pause returns to L0 and Print Screen sends Super + Shift + S.
- Optional Linux tray indicator for the active layer. The original VIA definition is also included for owners who only need to remap the stock board.

**Before updating:** export your layout in Vial and verify a full backup of your own board. This build uses a new Vial build ID and can reset saved settings. Read `docs/firmware.md` before entering DFU. For Linux permissions and the tray, see `docs/linux.md`.

**Test coverage:** the preceding 0.0.4 build ran on one board. USB DFU readback matched, Vial retained the keymap during that upgrade, and the tray followed L0–L3 in Noctalia. The v1.0.0 image was built and checked offline. It has not been flashed on hardware.

## Downloads

- `SandBox87-vial-v1.0.0.bin` — firmware with an STM32 DFU suffix.
- `SandBox87-vial-v1.0.0-source.tar.xz` — this port and the corresponding Vial-QMK build sources, including the required library sources and license notices.
- `SHA256SUMS` — download alongside both files and run `sha256sum -c SHA256SUMS`.
