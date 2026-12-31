<p align="center">
  <img src="assets/logo.png" width="128" alt="AllPlay 图标">
</p>

<h1 align="center">allplay-tesla</h1>

<p align="center">在特斯拉中控屏上使用无线 CarPlay · 自定义增强版</p>

<p align="center">
  <a href="#相较原版的改动">改动</a> ·
  <a href="#功能">功能</a> ·
  <a href="#安装">安装</a> ·
  <a href="#文档导航">文档</a> ·
  <a href="https://github.com/XiaoMiku01/allplay-tesla">原版仓库</a> ·
  <a href="RELEASE_NOTES.md">更新日志</a>
</p>

---

> [!NOTE]
> 本仓库是 [XiaoMiku01/allplay-tesla](https://github.com/XiaoMiku01/allplay-tesla) 的个人修改版，在原版基础上增加了 **实时车速显示**、**Tesla OEM 图标**，并重构了 **AllPlay 设置界面**。
> 原版的完整使用说明、首次配对、固件适配、常见问题等内容请查看 [原版 README](https://github.com/XiaoMiku01/allplay-tesla#readme)。

<p align="center">
  <img src="assets/demo.gif" width="800" alt="AllPlay 实车演示：分屏切换到全屏导航、切歌、显示转向影像，倒车结束后恢复分屏">
</p>

> [!IMPORTANT]
>
> - **车型适配**：AMD 车型，**ATOM 车型暂未适配**。
> - **适用固件**：默认配置适用于 **CN 版 2026.26.200.11**；CN 版 2026.26.300.12 需用 `-DALLPLAY_QTCAR_PROFILE=2026.26.300.12` 编译，详见[原版 README 的安装说明](https://github.com/XiaoMiku01/allplay-tesla#安装)。
> - **root 权限**：运行本项目需要车机 root 权限，**本项目不提供任何获取 root 的方法**。

## 相较原版的改动

### 1. CarPlay 实时车速显示

- 读取车机 `VAPI_vehicleSpeed`（mph），换算为 km/h 后在 CarPlay 画面左侧绘制 `0 km/h` 速度徽标。
- 文字颜色随画面明暗自动切换：深色背景白字、浅色背景深色字；主题检测采样实际合成帧像素，修复了浅色模式下白字看不清的问题。
- 新增开关：**AllPlay 设置 → 车机设置 → 功能开关 → 车速显示**（默认开启）。

### 2. Tesla OEM 主屏幕图标

- CarPlay 主屏幕显示 Tesla OEM 图标（180×180 PNG 内嵌字体数据），图标名称为「Tesla」。
- 点击图标直接在车机上打开「AllPlay 设置」面板。

### 3. 设置界面重构

| 分页 | 内容 |
| ---- | ---- |
| **CarPlay 设置** | 原有无线连接、已配对设备、配对/忘记逻辑，首次配对页保持原样 |
| **窗口布局** | 新增「CarPlay 状态栏设置入口」「设置及全屏文本」开关；固定窗口大小、自动缩放恢复及恢复时间调节并入此页 |
| **车机设置** | 功能开关统一归并（车速显示、屏蔽 OTA、热点共享 SIM 流量、解除服务模式地理围栏），调试信息移至最下方 |

- 关闭「CarPlay 状态栏设置入口」后，剩余的全屏控制按钮自动居中到两个图标中间。
- 关闭「设置及全屏文本」后，全屏控制下移并隐藏「设置 / 全屏」文字。
- 主标题保持「AllPlay 设置」不变。

### 4. 其他

- 仅对主题采样、布局等做了必要的底层适配，未改动既有 CarPlay / 音频 / 触摸 / 配对协议。
- OEM 图标选择器、音乐封面方案、歌词显示等实验功能**未包含**在本版本中。

## 功能

**原版功能**（详见[原版 README](https://github.com/XiaoMiku01/allplay-tesla#功能)）：

- **无线连接**：配对一次后，iPhone 靠近车辆时自动重连。
- **全屏或分屏**：占满中控屏或收窄到右侧，与原车画面并排显示，支持双指手势。
- **自动让出画面**：倒车、泊车辅助、驾驶员警示时自动让出/收窄，结束后恢复。
- **方向盘按键**：切歌、播放暂停、接听挂断，长按语音键唤起 Siri。
- **车内麦克风**：用于 Siri 和通话。
- **车辆信息**：向 iPhone 提供定位、车速、电量和昼夜模式。
- **驻车视频**：支持 AirPlay 和 DLNA（P 挡静止时使用 TV 投屏）。
- **屏蔽 OTA 更新**、**解除服务模式地理围栏**等高级功能。

**本版新增**：

- **实时车速 HUD**（km/h，深浅色自适应）
- **Tesla OEM 图标**（点击打开设置）
- **三页 Tab 设置界面**与状态栏/全屏文本控制

## 安装

1. 从 [Releases](https://github.com/Lengran1992/allplay-tesla/releases) 下载 `allplay-tesla-deploy.tar.gz` 与 `allplay-tesla-deploy.tar.gz.sha256`。
2. 校验（可选）：

   ```bash
   shasum -a 256 -c allplay-tesla-deploy.tar.gz.sha256
   ```

3. 将压缩包解压到车机 `/tmp`，得到 `/tmp/allplay-tesla`（路径不能修改）。
4. 在车机 root shell 执行：

   ```sh
   /tmp/allplay-tesla/restart_media.sh
   ```

看到以 `AllPlay service=allplay` 开头的一行即启动成功，应用栏会出现 AllPlay 图标。

> [!WARNING]
> - 发布包不包含 MFi 身份文件（`identity/`），可安全公开。
> - 车机重启后 `/tmp/allplay-tesla` 会清空（配对状态也在其中），需要重新部署。
> - 请勿分享包含 MFi 私钥的发布包。

自行编译、打包、部署与固件适配的完整步骤，见[原版 README](https://github.com/XiaoMiku01/allplay-tesla#安装)及 [DEVELOPMENT.md](DEVELOPMENT.md)。

## 文档导航

| 内容 | 位置 |
| ---- | ---- |
| 原版完整说明（功能、首次配对、使用、常见问题、隐私、免责、致谢） | [XiaoMiku01/allplay-tesla](https://github.com/XiaoMiku01/allplay-tesla#readme) |
| 原版适配其他固件说明 | [适配其他固件](https://github.com/XiaoMiku01/allplay-tesla#适配其他固件) · [Issue #1](https://github.com/XiaoMiku01/allplay-tesla/issues/1) |
| 本版更新日志与校验值 | [RELEASE_NOTES.md](RELEASE_NOTES.md) |
| 偏移量与指纹文件说明 | [OFFSETS.md](OFFSETS.md) |
| AI 辅助适配指南 | [AI_AGENT_GUIDE.md](AI_AGENT_GUIDE.md) |
| 开发文档 | [DEVELOPMENT.md](DEVELOPMENT.md) |

## 隐私与声明

- 本项目没有云端中转服务；配对状态与日志保存在车机 `/tmp/allplay-tesla` 下，分享日志前请先检查内容。完整说明见[原版隐私章节](https://github.com/XiaoMiku01/allplay-tesla#隐私)。
- 本项目是个人研究项目，与 Tesla、Apple 没有任何关联，也未获得其认可；Tesla、CarPlay、iPhone 等名称和标志归各自所有者所有。
- 修改车机软件可能影响车辆功能和保修，风险由使用者自行承担；请在停车时完成安装和设置，驾驶时专心开车。
- 原创代码采用 [MIT 协议](LICENSE)；包含上游 [AllPlay](https://github.com/UnmetDecade/AllPlay) 的完整程序分发时须遵守 [GPL-3.0](third_party/AllPlay/LICENSE)。详见[原版致谢与许可](https://github.com/XiaoMiku01/allplay-tesla#致谢与许可)。
