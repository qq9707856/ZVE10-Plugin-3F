<div align="center">

# ZVE10-Plugin

**让第一代 Sony ZV-E10（`ILCE-ZV-E10`）解锁更多实用功能的轻量化相机插件**

无需破坏原厂系统 · 极简半透明悬浮菜单 · 随时一键还原

<p>
  <img src="https://img.shields.io/badge/适用机型-Sony%20ZV--E10%20(一代)-black?style=flat-square" height="20" alt="适用机型">
  <a href="LICENSE"><img src="https://img.shields.io/badge/开源协议-GPLv3-blue?style=flat-square" height="20" alt="GPL-3.0 License"></a>
  <a href="https://nolan2628.github.io/ZVP-Share/"><img src="https://img.shields.io/badge/ZVP--Share-滤镜与姿势市场-2563eb?style=flat-square" height="20" alt="ZVP-Share 滤镜与姿势市场"></a>
  <a href="https://github.com/qq9707856/ZVE10-Plugin-3F/stargazers"><img src="https://img.shields.io/github/stars/qq9707856/ZVE10-Plugin-3F?style=flat-square" height="20" alt="GitHub Stars"></a>
  <a href="https://github.com/qq9707856/ZVE10-Plugin-3F/issues"><img src="https://img.shields.io/github/issues/qq9707856/ZVE10-Plugin-3F?style=flat-square" height="20" alt="GitHub Issues"></a>
  <a href="https://discord.gg/wdF3y3xCYR"><img src="https://img.shields.io/badge/Discord-交流群-5865F2?style=flat-square&logo=discord&logoColor=white" height="20" alt="Discord"></a>
  <a href="#赞助支持"><img src="https://img.shields.io/badge/赞助-Token%20支持-ff69b4?style=flat-square&logo=githubsponsors&logoColor=white" height="20" alt="赞助支持"></a>
</p>

[English](README.en.md) · **简体中文** · [繁體中文](README.zh-TW.md) · [Tiếng Việt](README.vi.md) · [日本語](README.ja.md) · [ภาษาไทย](README.th.md) · [Bahasa Indonesia](README.id.md)

