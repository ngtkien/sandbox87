# Linux setup

Run these commands from the repository root. The rules use systemd-logind to grant access to the active local session. Only installing the system rules and packages needs root. Never run Vial or the tray service with `sudo`.

## Vial access

Install the [Vial rule](../udev/70-sandbox87-vial.rules) if Vial cannot open the board:

```sh
sudo install -Dm644 udev/70-sandbox87-vial.rules /etc/udev/rules.d/70-sandbox87-vial.rules
sudo udevadm control --reload-rules
```

Unplug and reconnect normally. This matches `de29:7335`, interface `01`. It grants configuration access, not DFU access. The [Vial Linux guide](https://get.vial.today/manual/linux-udev.html) covers other distributions.

## Layer indicator

The indicator needs this firmware, a graphical systemd user session and a StatusNotifierItem tray such as Noctalia. It shows **L0** (base), **L1** (media), **L2** (navigation) or **L3** (F13–F24). The numbers follow the keyboard. The names describe the supplied layout, not custom Vial assignments. A dash means no recent report arrived.

On CachyOS or Arch Linux:

```sh
sudo pacman -S --needed python-dbus python-gobject python-cairo
sudo install -Dm644 udev/70-sandbox87-layer.rules /etc/udev/rules.d/70-sandbox87-layer.rules
sudo udevadm control --reload-rules
install -Dm755 linux/sandbox87-layer "$HOME/.local/bin/sandbox87-layer"
install -Dm644 linux/sandbox87-layer.service "$HOME/.config/systemd/user/sandbox87-layer.service"
systemctl --user daemon-reload
systemctl --user enable --now sandbox87-layer.service
```

Reconnect the keyboard normally. If you updated an existing installation, run `systemctl --user restart sandbox87-layer.service`. Hold Menu to check for L1. If you loaded the [CachyOS profile](../profiles/SandBox87-CachyOS.vil), tap Scroll Lock to cycle and Pause to return to L0.

### If the icon is missing or shows a dash

```sh
systemctl --user status sandbox87-layer.service
journalctl --user -u sandbox87-layer.service -n 20 --no-pager
ls -l /dev/sandbox87-layer
busctl --user status org.kde.StatusNotifierWatcher
```

A missing device link usually means the layer rule has not applied or the keyboard lacks the status interface. A missing watcher means the desktop needs a compatible tray. The indicator supports one SandBox87 at a time.

### What the tray reads

The [layer rule](../udev/70-sandbox87-layer.rules) creates `/dev/sandbox87-layer` for interface `03` on this Vial build. The service opens it read-only. The board sends 32 bytes on layer changes and once per second: ASCII `SB87`, protocol byte `1`, the highest active layer (0–3) and 26 zero bytes. It sends no keycodes or macro text on this interface. The service does not open the Vial configuration interface or the keyboard input device.

### Remove the indicator

```sh
systemctl --user disable --now sandbox87-layer.service
rm "$HOME/.local/bin/sandbox87-layer" "$HOME/.config/systemd/user/sandbox87-layer.service"
systemctl --user daemon-reload
sudo rm /etc/udev/rules.d/70-sandbox87-layer.rules
sudo udevadm control --reload-rules
```

Reconnect the keyboard to apply the change. This leaves the Vial rule in place.
