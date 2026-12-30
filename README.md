# SandBox87 Vial

Unofficial firmware for the **Fox Lab Sand Glass Ergo 80%** with the Leo Deng SandBox87 hot-swap PCB. The two halves share a 6 × 18 matrix with 90 keys, including two B keys and two spacebars.

This port targets the **STM32F303CCT6** revision (`DE29:7335`). Do not flash it on the 70%, SandAT or a different PCB just because the case looks similar.

## Do I need to flash?

- **I want to remap the stock keyboard.** No. In [Vial Desktop](https://get.vial.today/download/), choose **File → Sideload VIA JSON** and open [SandBox87-VIA-v2.json](SandBox87-VIA-v2.json). The original firmware uses VIA protocol 9. On the board tested, only layer 0 had a usable factory map.
- **Vial already shows four layers without a JSON file.** Save your layout first. You can change the keymap in Vial without rebuilding. For one-key layer switching, see the [CachyOS profile](#cachyos-profile).
- **I want the lighting effects and live layer indicator.** These need this port. Read the [backup, installation and recovery guide](docs/firmware.md) before you write anything. The guide also covers updates with the case closed.

On Linux, see [USB permissions and the tray indicator](docs/linux.md). Vial and the tray use separate interfaces. You can install either one on its own.

## Default keys

Menu is next to Right Shift. Tap it for the Application key, or hold it to reach the other layers. The two light keys sit below Esc.

| Keys | Action |
| --- | --- |
| Upper light key | Step through brightness levels, including off |
| Lower light key | Toggle the white backlight |
| Hold Menu | L1: media controls on F1–F7 and the arrows |
| Hold Menu and the lower light key | L2: H/J/K/L for arrows, Y/U/I/O for Home/Page Down/Page Up/End |
| Hold Menu and the upper light key | L3: F1–F12 send F13–F24 |
| Menu + F8 | Cycle steady, breathe, heartbeat and reactive lighting |
| Menu + F9 | Cycle normal, fast and slow animation speeds |
| Esc + Backspace | Hold when Vial asks you to unlock the board |

The white LEDs share one brightness setting. Caps Lock has its own indicator. In reactive mode the LEDs fade to black after each keypress. Vial's **Breathing** switch starts or stops the selected animation. The board remembers the effect and speed after you unplug it.

## CachyOS profile

**Save your current layout first.** In Vial Desktop, choose **File → Load saved layout** and select [SandBox87-CachyOS.vil](profiles/SandBox87-CachyOS.vil). This replaces all four key layers on the native port. It is not a VIA definition.

- **Scroll Lock** cycles L0 → L1 → L2 → L3 → L0. The layer stays active when you release the key.
- **Pause** returns to L0. On L0 it still sends Pause.
- **Print Screen** sends Super + Shift + S on every layer. Bind that shortcut to region capture in your desktop settings. The default firmware keeps ordinary Print Screen.

The [Linux tray indicator](docs/linux.md#layer-indicator) shows the highest active layer, including temporary layers. It does not show the operating system's keyboard language.

## Hardware and license

The port was tested on one SandBox87. The [release notes](CHANGELOG.md) distinguish hardware tests from checks on the published build. The layout drawing is for key selection, not plate fabrication.

[GPL-2.0-or-later](LICENSE) for this port. The [build guide](docs/firmware.md#build-from-source) lists the Vial-QMK and ChibiOS sources. Their license notices apply to those components. Hardware reference: [Fox Lab / KeepCalm](https://geekhack.org/index.php?topic=117246.0). No vendor firmware or personal flash dumps are included.
