# VitaBTVolume

让 PS Vita 的实体音量键和原生音量条在蓝牙耳机上正常工作。适用于**耳机能播放声音，但按音量键时系统音量条变灰**的情况。一个内核插件即可使用，无需安装 VPK 或运行 EQVita。

**[下载 vitabtvolume.skprx](https://github.com/Disc13/VitaBTVolume/releases/latest/download/vitabtvolume.skprx)** · [版本与校验值](https://github.com/Disc13/VitaBTVolume/releases/latest) · [English guide](README.en.md)

## 安装前

- 需要支持 taiHEN 内核插件的 PS Vita 和 VitaShell。已在 **3.65 + vivo TWS 3e** 上验证测试版的按键调音和原生音量条。正式版移除了诊断代码，其他固件与耳机组合尚未验证。
- 如果原生蓝牙调音已经正常，不建议安装。插件会对匹配的蓝牙音乐流进行软件衰减，可能与耳机自己的调音叠加。原生条的适配只对特定系统状态生效。
- 首次测试先摘下耳机。插件未加载或音频格式不匹配时，可能听到原始音量。

## 安装

1. 从上面的下载链接取得 **vitabtvolume.skprx**。文件名保持全小写。GitHub 自动生成的 Source code 压缩包只包含源码。
2. 用 VitaShell 通过 USB 或 FTP 将文件传入主机，再复制到 **ur0:tai/vitabtvolume.skprx**。通过 USB 看到的存储卡根目录通常不是 ur0，请在 VitaShell 中核对最终位置。
3. 备份正在生效的 taiHEN 配置文件，通常为 **ur0:tai/config.txt**。如果 ux0:tai/ 下也有配置，先确认主机实际使用哪份。只修改生效的那份，不要删除其他配置。
4. 找到已有的 **`*KERNEL`** 段，在下一处以星号开头的段名之前加入下面的插件路径。已有段名不用再写一次。

   ```ini
   *KERNEL
   ur0:tai/vitabtvolume.skprx
   ```

   保留其他插件，特别是存储驱动。若曾安装 EQVita、其他蓝牙音频或音量插件，建议先在相应加载行前加 `#` 暂停加载，避免重复处理。
5. 保存配置，**完整重启**。不要热加载或热卸载内核插件。
6. 连接耳机并播放桌面 BGM 或游戏音乐，等两秒后按音量减。确认声音和音量条一起变化，再试加音量、静音和断开蓝牙后的外放。

**从测试版升级**　备份旧插件，用同名文件覆盖并重启。已有正确加载行时不要重复添加。原来的音量配置继续生效，旧日志不会自动删除，正式版也不会继续写入。

## 按键与设置

| 操作 | 效果 |
| --- | --- |
| 单击音量加 / 减 | 每次调整 2 dB |
| 按住一个音量键 | 连续调整 |
| 同时按下两个音量键 | 静音，再按一次恢复 |
| 静音时按音量加 | 恢复之前的档位 |
| 最低档再按减 | 静音 |

首次默认 **−12 dB**，可调范围为 −60 至 0 dB。0 dB 保持原始音量。原生条用零格表示静音，最低两个非静音档位都显示一格。

所有蓝牙耳机共用同一档位。最后一次调整后约 1.2 秒保存到 `ur0:data/VitaBTVolume/config.bin`。如需重置，可将该文件改名备份后重启。

## 排查与卸载

- **按键无效**　确认正在播放蓝牙音乐。仅连接耳机但没有音频流时，插件不会处理按键。检查文件名、加载段和配置文件是否正确，然后重启。
- **声音能调，条仍然灰色**　原生条只在系统桌面返回特定蓝牙状态时启用。请在 [Issues](https://github.com/Disc13/VitaBTVolume/issues) 提供固件版本、耳机型号、播放场景和其他音频插件名称。
- **卸载或回退**　在加载行前加 `#` 或恢复原配置，重启后再移除文件。若无法正常启动，在支持按住 L 跳过插件的 Enso 环境下按住 L 开机，再恢复备份。
- **已知限制**　不处理外放、有线耳机和通话格式。音量条按系统查询时机刷新，快速连按时显示可能稍有延迟。

## 技术说明与构建

插件在 SceAVConfig 调用 ksceBtSendAudio 时，对匹配的 2048 字节、16 位双声道 PCM 块做定点衰减，每次切换用 512 帧过渡。原生条通过调整 SceShell 的控制模式和音量查询结果实现，仅在检测到蓝牙流、蓝牙输出标志和控制模式 4 时启用。插件不绘制额外界面，不主动写入系统主音量。

安装 [VitaSDK](https://vitasdk.org/) 和 [taiHEN 开发库](https://github.com/yifanlu/taiHEN)，设置 VITASDK 并将其 bin 目录加入 PATH。在源码目录执行：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cc -std=c11 -O2 test.c -o build/test && build/test
```

输出文件为 `build/vitabtvolume.skprx`。最后一行使用主机 C 编译器测试按键、增益、配置及音量条条件，不需要连接 PSV。

感谢 [Bluetooth Turbo](https://github.com/juanjsebgarcia/vita-turbo-bluetooth/blob/main/kernel/bteq.c) 对蓝牙发送接口的研究，以及 [EQVita](https://github.com/shev0k/EQVita) 提供的音频处理和输出识别参考。
