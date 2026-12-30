当前相机已连接这台 Windows 系统电脑上，请帮我安装 / 更新 Sony ZV-E10（第一代，ILCE-ZV-E10）的**三功能精简版插件**到我的相机里，GitHub 仓库 `qq9707856/ZVE10-Plugin-3F`。

先完整读仓库里的 `AGENTS.md` 和 `.agents/skills/zve10-plugin-install/SKILL.md`，严格按它的分步流程走。不许跳过前置体检，不许做成一键脚本、批处理或无人值守安装器。

我是零基础、不敲命令：命令、探测、文件下载与传输都由你完成；但 **Zadig 里的驱动安装界面操作（选设备、切 Target、点 Replace Driver）必须由我亲自完成**，你只负责下载、以管理员身份启动它，并口头告诉我该认哪一行。我只负责确权动作 —— UAC 点「是」、Zadig 里的全部界面操作、相机上按键和菜单。

不要每步等我回「继续」，一路往下推进，自己做完再汇报。只有这五种情况才停下说清楚：① 必须我亲自点击/按键/看相机屏幕；② 判据不符、报错或校验不通过；③ 需要我同意（改 `warm.mode`、卸载还原、降级、任何写盘取舍）；④ 素材来源缺失或哈希对不上；⑤ 需要我确认版本相同是否仍要重刷。

**素材来源（最重要，别按上游的 full 档找）**

这个仓库是上游 `nolan2628/ZVE10-Plugin` v1.1.4 的三功能精简版 fork，**只发布一套产物**，资产名和体积都和上游不一样。**永远取 latest，不许写死版本号或哈希**：

1. 先读 `https://api.github.com/repos/qq9707856/ZVE10-Plugin-3F/releases/latest`，拿到 `tag_name`、`published_at`、`assets[]`，并向我复述「即将刷的版本 + 发布时刻」。
2. 在 `assets` 里**文件名字严格等于** `libzve10plugin-3f-zh.so` 的那一项取 `browser_download_url`。只认这一档：`full`、`lite`、`-en`、`-vi`、`.zip` 一律不用。找不到这个名字就**停下问我**，不得自行换成其他档位。
3. 同页下载 `SHA256SUMS.txt`（同一 release 内），从里面取出 `libzve10plugin-3f-zh.so` 那一行的哈希。
4. 下载完成后做四项校验，**全部通过才能推送**：
   - 文件字节数 == 该 asset 的 `size` 字段；
   - 本地算出的 SHA256 == `SHA256SUMS.txt` 里该行的哈希；
   - 文件大小量级正常（**三功能版约 1.24 MB / 1,236,568 字节**，这是 GitHub Actions 现行构建的尺寸；此前版本为 1,237,172 / 1,242,372 字节，再早的本地交叉编译版为 1,280,912 字节，两者功能等价、体积略有差异，**只要在同一量级（约 1.2–1.3 MB）都算正常**。若拿到 **~1.95 MB** 说明误取了上游 `full-zh`，若拿到 **~1.24 MB 且文件名为 `libzve10plugin-lite-zh.so`** 说明误取了上游 `lite-zh` —— 后者必须立刻停下报告，不许自行替换；**判据以文件名字段为准，不以体积为准**）；
   - 跑仓库自带 `tools/verify_elf_abi.py` 校验 ABI，必须通过。
5. 任一项不符：**停止，不推送**，报告是哪一项、期望值、实际值，然后等我决定。
6. 推送命令必须显式指路径：`probe_zve10_runtime.py --lang zh --so <本次下载并通过四项校验的文件> --stage-tmp`。不要 git clone 源码自己编译，不要装 git；只需要 Python + uv + Zadig。
7. 若 latest 的 `tag_name` 与机内 `--check` 读到的当前版本相同：先告诉我「已是最新，是否仍要重刷」，得到确认再继续；不同则直接按更新流程推进，不用额外问。