[功能一览](#-功能一览) · [快速开始](#-快速开始) · [常用快捷操作](#-常用快捷操作) · [文档与创作指南](#-文档与创作指南) · [ZVP-Share 滤镜与姿势市场](https://nolan2628.github.io/ZVP-Share/) · [社区交流](#-社区交流) · [赞助支持](#赞助支持)

</div>

---

## ✨ 功能一览

> [!NOTE]
> 仅适用于第一代 **Sony ZV-E10（`ILCE-ZV-E10`）**（固件 `2.02 / 2.03` 已验证，不支持 ZV-E10 II）。以下标 ✅ 功能均已在真机实测稳定。

| 分类 | 核心功能 | 状态 | 一句话说明 |
| :---: | :--- | :---: | :--- |
| **浮层** | **左滑滤镜抽屉** | ✅ | 免卡内置 V3（68 款）+ V1Fuji（11 款富士）两套滤镜包、9 项实时微调与 SD 卡 `.zplook` 热导入；**`Fn` 键长按默认直接打开滤镜抽屉** |
| **显示** | **屏幕校色工作台** | ✅ | 仅改善机背 LCD 观感（不影响原片）的透明实时校色工作台，12 档预设 + 8 项参数微调 + 按住对比原色 |
| **显示** | **监看还原** | ✅ | Log/HLG 监看还原与仅监看伪色曝光辅助（阈值支持 SD 卡 `FALSECOLOR.TXT`） |
| **操控** | **原厂菜单 / Fn / 回放全触控** | ✅ | 插件菜单关闭时可直接触摸操作原生 MENU（标签、翻页、二级弹窗）与 Fn 网格，可随时在 `操控` 页关闭 |
| **操控** | **C1 按键唤醒 / Fn 键长按** | ✅ | C1 唤醒方式可选「长按 1s 呼出」或「短按独占开关」；Fn 长按可切换「打开滤镜 / 关闭透传原厂」 |
| **系统** | **5GHz Wi-Fi（中国区）** | ✅ | 中国区 5GHz 频段解锁，按需激活（开启仅待命零写 NVRAM，启用 Wi-Fi 时自动启动） |
| **系统** | **翻转自适应 / 温度浮窗 / 复位** | ✅ | 180° 自拍屏自动转向、通栏温度浮窗、双击一键安全复位 |

<details>
<summary><b>本三功能版已裁剪的功能（点击展开）</b></summary>

| 类别 | 已裁剪项 |
|---|---|
| 编译期关闭 | 调色盘浮窗、纵横比构图遮罩、回放对焦框、视频采样与码率增强（4.9K 超采 / OpenGate）、自定义安全快门、录像自动锁定、对焦包围、胶片模拟包围、双重曝光、人像姿势线稿引导、自定义快门音与迷你浮窗、变焦拨杆重映射与虚拟模式拨盘、录像元数据 Sidecar、拍照滤镜记录、无线路由文件共享 |
| 独立补丁关闭 | RAW 位深优化（14bit）、白平衡优化 |
| 彻底摘除 | `模式键跳过 S&Q` —— 机顶拍摄模式键保持**原厂三档** `拍照 → 录像 → S&Q` 循环，插件不再劫持拍摄模式切换 |

> 因此本版插件菜单只有 **`显示 / 操控 / 系统`** 三个页签，**没有「影像」页和「工具」页**。这是裁剪的正常结果，不是故障。

</details>
| — | **超级连拍** | 🚧 | 路线图规划开发中 |
| — | **[新UI](https://github.com/nolan2628/ZVE10-Astra-Public)** | 🚧 | 正在开发，支持 Creator App |

---

## 🚀 快速开始

### 方式一：AI Agent 引导安装（推荐）
不会命令行也没关系——接好相机 USB（设为 **大容量存储**），让你的 AI 编程助手（Antigravity / Claude Code / Cursor 等）阅读本仓库的：
- **全局守则与路由**：[`AGENTS.md`](AGENTS.md)
- **安装与排错 Skill**：[`.agents/skills/zve10-plugin-install/SKILL.md`](.agents/skills/zve10-plugin-install/SKILL.md)

Agent 会从本仓库的 **[GitHub Releases](https://github.com/qq9707856/ZVE10-Plugin-3F/releases)** 获取唯一一套预编译产物 **`libzve10plugin-3f-zh.so`**（约 1.28 MB，简体中文界面），逐项核对字节数、SHA256、体积量级与 ELF/ABI 校验后，严格串行完成体检、推机、启用与日志验收。如需**其它功能组合**，请先 **Fork 本仓库**，在自己仓库的 **Actions -> Custom Plugin Build** 云端勾选构建，**强制约束禁止普通用户本地编译，本地编译仅限开发者**。

### 方式二：手动 USB 安装与自行编译
- **Windows 首次连机须知**：下载 [`zadig-2.9.exe`](https://github.com/pbatard/libwdi/releases/download/v1.5.1/zadig-2.9.exe) 为大容量存储（`054C:0D95`）与服务模式（`054C:0336`）安装 **`libusbK`** 驱动；通信时相机弹出 **「请检查所连接的设备」** 属正常现象，**切勿拔线**。
- 完整安装命令、卸载步骤、主机单测与多语言交叉编译请见 **[安装与开发者说明](docs/developer-guide.md)**。

### 方式三：Android 端安装（实验性）
- 需 **Shizuku** 或 **Root** 权限。
- 该方式为实验性方案，具体步骤与注意事项请参考项目：**[xiguadoudou/ZV-E10-Installer](https://github.com/xiguadoudou/ZV-E10-Installer)**。

### 安全与回退保障
1. **拔卡即停**：未插 SD 卡开机时插件保持休眠，100% 原厂启动。
2. **SD 卡开关（`ZVP_OFF` / `ZVP_UNINSTALL`）**：根目录建空文件 `ZVP_OFF` 临时停用；建 `ZVP_UNINSTALL` 开机一次即可无电脑彻底卸载并还原原厂键值。
3. **机内安全复位**：在 **「系统 -> 安全复位」** 3 秒内连点两次，全部设置一键回滚原厂默认。

> [!CAUTION]
> **免责声明**：本插件为非官方实验项目，仅支持第一代 Sony ZV-E10（`ILCE-ZV-E10`）。使用前请妥善备份设置，使用风险由使用者自行承担。

---

## 🎮 常用快捷操作

| 操作方式 | 对应功能 | 备注 |
| :--- | :--- | :--- |
| **按 `C1` 键** | 打开 / 关闭插件主菜单 | 可在「操控」改为长按 ≥500ms 防误触 |
| **左边缘向右滑** | 呼出 **滤镜抽屉** | 不中断快门；「操控」页可独立开关 |
| **右边缘向左滑** | 开启 / 关闭 **姿势线稿** | 零浮窗纯净取景，16:9 居中避让底栏；启用态 W/T 拨杆临时切姿；「操控」页可独立开关 |
| **长按 `Fn` 键** | 呼出 **二维调色盘 / WB 偏移** | 实时直出成片；「操控」页可关闭 |
| **变焦拨杆 / 长按中央键** | 呼出 **虚拟模式拨盘** 等 25 项功能 | 在「操控」页自由配置 W / T 两端（含手动 AWB 锁定） |

---

## 📚 文档与创作指南

| 你想做什么 | 对应文档 / Agent Skill |
| :--- | :--- |
| 查看各项功能的完整玩法、SD 卡目录与参数说明 | **[使用指南（中文）](docs/user-guide.md)** · [English](docs/user-guide.en.md) |
| 手动命令行推机、卸载、从源码交叉编译与目录结构 | **[安装与开发者说明（中文）](docs/developer-guide.md)** · [English](docs/developer-guide.en.md) |
| 用 `.cube` / `.xmp` / `.dcp` 或参考图训练自定义滤镜并打 `.zplook` 包 | **[滤镜训练 Skill](.agents/skills/zve10-look-train/SKILL.md)** · [ZVP-Share 滤镜市场](https://nolan2628.github.io/ZVP-Share/) |
| 用 AI 生图、真实照片重绘或本地抽线制作 5 视角 `.zppose` 姿势包 | **[姿势制作与打包 Skill](.agents/skills/zve10-pose-pack/SKILL.md)** · [ZVP-Share 姿势市场](https://nolan2628.github.io/ZVP-Share/) |
| 了解虚拟模式拨盘、色彩管线逆向、USB RAW 外录架构或 640×480 UI 规范 | [虚拟模式拨盘](docs/virtual-mode-dial.md) · [色彩管道映射](docs/zve10_color_pipeline_map.md) · [USB 外录架构](docs/zve10_usb_rec_architecture.md) · [DESIGN.md](DESIGN.md) |

---

## 🤝 社区交流

欢迎加入 Discord 社区交流使用体验、反馈问题或讨论新功能想法：

<p>
  <a href="https://discord.gg/wdF3y3xCYR"><img src="https://img.shields.io/badge/Discord-加入交流群-5865F2?style=for-the-badge&logo=discord&logoColor=white" height="28" alt="Discord"></a>
</p>

---

## 赞助支持

如果本项目对你开展索尼相机固件逆向或插件开发研究有所帮助，欢迎通过微信或支付宝扫码赞助支持——**希望多多赞助 token 费用**，用于持续推进 AI 辅助逆向分析、工程开发与设备测试开销：

| 微信支付 (WeChat Pay) | 支付宝 (Alipay) |
| :---: | :---: |
| <img src="docs/assets/sponsor-wechat.jpg" width="220" alt="微信赞助"> | <img src="docs/assets/sponsor-alipay.jpg" width="220" alt="支付宝赞助"> |

---

## 🙏 致谢开源项目

本项目的实现离不开以下优秀开源项目的技术启发与参考：

| 项目 | 开源协议 | 贡献与参考内容 |
| :--- | :---: | :--- |
| [Erlla/sony-a7m4-custom-firmware](https://github.com/erlla/sony-a7m4-custom-firmware) | `GPL-3.0` | 索尼快门音频编码、示例 WAV 音效、白平衡优化（AWB 优先级）及电影色彩管线与滤镜实现研究参考 |
| [nolan2628/ZVE10-Astra-Public](https://github.com/nolan2628/ZVE10-Astra-Public) | `MIT` | ZV-E10 屏幕叠加层绘制与按键触控框架基础 |
| [dino2048/ZV-E10-5GHz-WiFi-Unlock](https://github.com/dino2048/ZV-E10-5GHz-WiFi-Unlock) | `MIT` | 一代 ZV-E10 原生 5GHz Wi-Fi 频段与信道解锁参考 |
| [ivica00/bionz-x-research](https://github.com/ivica00/bionz-x-research) | `MIT` | ZV-E10 原厂主菜单与 Fn 菜单全界面触控 (`MTF2`)、超采 / 10-bit 4:2:2 与高码率 (`HdComp0` / `Cine422` / `BitrateBoost` → `zvp_hires.h/.c`) 及 Mode 10 全幅合并采样 (`OpenGate32` → `zvp_opengate.h/.c`) 逆向研究与补丁参考 |
| [nolan2628/Sony-ZVE-10-Camtool](https://github.com/nolan2628/Sony-ZVE-10-Camtool) | `See repo` | ZV-E10 USB 调试、文件推送与重启通道（内置为 `third_party/camtool` 子模块） |
| [ma1co/Sony-PMCA-RE](https://github.com/ma1co/Sony-PMCA-RE) | `MIT` | Sony USB MSC/Senser 握手与服务认证底层库（内置为 `third_party/pmca` 子模块） |
| [lvgl/lvgl](https://github.com/lvgl/lvgl) | `MIT` | 驱动相机屏幕悬浮菜单的轻量级图形界面库 |

---

<div align="center">
本项目原创代码与文档基于 <a href="LICENSE">GNU GPLv3</a> 开源 · 引用的第三方组件遵循 <a href="THIRD_PARTY_LICENSES.md">THIRD_PARTY_LICENSES.md</a> 与各自开源协议
</div>
