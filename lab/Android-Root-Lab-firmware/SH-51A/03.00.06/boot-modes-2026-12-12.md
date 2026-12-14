# SH-51A 启动模式与 A/B 槽位实测

2026-12-12 在 Linux 主机通过 USB 测试 docomo AQUOS R5G。退出 9008 后，用户确认手机开机，电脑确认 Android 12 已启动完成。当前仍为 B 槽、`03.00.06`、锁定状态。未解锁、切槽、刷写、擦除或发送 EDL 加载程序。未取得分区镜像。

## 模式与实测结果

| 目标 | 入口 | 主机观察 |
| --- | --- | --- |
| 传统 Fastboot | Android 下请求 `adb reboot bootloader` | 约 22 秒后恢复 Android ADB，启动原因为 `bootloader`。轮询时未见可操作的传统 Fastboot 接口，无法排除短暂出现或存在其他入口。 |
| fastbootd | Android 下请求 `adb reboot fastboot` | 约 16 秒后见 `18d1:4ee0`，`is-userspace=yes`。可查询槽位、锁状态和分区大小，可请求重启。 |
| Recovery | fastbootd 下请求 `fastboot reboot recovery`，另从 Android 请求 `adb reboot recovery` | 两次分别约 17 秒、31 秒后恢复 Android 连接。后一次启动原因为 `reboot,userrequested,recovery`。未观察到可持续操作的 Recovery 菜单或 ADB，未验证 sideload。 |
| Qualcomm EDL | Android 下请求 `adb reboot edl` | 约 7 秒后见 `05c6:9008`，Linux 绑定 `qcserial`。经用户配合退出，重新出现 `04dd:9e02`。仅验证 USB 识别和退出，未验证存储读写或救砖能力。 |