**版本闸门（新版本也不许盲刷）**

- 读 release 说明里是否声明了最低固件要求、新的运行环境限制或破坏性变更；若有且与本机固件（2.02 / 2.03）冲突，**停下报告**，不许硬上。
- 若 `--check` 的固件闸门不通过，或 `verify_elf_abi.py` 报 ABI 不匹配，说明这一版不适配我这台机器，**停止**，把错误原文给我。
- 若 `SHA256SUMS.txt` 缺失、或里面没有 `3f-zh` 行，说明作者改了分发方式，**停下问我**，不要猜。

**这一版的功能范围（刷完要知道少了什么）**

保留：LUT 色彩滤镜（V3 68 款 + V1Fuji 11 款内置包，左滑抽屉呼出，**Fn 键长按默认打开滤镜抽屉**）、屏幕校色工作台 + 监看还原、原厂菜单/Fn/回放全触控、中国区 5GHz Wi-Fi 解锁。

已裁剪：调色盘、构图遮罩、回放对焦框、4.9K 超采、安全快门、对焦/胶片/双重曝光、姿势引导、快门音、变焦拨杆与虚拟模式拨盘、录像元数据、滤镜记录、RAW 位深与白平衡优化补丁。

已彻底移除：`模式键跳过 S&Q` —— 机顶拍摄模式键保持**原厂三档** `拍照 → 录像 → S&Q` 循环。

因此刷完后插件菜单**只有「显示 / 操控 / 系统」三个页签，没有「影像」页和「工具」页** —— 这是裁剪的正常结果，不要当成故障来"修"。

**硬性红线**

1. USB 命令一次只跑一个（`cam.py` / `probe_zve10_runtime.py`），全程串行。
2. 推机只走 `--stage-tmp`；禁止 `cam.py put` 覆写 `/log/libzve10plugin.so`；**绝对禁止**写 `/etc/ld.so.preload`。
3. 任何改写 `/setting/kemco.txt` 的 `warm.mode`，以及任何卸载 / 还原动作，先问我并取得同意。**唯一例外有两条：① 按下面「Step 7」把被改成 `0` 的 `warm.mode` 改回 `2`；② 按下面「Step 8」把 `054C:0D95` 的驱动恢复原厂 `USBSTOR`。这两件事我预先授权，你直接做、做完报告即可，不必再问我。**
4. **任何情况下不得格式化 SD 卡**。卡上有 20 GB 以上素材，只能读不能清。
5. 固件升级器（`Update_ZVE10V20x.exe`）只许给文字 / 截图指引，不许代点。
6. UAC 确认框必须我自己点，你不得自动点击、发回车或绕过。
7. **Zadig 窗口你必须完全不碰**：不得代展开下拉、代选设备、代切 Target、代点 Replace Driver，也不得用键鼠模拟 / Win32 消息 / OCR 点按 / 自动化 GUI 工具去操作它或 UAC 弹窗。驱动是否装好，只能用 `DEVPKEY_Device_Service` 只读验证。

**Step 0：先做只读探测，汇总成一张表给我**

- 电脑：Windows 版本、`uv --version`、Python 是否可用
- 相机 USB：PowerShell 查 `VID_054C` 设备（含非在线节点），报 PID 与绑定驱动服务（`DEVPKEY_Device_Service`）
- PID 对照（照这个认，别自己猜）：
  - `054C:0D95` = 海量存储器（插件调试用，需要 libusbK）
  - `054C:0D94` = MTP/WPD（相机重启后常自动变成这个，插件连不上）
  - `054C:0336` = 服务模式（只在 cam.py 切入后短暂出现）
  - `054C:0994` = 电脑遥控（HID），保持系统驱动，**不要动**
