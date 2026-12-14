# SH-51A 9008 维护与关机按键测试

2026-12-12，北京时间。2026-12-13 根据 5 份校验通过的本地原始记录和用户对按键的反馈重建这份报告。原报告文件大小为 0 字节。

**结论**　从正在运行的 Android 可进入 9008 并使用高通工具读取芯片信息。未证实能在 Android 无法启动时进入 9008，未找到可在当前状态下选择 B 槽的命令。未切槽、未上传刷机程序、未读写手机存储分区。

## 实测过程

- 23:06:58 从 Android B 槽发起 EDL 请求，23:07:09 识别 05c6:9008。高通 QDL 的 chipinfo 成功，协议版本为 Sahara 2。仅记录各识别字段是否返回，未保留序列号、芯片 ID 和公钥哈希的原值。[脱敏会话记录](adb-session.txt)
- 23:07:12 QDL reset 收到确认，工具检查 USB 仍在线，退出码为 1。23:08:16 仍可见 9008。电脑在 23:08 重启，期间 USB 监测中断。主机恢复后有 USB 枚举错误 -71。没有证据能据此确定电脑重启的原因。用户确认长按了手机电源键，23:12:23 Android USB 恢复。软件复位不能作为可靠退出手段。[内核 USB 记录](kernel-usb.txt)
- 23:14:08 正常关机后 USB 断开。用户尝试保持连接并按双音量键加电源键，随后尝试拔下 USB、按双音量键时重连。两次均报告黑屏，主机未观察到新 USB 设备。仅按电源键后手机开机，23:15:56 恢复 04dd:9e02。仅凭黑屏无法认定进入 9008，不能由此推断按键失误或排除其他入口。[端口记录](cold-usb.txt)
- 23:16:29 系统已启动，SH-51A、Android 12、03.00.06、B 槽、锁定、绿色验证，启动原因 shutdown,userrequested。[末次状态](final-status.txt)

测试前后的 status.txt、lpdump-0.txt、lpdump-1.txt 分别逐字节相同。分区布局相同不能证明镜像内容相同。原始记录见[测试前](../../../../runs/20261212-230636-o15w3m7h/)、[手动退出后](../../../../runs/20261212-231246-q160d0v_/)和[按键测试后](../../../../runs/20261212-231609-cq1m6x2t/)。

## 工具边界

[高通 QDL 源码和说明](https://github.com/qualcomm/qdl/tree/eff21f22b6e30a65acf37913b4648eb349961d1c)说明 chipinfo 和独立 reset 可在 Sahara 阶段使用。该版本的 --slot 参数用于多存储设备编号，不能选择 Android 系统槽。详见[本地版本及帮助摘要](tool.txt)。本次无需变更 Linux 的全局 USB 配置。

[高通 QIL 用户指南](https://github.com/qualcomm/qcom-image-loader/blob/main/doc/User_Guide.md)列出部分设备可使用的双音量键开机方式。该通用指南没有确认 SH-51A 支持此组合。[SH-51A 用户手册第 38 页](https://www.docomo.ne.jp/english/binary/pdf/support/trouble/manual/download/SH-51A_E_syousai_10.pdf#page=38)在强制关机时提到振动提示。