SH-51A 手册给出的强制关机方式是长按电源键至少 8 秒，振动后松开。强制关机可能丢失未保存的数据。[docomo 英文手册第 38 页](https://www.docomo.ne.jp/english/binary/pdf/support/trouble/manual/download/SH-51A_E_syousai_10.pdf#page=38)

## fastbootd 只读查询

- `product=Banagher`，`version=0.4`，`secure=yes`，`unlocked=no`，`snapshot-update-status=none`。
- `current-slot=b`，`slot-count=2`。A、B 的 `slot-successful` 均为 `yes`，`slot-unbootable` 均为 `no`。两槽的 `slot-retry-count` 均返回 `Unknown variable`，剩余重试次数未知。
- `max-fetch-size` 返回 `Unknown variable`。本次没有确认可从锁定设备读出 boot 或整机固件的接口。[AOSP fastbootd 文档](https://source.android.com/docs/core/architecture/bootloader/fastbootd)
- fastbootd 报告 `version-os=11`，system 和 vendor 指纹均为 `SHARP/Banagher/Banagher:11/S3290/03.00.06:user/test-keys`。这些值不能用来判定 A 槽版本。正常启动的 Android 指纹见下文。

下表为 fastbootd 返回的分区大小，单位为字节。

| 分区 | A | B |
| --- | --- | --- |
| boot | 0x6000000 (96 MiB) | 0x6000000 (96 MiB) |
| recovery | 0x6400000 (100 MiB) | 0x6400000 (100 MiB) |
| system | 0x3784E000 | 0x37851000 |
| system_ext | 0x657BD000 | 0x657B2000 |
| vendor | 0x2AAEA000 | 0x2AAEA000 |
| product | 0xB8A52000 | 0xB8A52000 |
| odm | 0x13800000 | 0x13800000 |

`system_a` 和 `system_b` 均报告为逻辑分区。共享的 `super` 大小为 `0x3C4000000`，约 15.06 GiB。`dtbo` 和 `vbmeta` 均报告有槽位，B 槽大小分别为 `0x1800000` 和 `0x10000`。`vendor_boot` 和 `init_boot` 均未报告有槽位，查询其 B 槽分区时无法打开。

## 回退与备份判断

两槽都有成功启动记录。这次只验证了 B 槽能启动。A 槽的 system 比 B 小 12 KiB，system_ext 比 B 大 44 KiB，无法据此判断系统版本。A/B 回退主要处理更新后新槽尚未标记成功且重试耗尽的情况。已标记成功的 B 槽以后损坏时，不能保证设备自动切换到 A。共享存储发生故障也可能影响两槽。[AOSP A/B 更新](https://source.android.com/docs/core/ota/ab) · [槽位与重试规则](https://source.android.com/docs/core/ota/ab/ab_implement)

在取得匹配的原厂镜像或验证可用的恢复途径前，建议保留当前可启动的 B 槽，避免仅为确认 A 槽版本而切槽。

## 退出 9008 后复核

```text
USB 04dd:9e02
adb get-state = device
sys.boot_completed = 1
ro.build.fingerprint = DOCOMO/SH-51A/SH-51A:12/S3290/03.00.06:user/release-keys
ro.boot.slot_suffix = _b
ro.boot.verifiedbootstate = green
ro.boot.vbmeta.device_state = locked
ro.boot.flash.locked = 1
```

## 第二轮检查（22:49 至 22:53）

本轮保留 B 槽，未执行切槽命令。第二次退出 9008 后，ADB 确认系统已完成启动，B 槽、锁定状态、绿色验证和版本号均与上轮一致。[返回 Android 的查询结果](slot-edl-20261212/return-android.txt)

### A 槽

通过系统自带的 lpdump 分别读取 [super 元数据 0](slot-edl-20261212/lpdump-0.txt) 和 [super 元数据 1](slot-edl-20261212/lpdump-1.txt)。二者均列出了 system、system_ext、product、vendor、odm 的 A/B 分区。两份表中 A 的五个分区起始扇区和长度逐一相同。两份表中的 B 布局存在差异，元数据 1 的尺寸与上一轮 fastbootd 查询一致。第二次退出 9008 后重新读取并逐字节比较，两份表各自与进入前相同。此检查只覆盖分区布局。

普通 ADB shell 无权读取 system_a 和 vbmeta_a，保留的五条 SYSTEM_BOOT 构建记录都为 03.00.06，未提供 A 的版本证据。运行中 B 槽的系统指纹标为 Android 12，vendor 和 bootimage 的指纹则标为 Android 11。无法将 fastbootd 的 Android 11 字样当成 A 槽版本。[AOSP 11 查询指纹的实现](https://android.googlesource.com/platform/system/core/+/refs/tags/android-11.0.0_r48/fastboot/device/variables.cpp)

未找到可靠的一次性启动 A 槽入口。[AOSP 11 fastbootd](https://android.googlesource.com/platform/system/core/+/refs/tags/android-11.0.0_r48/fastboot/device/commands.cpp) 在锁定时拒绝 set_active。夏普实机未发送此命令，无法断言厂商实现完全相同。若被接受，[切槽会更改启动元数据及重试状态](https://source.android.com/docs/core/ota/ab/ab_implement)。旧系统可能受[防回滚机制](https://source.android.com/docs/security/features/verifiedboot/boot-flow)限制。尚无已验证的独立切回 B 槽手段。

### 9008 接收测试

Linux 在原 USB 端口识别到 05c6:9008，速率 480 Mbit/s。主机临时接管 USB 接口 0，完成一次 Bulk IN 接收，释放后确认 qcserial 已重新绑定。收到 48 字节 Sahara HELLO，版本 2，兼容版本 1，max_length 1024，mode 0。仅验证了设备向主机发送首包。测试程序未发送协议应答、加载程序或存储命令，未测试读取分区或刷写。启动正常时能进 9008 也不能证明 Android 无法启动时能以同样方式进入。

[接收记录](slot-edl-20261212/edl-receive.txt) · [记录校验值](slot-edl-20261212/SHA256SUMS) · [Linux 内核的 Sahara 消息结构](https://github.com/torvalds/linux/blob/master/drivers/accel/qaic/sahara.c)
