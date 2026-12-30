# Installing and recovering SandBox87 firmware

Check the PCB before the first flash. This guide covers the Leo Deng SandBox87 with an STM32F303CCT6, 256 KiB internal flash and USB ID `de29:7335` in normal mode. The STM32 DFU ID alone cannot identify a keyboard.

Have a second keyboard or another way to type. Save your layout in Vial. A new Vial-QMK build can reset its settings even when you flash the same source twice. If you cannot reach the physical boot button, decide whether you can reopen the case if the new firmware fails to start.

## Choose the image

Use `SandBox87-vial-v1.0.0.bin` from the release, or [build it yourself](#build-from-source). With both release assets and `SHA256SUMS` in one directory, run:

```sh
sha256sum -c SHA256SUMS
image="$PWD/SandBox87-vial-v1.0.0.bin"
dfu-suffix -c "$image"
```

Stop on any error. The checksum detects a changed download, not a malicious publisher. The 16-byte DFU suffix should identify `0483:df11`. Use `dfu-util` 0.11 and `dfu-suffix` for the commands below. Keep the same shell open.

## Enter USB DFU

- **Case closed, running this port:** choose **Security → Reboot to bootloader** in Vial Desktop. Hold **Esc + Backspace** when prompted until Vial finishes unlocking. Close Vial before using `dfu-util`.
- **Original firmware or failed boot:** unplug USB, hold the blue PCB button, reconnect USB, then release the button. This may require opening the case.
- **Last resort on this port:** holding **Esc** while connecting USB invokes Bootmagic and can erase saved settings. This still needs working firmware.

Run `dfu-util -l`. Disconnect any other DFU device. Look for **one** `0483:df11` device with alternate setting 0 named `@Internal Flash /0x08000000/128*0002Kg`. If the geometry differs, stop. Unplug and reconnect normally to leave DFU without writing.

## Back up before writing

These commands read the entire chip twice into a new private directory. `-U` reads **from** the board. Keep the directory outside your source checkout.

```sh
umask 077
save=$(mktemp -d "$HOME/sandbox87-backup.XXXXXXXX") &&
printf 'Backup: %s\n' "$save" &&
dfu-util -d 0483:df11 -a 0 -s 0x08000000:262144 -U "$save/original.bin" &&
dfu-util -d 0483:df11 -a 0 -s 0x08000000:262144 -U "$save/second.bin" &&
test "$(wc -c < "$save/original.bin")" -eq 262144 &&
cmp "$save/original.bin" "$save/second.bin" &&
(cd "$save" && sha256sum original.bin > original.sha256) &&
echo 'Backup verified'
```

**Stop unless you see `Backup verified`.** Never disable read protection or mass erase the chip to get a backup. Keep the original somewhere private. It can contain typed macros and other settings.

## Flash and verify

`-D` writes **to** the board. Use only the verified image for this PCB. Leave USB connected while the commands run. For a local build, set `image="$PWD/build/SandBox87-vial.bin"` from the repository root first.

```sh
dfu-suffix -c "$image" &&
bytes=$(( $(wc -c < "$image") - 16 )) &&
test "$bytes" -gt 0 && test "$bytes" -le 262144 &&
test -n "$save" && (cd "$save" && sha256sum -c original.sha256) &&
dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D "$image" &&
dfu-util -d 0483:df11 -a 0 -s "0x08000000:$bytes" -U "$save/readback.bin" &&
cmp -n "$bytes" "$image" "$save/readback.bin" &&
echo 'Flash verified'
```

`dfu-util` removes the DFU suffix before writing, so the comparison excludes it. If verification fails, stay in DFU and check the image and USB connection. After `Flash verified`, unplug and reconnect without holding a key. Open Vial without a VIA JSON file. Check both B keys, both spacebars, the backlight and the four layers before loading a saved profile.

## Restore your own backup

Re-enter DFU and repeat the device and geometry checks. Set `save` to the private directory printed above if you opened a new shell. This restores the entire chip, including the old settings. Do not use another board's dump.

```sh
(cd "$save" && sha256sum -c original.sha256) &&
test "$(wc -c < "$save/original.bin")" -eq 262144 &&
dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D "$save/original.bin" &&
dfu-util -d 0483:df11 -a 0 -s 0x08000000:262144 -U "$save/restored.bin" &&
cmp "$save/original.bin" "$save/restored.bin" &&
echo 'Restore verified'
```

Reconnect normally after a successful comparison. For the original VIA firmware, use the [stock definition](../SandBox87-VIA-v2.json).

## Build from source

Use a Linux path without spaces, GNU Make, Git, Python 3.12, [QMK build dependencies](https://docs.qmk.fm/getting_started_build_tools), Arm GNU Toolchain 13.3.Rel1 and `dfu-util` 0.11. Run the commands as a normal user.

The release source archive contains sibling directories `sandbox87-vial` and `vial-qmk`. Enter `sandbox87-vial` and skip the Git commands if you extracted that archive. For a standalone checkout of this repository, fetch the pinned [Vial-QMK revision](https://github.com/vial-kb/vial-qmk/tree/dd43959ae5c08d8a28d38a1acf7b04e86b14a344) alongside it:

```sh
git clone --no-checkout https://github.com/vial-kb/vial-qmk.git ../vial-qmk
git -C ../vial-qmk checkout --detach dd43959ae5c08d8a28d38a1acf7b04e86b14a344
git -C ../vial-qmk submodule update --init lib/chibios lib/chibios-contrib lib/lufa lib/printf
```

Build from the `sandbox87-vial` directory:

```sh
python3.12 -m venv .venv
. .venv/bin/activate
python -m pip install qmk==1.2.0 -r ../vial-qmk/requirements.txt
make -j4 build
```

The Makefile links [the keyboard target](../keyboards/deng/sandbox87/) into the Vial-QMK tree, refuses to replace a different target and checks the DFU suffix. It creates `build/SandBox87-vial.bin` without touching the keyboard. Override `VIAL_DIR` for another trusted checkout. Upstream generates a random build ID, so local binaries need not match the release checksum.

The source archive includes the build inputs for this board, not a full SDK for other targets. The STM32 USB code uses LUFA's HID definitions even though the board is not an AVR. Each library retains its own license notices.

| Submodule | Revision |
| --- | --- |
| ChibiOS | `8bd61b804303f1614d574546c2dd735eeabb09f5` |
| ChibiOS-Contrib | `3ac181e4ca5cafddaf8b472baa1d09c2b24c77b6` |
| LUFA | `549b97320d515bfca2f95c145a67bd13be968faa` |
| printf | `c2e3b4e10d281e7f0f694d3ecbd9f320977288cc` |
