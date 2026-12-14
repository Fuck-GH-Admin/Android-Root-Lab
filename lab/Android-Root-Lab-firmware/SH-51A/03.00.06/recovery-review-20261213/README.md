# SH-51A 独立恢复入口核对

2026-12-13，设备已正常开机。本次仅使用 Android 只读查询与主机侧资料分析，未要求手机重启。与 12 月 12 日的 B 槽基线相比，[新采集的状态和两份分区表](../../../../runs/20261213-105526-orxmfk0u/)均一致。

## 选回 B 的条件

1. 即使 Android 无法启动，也能进入一个已知的恢复界面或连接模式。
2. 该模式能在锁定的 SH-51A 上选择现有的 B 槽，或者有经过验证的本机原厂恢复方案。仅能枚举 USB 或识别芯片还不够。

[前次关机测试](../edl-qdl-20261212/README.md)中，主机在关机和正常开机之间未观察到 9008。当前没有证据表明上述条件同时成立。没有用切槽或破坏启动来试验回退。

## 新证据

- [实机查询](android-readonly.txt)确认机型 SH-51A，平台 kona，开启 A/B 和动态分区。设备声明 android.hardware.boot@1.1::IBootControl/default，能看到 abl、xbl、boot、recovery、vbmeta 的两套分区名，以及 misc、super。分区名不能证明对应镜像可启动。[AOSP 的启动控制接口](https://android.googlesource.com/platform/hardware/interfaces/+/refs/heads/main/boot/1.0/IBootControl.hal)定义了选槽功能。设备声明该接口不能证明普通 ADB shell 能调用它，也不能证明高通 9008 提供这个服务。
- [高通 QDL 文档](https://github.com/qualcomm/qdl/tree/eff21f22b6e30a65acf37913b4648eb349961d1c)的 --slot 指多存储设备的选择。其独立 chipinfo、reset 命令均没有 Android 选槽功能。
- 已从 [docomo 官方站点](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf)保存本机 Android 12 版完整手册，共 282 页。PDF [第 53 页](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=53)是强制关机，[第 234 页](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=234)是安全模式。在可提取文本中未找到 9008、Fastboot、Bootloader、リカバリ 或 ブートローダー 相关说明。去除空白后的三个 EDL 子串均为英文单词片段，见[检索统计](term-counts.txt)。手册未说明某入口不能证明硬件不支持它。
- 检查了 [Sharp 03.00.02 源码](../../03.00.02/README.md)。其中 Linux 内核 drivers/power/reset/msm-poweroff.c 处理运行系统发起的重启请求。该归档未找到匹配的 ABL、XBL 镜像或 AndroidBoot 实现，不能借此确定关机状态的按键处理，更不能外推现行 03.00.06 的行为。
- [Sharp 机型页](https://k-tai.sharp.co.jp/support/d/sh51a/index.html)和 [docomo 机型页](https://www.docomo.ne.jp/support/product/sh51a/)未提供可核验的本机离线选槽工具。docomo 已结束常规维修受理和更新分发。

## 后续判断

有明确适用于 docomo SH-51A 的关机入口资料后，先在正常关机条件下复核其 USB 和屏幕表现，再判断锁定状态支持的操作。若仅能进入 9008，仍需另行确认厂商支持的恢复能力。保留当前 B 槽，不把通用高通按键、充电黑屏或软件重启应答当作恢复能力证据。