- 驱动服务值：`USBSTOR` = 系统大容量存储驱动；`libusbK` = 已切到调试驱动；空 = 未绑定
- SD 卡文件系统：读引导扇区判。exFAT 看 offset 3 的 8 字节是否为 `EXFAT`；FAT32 看 offset 0x52（十进制 82）的 8 字节是否为 `FAT32`。没插卡就直说，不要用默认值替我判断
- 相机固件与前置：0D95 装好 libusbK 后跑 `probe_zve10_runtime.py --check`，读 `/version.txt` 和两个字节锚点（`libNetService.so@416440` 期望 `90 b5 95 b0`、`CautionConfig.so@14121188` 期望 `20`）。只有 2.02 / 2.03 可直接装；更老的构建（如 `30110_03.*`）必须先官方升级固件，禁止继续
- 同一次 `--check` 读出现状：`dmode` / `preload` / `LD_PRELOAD` / `kemco_warm` / `ssboot_state`。若发现已有插件或别的 mod，告诉我再决定
- 同时读机内当前插件大小与版本（`ls -la /log/libzve10plugin.so` 的字节数），和本次要刷的包大小对比，明确说清是「同版本重刷 / 升级 / 降级」。**降级要额外问我同意**，并提醒旧配置可能读不懂、滤镜选择与收藏会被重置

**驱动流程（顺序不能颠倒）**

1. 先只给 **0D95** 装 libusbK。Zadig 用 SKILL 给的官方链接下载（`zadig-2.9.exe`），**你负责下载并以管理员身份启动它**（UAC 我自己点「是」）。
2. **Zadig 里的所有界面操作由我自己完成，你一步都不许代做。** 你只需要用文字告诉我：① 先点 `Options → List All Devices`；② 下拉里认哪一行（必须同时满足 USB ID = `054C` 且 PID = `0D95`，**不是 0336** —— 两个显示名都叫「ZV-E10」）；③ Target 驱动框该切到哪个名字（`libusbK`）；④ 最后点哪个按钮（`Replace Driver`）。讲完就等我，不要替我点。
3. 我点完只会回你一句「点完了」。你收到后再用 PowerShell 只读读 `DEVPKEY_Device_Service`，把实际值报给我：是 `libusbK` 就继续下一步；是 `USBSTOR` / 空 / 别的值，就说明没装上，请告诉我可能的原因和正确的重试路径，我再来一次。
4. 验证不通过时不许改走自动安装、不许用消息模拟代替点击、不许换成脚本装驱动。宁可多来一轮，也不许你碰 Zadig 窗口。
5. **0336 不能提前装**：它只在 cam.py 切入服务模式后出现，存活约 60 秒，要在这个窗口内补装 libusbK（若 Windows 已按硬件 ID 绑过 libusbK 则直接用）。错过窗口就回相机菜单切回「海量存储器」重来。若 0336 需要手动装，同样按上面第 2 条的规矩：你只给指引，我自己点。

**刷入流程**

1. `--check` 全绿、四项校验全过之后，执行 `probe_zve10_runtime.py --lang zh --so <本次下载的 3f-zh 文件> --stage-tmp`
2. 传输完核对机内 `ls -la /log/libzve10plugin.so`，大小必须等于下载文件大小（不一致即失败，不许重启蒙混）
3. `probe_zve10_runtime.py --reboot`
4. 重启后若枚举到 `0D94`（MTP）且相机屏幕正常，让我到相机：设置 → USB → USB 连接 → 海量存储器，然后继续
5. 连上后拉 `/log/zve10plugin.log` 全量读回（机内没有 `head`/`grep`，用 `cat`）
6. 成功后把本次 `tag_name` / 字节数 / SHA256 / 刷入时间写进本地 `version_log`，下次可据此判断「是否已是最新」以及需要时回滚

**Step 7：刷入成功后复核 `warm.mode` 必须等于 `2`（必做，不许跳过）**

