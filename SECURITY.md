# Security

Use a trusted computer to configure or flash the keyboard. A USB keyboard can send keystrokes as soon as it starts. A valid DFU suffix or checksum does not prove who built the firmware.

- The firmware requires a physical Esc + Backspace unlock for protected Vial operations. It refuses builds with `VIAL_INSECURE` defined. Ordinary remapping does not require an unlock. Close untrusted applications and revoke browser HID permissions you no longer need.
- The [Linux rules](docs/linux.md) grant the active session access to selected HID interfaces, not every device with a keyboard usage. USB identifiers are not authentication. Install only the rules you need.
- The tray reports the active layer to the desktop. Other applications in your session can see it. The status report contains no individual keystrokes.
- A full flash backup can contain saved keymaps and macros. Keep backups private. Do not put passwords in macros or publish a personal `.vil` export without reviewing it.

## Reporting a problem

For a security issue, email the maintainer privately using the address on the release tag (`git for-each-ref --format='%(taggeremail)' refs/tags/v1.0.0`). Include the PCB revision, firmware version, operating system and steps to reproduce the issue. Do not attach a raw flash dump, secret key sequence or personal profile. For a bug in Vial-QMK, also contact the [upstream project](https://github.com/vial-kb/vial-qmk).
