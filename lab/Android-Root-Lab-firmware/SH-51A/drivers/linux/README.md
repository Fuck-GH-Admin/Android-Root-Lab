# SH-51A Linux USB 支持

适用于 docomo AQUOS R5G SH‑51A 在 Android 系统启动且启用 USB 调试时的连接。Sharp Windows INF 中的 `USB\VID_04DD&PID_9DFB&MI_01` 对应实测的 USB 设备 `04dd:9dfb` 和 ADB 接口 `01`（类、子类和协议为 `ff/42/01`）。

Windows 包通过 INF 调用系统自带的 WinUSB。此 Linux 目录使用 Linux 的 USB 子系统、编译自上游的 libusb，以及限定到该设备和接口的 udev 权限规则。现有的 `adb` 和 `fastboot` 仍可按原来的方式使用。早期程序仅支持 04dd:9dfb。后续实测还发现 Android 04dd:9e02、fastbootd 18d1:4ee0、EDL 05c6:9008，当前规则仅匹配第一种。

运行 `./bin/sh51a-usb-check` 可检查本地 libusb 是否能打开这个设备。程序读取 USB 描述符并打开和关闭设备句柄，全程无需占用接口。

构建需要 Linux、Python 3.12 或更新版、C 编译器、make、pkg-config 和 libudev 开发文件。运行 `python3 build.py` 即可用从 [libusb 官方发行页](https://github.com/libusb/libusb/releases/tag/v1.0.29) 下载并放在同目录的 libusb-1.0.29.tar.bz2重新构建。库通过相对路径从同目录下的 `lib/` 加载。导出的 Linux x86‑64 二进制针对当前主机构建。

`70-sh51a-android-usb.rules` 适用于使用 systemd‑udev 和 logind 的 Linux 桌面，按当前登录会话授予设备权限。当前主机已经能使用 ADB，因此规则保存在本地目录中备用。

[Sharp 驱动说明](https://k-tai.sharp.co.jp/support/developers/driver/index_en.html) · [libusb v1.0.29 上游发布](https://github.com/libusb/libusb/releases/tag/v1.0.29) · [Android 的 Linux USB 设备说明](https://developer.android.com/studio/run/device)
