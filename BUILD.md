# VitaBTVolume 技术说明与构建

插件在 SceAVConfig 调用 ksceBtSendAudio 时，对匹配的 2048 字节、16 位双声道 PCM 块做定点衰减，每次切换用 512 帧过渡。原生条通过调整 SceShell 的控制模式和音量查询结果实现，仅在检测到蓝牙流、蓝牙输出标志和控制模式 4 时启用。插件不绘制额外界面，不主动写入系统主音量。

安装 [VitaSDK](https://vitasdk.org/) 和 [taiHEN 开发库](https://github.com/yifanlu/taiHEN)，设置 VITASDK 并将其 bin 目录加入 PATH。在源码目录执行：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cc -std=c11 -O2 test.c -o build/test && build/test
```

输出文件为 `build/vitabtvolume.skprx`。最后一行使用主机 C 编译器测试按键、增益、配置及音量条条件，不需要连接 PSV。

感谢 [Bluetooth Turbo](https://github.com/juanjsebgarcia/vita-turbo-bluetooth/blob/main/kernel/bteq.c) 对蓝牙发送接口的研究，以及 [EQVita](https://github.com/shev0k/EQVita) 提供的音频处理和输出识别参考。
