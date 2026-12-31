# allplay-tesla 0.1.0（自定义版）

基于上游 [XiaoMiku01/allplay-tesla](https://github.com/XiaoMiku01/allplay-tesla) `main` 分支制作，适用于 CN 版固件 **2026.26.200.11**（AMD 车型）。应用版本号与上游保持一致，仍为 `0.1.0`。

## 相较于原版的修改

### 1. CarPlay 实时车速显示
- 新增车速 HUD：读取车机 `VAPI_vehicleSpeed`（单位 mph），换算为 km/h 后通过 X11 属性发布，并在 CarPlay 画面左侧绘制 `0 km/h` 速度徽标。
- 车速文字颜色随 CarPlay 画面背景自动切换：深色背景白字、浅色背景深色字。已修复浅色模式下白字看不清的问题——主题检测改为采样实际合成帧像素，而非被 QtCar 重定向的窗口像素。
- 新增「车速显示」开关（车机设置 → 功能开关），默认开启。

### 2. Tesla OEM 主屏幕图标
- CarPlay 主屏幕显示 Tesla OEM 图标（180×180 PNG 内嵌字体数据），图标名称显示为「Tesla」。
- 点击该图标会在车机上直接打开「AllPlay 设置」面板（处理 iPhone 发来的 `requestUI` 命令，经 X11 请求事件通知 Viewer）。

### 3. 设置界面重构
- 主标题保持「AllPlay 设置」，新增三个分页 Tab：**CarPlay 设置**、**窗口布局**、**车机设置**。
- **CarPlay 设置**：保留原有无线连接、已配对设备、配对/忘记等配对逻辑；首次配对页保持原样不变。
- **窗口布局**：新增「CarPlay 状态栏设置入口」开关、「设置及全屏文本」开关；原固定窗口大小、自动缩放恢复及恢复时间调节并入此页。
- **车机设置**：功能开关统一归并——车速显示、屏蔽 OTA、热点共享 SIM 流量、解除服务模式地理围栏；调试信息开关移至最下方。
- 状态栏设置入口关闭后，剩余的全屏控制按钮自动居中到两个图标中间位置；关闭「设置及全屏文本」后，全屏控制下移并隐藏「设置 / 全屏」文字。

### 4. 其他说明
- 仅对主题采样、布局等做了必要的底层适配，未改动既有 CarPlay / 音频 / 触摸 / 配对协议。
- OEM 图标选择器、音乐封面方案、歌词显示等实验性功能未包含在本版本中。

## 安装说明

1. 将 `allplay-tesla-deploy.tar.gz` 解压到车机 `/tmp`，得到 `/tmp/allplay-tesla`（路径不可修改）。
2. 在车机 root shell 执行 `/tmp/allplay-tesla/restart_media.sh`。
3. 看到 `AllPlay service=allplay ...` 即启动成功；首次使用需在设置页开启 CarPlay 蓝牙与 Wi-Fi 热点并配对。

> 发布包不包含 MFi 身份文件（`identity/`）；如需使用车机 MFi 芯片之外的软件身份，请自行放入合法授权的 `identity.pk8` 与 `certificate.p7b` 后重新打包。车机重启后 `/tmp/allplay-tesla` 会清空，需要重新部署。

## 资源校验

| 文件 | 大小 | SHA-256 |
|---|---|---|
| `allplay-tesla-deploy.tar.gz` | 1,978,581 B | `63e17ebd28d337db7a5576fd7bf7b10222c7dff02ae8659b700d8ca4c11974dc` |
| `allplay-tesla-deploy.tar.gz.sha256` | 94 B | 校验文件（内容同上哈希） |

**MD5**

| 文件 | MD5 |
|---|---|
| `allplay-tesla-deploy.tar.gz` | `395b922b5f3946689acdd2543914324d` |
| `carplay-view` | `60d8988a9c16d00870104ffc3640e048` |
| `carplay-allplay` | `6da5fc8742a92a8725c82efff501208e` |
| `allplay-rootd` | `fcc17102b292afbd187eeed89e13b493` |
| `allplay-usb` | `3bb12308969dec5b2210f8aa0915f44e` |
| `libAllPlayView.so` | `9ac346d9bbf1931286542def1620cdcc` |

下载后校验：

```bash
shasum -a 256 -c allplay-tesla-deploy.tar.gz.sha256
```
