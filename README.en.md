# VitaBTVolume

Use the PS Vita volume buttons and native volume indicator with Bluetooth headphones that play audio but leave the system volume bar greyed out. No VPK or companion app is required.

**[Download vitabtvolume.skprx](https://github.com/Disc13/VitaBTVolume/releases/latest/download/vitabtvolume.skprx)** · [Release notes and checksum](https://github.com/Disc13/VitaBTVolume/releases/latest) · [中文安装教程](README.md)

The test build was verified on a PS Vita running firmware 3.65 with vivo TWS 3e earbuds. The release removes diagnostic logging. Other device and firmware combinations remain unverified. If your headphones already respond to the Vita buttons, the two volume controls could act together.

## Installation

1. Use a PS Vita with taiHEN kernel plugin support and VitaShell. Back up your active taiHEN configuration, usually `ur0:tai/config.txt`. If both ux0 and ur0 contain a configuration, edit only the active one.
2. Transfer **vitabtvolume.skprx** via FTP or USB. Use VitaShell to place it at `ur0:tai/vitabtvolume.skprx`. Keep the filename lowercase.
3. Add the path below your existing `*KERNEL` heading, before the next section. Keep all other necessary entries, especially storage drivers. Disable overlapping volume or Bluetooth audio plugins for the first test.

   ```ini
   *KERNEL
   ur0:tai/vitabtvolume.skprx
   ```

4. Save and reboot fully. Do not hot-load or unload. When upgrading, replace the existing file and reboot without duplicating its entry.
5. Keep the earbuds out of your ears for the first test. If the plugin is inactive, audio may play at full volume. Connect, play game or home screen music, wait two seconds and press Volume Down.

## Controls

- Tap + or − for 2 dB steps. Hold to repeat. The range is −60 to 0 dB, with −12 dB as the initial setting.
- Press both buttons together to toggle mute. Volume Up also restores the previous level. Pressing Down at the minimum mutes.
- The first two audible levels share one bar segment. Zero indicates mute. The indicator may lag during rapid changes.
- The last setting is shared by all headsets and saved after about 1.2 seconds in `ur0:data/VitaBTVolume/config.bin`. Rename that file and reboot to reset.

## Troubleshooting

The plugin listens for buttons while compatible Bluetooth music is streaming. Pairing alone is insufficient. It processes 2048-byte stereo PCM blocks and leaves other formats, speakers and wired audio alone. Native indicator support requires a matching Bluetooth route and system control mode. If the bar stays grey, [report your firmware, headset, playback scenario and other audio plugins](https://github.com/Disc13/VitaBTVolume/issues).

To uninstall, comment out the plugin line with `#`, reboot and remove the file. If startup fails on an Enso setup supporting plugin bypass, hold L while powering on and restore the backed-up configuration.

See the [Chinese README](README.md) for build commands and references.
