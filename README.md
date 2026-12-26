# VitaBTVolume

**[下载插件](https://github.com/Disc13/VitaBTVolume/releases/latest/download/vitabtvolume.skprx)** · [所有版本](https://github.com/Disc13/VitaBTVolume/releases) · [English](README.en.md)

VitaBTVolume 是一款 PS Vita 蓝牙音量插件。如果连接蓝牙耳机后音量条变灰，你可以用它恢复机身音量键和系统原生音量条。

支持长按连续调节、双键静音和音量记忆。安装后随系统启动，无需打开应用。外放和有线耳机仍由系统控制。

## 安装

需要一台能加载 taiHEN 插件的 PS Vita，并已安装 VitaShell。如果机身音量键已经能正常调节蓝牙音量，就不需要安装。

1. [下载 vitabtvolume.skprx](https://github.com/Disc13/VitaBTVolume/releases/latest/download/vitabtvolume.skprx)，通过 USB 或 FTP 传到 PS Vita。
2. 打开 VitaShell，把文件复制到 `ur0:tai/`。确认完整路径为 `ur0:tai/vitabtvolume.skprx`。
3. 备份并打开正在使用的 `config.txt`（通常是 `ur0:tai/config.txt`）。找到 `*KERNEL`，在该段末尾、下一个以 `*` 开头的标题之前，**只添加下面这一行**。

   ```text
   ur0:tai/vitabtvolume.skprx
   ```

4. 保存配置，重启 PS Vita。

**首次试听时先摘下耳机。** 连接耳机，播放游戏音乐或主界面背景音乐，按几次音量减。确认音量已降低后再佩戴。

## 按键

播放蓝牙音频时，使用机身顶部的音量键。

| 操作 | 效果 |
| --- | --- |
| 短按 `+` 或 `−` | 每次调高或调低一档 |
| 长按 `+` 或 `−` | 连续调节 |
| 同时按下 `+` 和 `−` | 静音，再按一次恢复 |
| 静音时按 `+` | 恢复之前的音量 |

音量会自动保存，所有蓝牙耳机共用同一设置。首次使用默认为 −12 dB，每档 2 dB，最高为原始音量。

## 常见问题

**连接了耳机，按键还是没反应？**

先播放一段音乐，插件只在蓝牙传输音频时响应按键。如果仍然无效，检查插件路径与配置中的路径是否一致，确认修改的是生效的 `config.txt`。如果还装了其他音量或蓝牙音频插件，可以暂时停用它们，重启后再试。

**声音变了，音量条却没动？**

最低两个非静音档位都显示一格。快速连按时，音量条也可能稍晚才刷新。如果音量条一直是灰色的，请在 [Issues](https://github.com/Disc13/VitaBTVolume/issues) 留下系统版本、耳机型号和正在使用的音频插件。

**如何更新、重置或卸载？**

- **更新**　用新版覆盖 `ur0:tai/vitabtvolume.skprx` 后重启。无需重复添加配置。
- **重置音量**　将 `ur0:data/VitaBTVolume/config.bin` 改名为 `config.bin.bak`，然后重启。
- **卸载**　在插件路径行首加上 `#`，保存并重启，再删除插件文件。若安装后无法正常启动，且你的 Enso 支持跳过插件，可按住 `L` 开机后恢复配置备份。

---

[反馈问题](https://github.com/Disc13/VitaBTVolume/issues) · [构建说明与致谢](BUILD.md)