1. 重启完、六条判据核过之后，单独再读一次开机模式：跑 `probe_zve10_runtime.py --check`（必要时加 `--preload-status`），把这三处原始值同时贴给我：`/setting/kemco.txt` 的 `warm.mode`、`/proc/cmdline` 里的 `warm.mode=`、`ssboot_state`。
2. 判据：**`kemco.txt` 里的 `warm.mode` 必须是 `2`（出厂暖启动）**。
   - 本来就是 `2`：只报告一句「`warm.mode=2`，未做任何改动」，**不许执行任何写操作**。
   - 被改成了 `0`：说明这次安装动了我的暖启动，**必须改回 `2`**。只准用仓库自带的 `probe_zve10_runtime.py --restore-warmboot`（内置原厂 `backups/kemco/kemco.txt.orig` 备份 + 单字节锚点校对 + 写后 SHA-256 回读自动回滚）；**严禁手改 `/setting/kemco.txt`，严禁用 `echo`／`sed` 之类直接覆写**。改完再读一次确认等于 `2`，把改前值、改后值、写后回读结果一并贴给我。
3. 改回 `2` 之后要主动说明副作用并验证：暖启动会恢复 WBI 快照，可能出现 `ssboot_state=snapshot`、`LD_PRELOAD=NONE`、插件不再自启。此时**你不许再自己动 `warm.mode`**，先 `--reboot` 一次再看 `--preload-status`：
   - 插件仍在（`LD_PRELOAD=PRESENT` 且日志里出现新一轮判据）→ 报告「已恢复暖启动且插件正常」。
   - 插件掉了 → 停下来说清「暖启动下插件不自启」，由我决定后续：接受现状 / 用 `echo 1 > /sys/power/image_drop` 穿透一次冷启再观察 / 或再议 `--enable-coldboot`。**不许你擅自替我在 0 和 2 之间来回切换。**
4. 本步骤只允许改动 `warm.mode` 这一个字节，`/setting/kemco.txt` 的其余内容一个字符都不许碰；改完必须把脚本的写后回读值（或备份文件比对结果）贴给我作为凭证。
5. 若机内 `kemco.txt` 读不到、或 `--restore-warmboot` 报错，**停止并报告原文**，不要绕过脚本自己去写文件。

**Step 8：刷入成功后把 `054C:0D95` 的驱动恢复原厂 `USBSTOR`（命令行方式，必做）**

前置条件（顺序不能颠倒）：**必须等 Step 7 全部完成、`/log/zve10plugin.log` 已全量读回、`version_log` 已写入之后才做这一步。** 因为恢复成 `USBSTOR` 之后 `cam.py` 就再也连不上相机，所有需要 USB 命令的收尾都必须先做完。

0. 先判断要不要做：读 `DEVPKEY_Device_Service`。当前是 `libusbK` → 必须恢复；已经是 `USBSTOR` → 只报告「无需恢复」并停下，**不许动任何驱动**。
1. 先关掉停留在相机上的资源管理器窗口（避免移除设备后弹「位置不可用」错误框）：用 `Shell.Application.Windows()` 找出 `LocationName = 'ZV-E10'` 的窗口并 `.Quit()`。
2. 记录改前状态并贴给我：`pnputil /enum-devices /connected` 里 `VID_054C` 的设备实例 ID，以及该节点的 `DEVPKEY_Device_Service` 当前值。
3. 找出 `0D95` 的 libusbK 驱动包：`pnputil /enum-drivers`，筛出 Hardware ID 含 `VID_054C&PID_0D95` 且 Provider 为 libusbK 的那一项，记下 `Published Name`（形如 `oemNN.inf`）。**只能删这一个**：`0336` 对应的 libusbK 包（形如 `oem81.inf`）、`0D94`（`WUDFWpdMtp` / `wpdmtp.inf`）、`0994`（`HidUsb`）一个都不许碰。
4. 删除该驱动包：`pnputil /delete-driver oemNN.inf /uninstall /force`，必须回读到 `Driver package uninstalled.` 和 `Driver package deleted successfully.` 两句。
5. 移除当前绑着 libusbK 的设备节点：`pnputil /remove-device "USB\VID_054C&PID_0D95\<序列号>"`（实例 ID 用第 2 步读到的原文，不许自己拼），回读 `Device removed successfully.`
6. 触发重新枚举：`pnputil /scan-devices`。若设备没回来，让我**拔插一次 USB 线**（相机保持开机、保持「海量存储器」模式），再复查。
7. 验证恢复结果，四项全部贴给我：
   - `pnputil /enum-devices /connected` 里重新出现 `VID_054C&PID_0D95`；
   - 该节点 `DEVPKEY_Device_Service` == **`USBSTOR`**；
   - `pnputil /enum-drivers` 里已不存在 `VID_054C&PID_0D95` 的 libusbK 包；
   - 资源管理器出现相机盘符（`Get-Volume` 能看到该卷）。
