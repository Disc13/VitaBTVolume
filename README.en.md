# VitaBTVolume

**[Download plugin](https://github.com/Disc13/VitaBTVolume/releases/latest/download/vitabtvolume.skprx)** · [All releases](https://github.com/Disc13/VitaBTVolume/releases) · [简体中文](README.md)

VitaBTVolume restores hardware volume controls and the native volume bar on PS Vita when connecting Bluetooth headphones greys out the volume bar.

Hold a button to adjust continuously, press both to mute, and keep your volume setting across restarts. The plugin starts automatically. The Vita still controls the built-in speakers and wired headphones as usual.

## Installation

You need a PS Vita with taiHEN plugin support and VitaShell. If the volume buttons already work with your Bluetooth headphones, you can skip this plugin.

1. [Download vitabtvolume.skprx](https://github.com/Disc13/VitaBTVolume/releases/latest/download/vitabtvolume.skprx) and transfer it to your Vita over USB or FTP.
2. In VitaShell, copy the file to `ur0:tai/`. Check that the full path is `ur0:tai/vitabtvolume.skprx`.
3. Back up and open your active `config.txt`, usually `ur0:tai/config.txt`. Add **only the following line** at the end of the existing `*KERNEL` section, before the next heading that starts with `*`.

   ```text
   ur0:tai/vitabtvolume.skprx
   ```

4. Save the file and reboot your Vita.

**Keep your headphones off for the first test.** Connect them, play music in a game or on the home screen, and press Volume Down a few times. Check that the volume has dropped before putting them on.

## Controls

Use the volume buttons on top of the Vita while Bluetooth audio is playing.

| Action | Result |
| --- | --- |
| Tap `+` or `−` | Raise or lower the volume by one step |
| Hold `+` or `−` | Adjust continuously |
| Press `+` and `−` together | Mute or unmute |
| Press `+` while muted | Restore the previous level |

The plugin remembers one setting for all Bluetooth headphones. It starts at −12 dB and adjusts in 2 dB steps up to the original volume.

## FAQ

**Why don’t the buttons work after I connect?**

Start playing audio first. The plugin responds to button presses only while Bluetooth audio is streaming. If the buttons still do nothing, check that the path in your active `config.txt` matches the file location. Try temporarily disabling other volume or Bluetooth audio plugins and rebooting.

**Why does the sound change but the bar stays still?**

The two quietest audible levels share one segment. The bar may also take a moment to catch up with rapid button presses. If it stays grey, [open an issue](https://github.com/Disc13/VitaBTVolume/issues) with your firmware version, headphone model and any other audio plugins you use.

**How do I update, reset or uninstall?**

- **Update** — Replace `ur0:tai/vitabtvolume.skprx` and reboot. Keep the existing configuration entry.
- **Reset volume** — Rename `ur0:data/VitaBTVolume/config.bin` to `config.bin.bak` and reboot.
- **Uninstall** — Add `#` at the start of the plugin line, save and reboot. You can then delete the plugin file. If the Vita fails to boot and your Enso setup supports skipping plugins, hold `L` while powering on and restore your configuration backup.

---

[Report an issue](https://github.com/Disc13/VitaBTVolume/issues) · [Build instructions and credits](BUILD.md)