8. 若 `DEVPKEY_Device_Service` 仍是 `libusbK` 或为空：**停下报告**，不许反复删装、不许改用设备管理器 GUI 代点、不许装第三方驱动工具。把 `pnputil /enum-devices /connected` 和 `pnputil /enum-drivers` 的相关段落原文给我。
9. 收尾时必须告诉我两件事：① 以后再用插件相关 USB 命令（`--check` / `--logs` / 重刷），需要先用 Zadig 给 `0D95` 重新装回 libusbK（仍由我自己点）；② 相机现在按原厂方式挂盘，拔线前先「安全弹出」。

**成功判据（缺一条就说明问题，不要含糊过去）**

- `卡控门禁放行: ALLOW drives=0x3`
- `[lut] boot activate rc=0`
- `GEN_CacheInsImg 640x480 RGBA4444 画布初始化完成`
- `zve10plugin UI主线程激活成功: tid=... c1_key=0x150102a0`
- `开机看门狗已解除: 插件已稳定运行 xxxx ms`
- `boot_guard` 的 `fail_count=0`、`trip_count=0`
- `/setting/kemco.txt` 的 `warm.mode=2`（装完不得停留在 `0`，见 Step 7）
- `054C:0D95` 的驱动已回到原厂 `USBSTOR`，且 libusbK 驱动包里再无该硬件 ID（见 Step 8）

**已知坑（照这个认）**

- 装完驱动后 `--check` 若报「能枚举但不回控制传输」，让我拔插一次 USB 线再跑；仍不行就关开相机电源（不是只拔线）
- `--reboot` 是软重启，2.03 上可能吃回 WBI 快照：表现为 `IM_PID` 没变、`cmdline` 里还是 `warm.mode=2`。此时先 `echo 1 > /sys/power/image_drop` 再 `--reboot`
- 相机必须插卡开机，否则门禁 `DISABLED_NO_CARD` 直接不启动；SD 卡根目录若有 `ZVP_OFF` 也会拦
- 开机慢十几秒多半是 `warm.mode=0` 冷启动 + 门禁等卡枚举（日志里 `卡控门禁放行 elapsed≈8000ms`），属正常，不要当故障
- 恢复 `USBSTOR` 之后相机不再回 `0D95` 调试通道：任何 `--check` / `--logs` 都会失败，这是预期的，不是故障；要用插件功能必须先重装 libusbK。
- 新版本可能改动配置格式（例如滤镜配置、姿势目录），更新后若发现滤镜选择被重置或功能异常，先看日志再动配置，不要直接删文件重来
- **这一版菜单里找不到「影像」页和「工具」页是正常的**（RAW 位深与白平衡补丁已关闭）；「操控」页里也**没有「模式键跳过 S&Q」开关**（该功能已彻底移除）。不要当成安装失败

**现在开始**：读文档 → 复述要点 → 执行 Step 0 探测给我汇总表和你的判断分支 → 然后直接按分支往下推进，到必须我点或需要同意的地方停下。
