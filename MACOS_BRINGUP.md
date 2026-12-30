# 小米 13 (`fuxi`, 12+512 GB) macOS 27.3 (`26C5035r`) 实验性适配说明

本目录基于 [UniXNU/UniXNU-fuxi](https://github.com/UniXNU/UniXNU-fuxi) 并移植了 [UniXNU/UniXNU-sheng](https://github.com/UniXNU/UniXNU-sheng) 的 `macos-27.3-26C5035r` 构建配置与 ABI 夹具，用于在 Xiaomi 13（SM8550, **12+512 GB**）上尝试引导 **macOS 27.3 (`26C5035r`, `K114cAP`)**。

> **风险提示**：这是高度实验性的首次适配（尚未经过 `macos-26` CI 完整编译与 `fuxi` 真机上机验证）。`fastboot flash userdata` 会**彻底覆盖现有 Android `userdata` 分区**。

## 已适配的内容
- **`board.toml`**
  - `[userdata]` 已按本机 `sda` GPT 改为 **12+512 GB**：`first_lba = 3110976`、`last_lba = 124331002`、`lba_bytes = 4096`（462.4 GiB）。
  - 新增 `[package.defconfig] "macos-27.3-26C5035r" = "fuxi_macos_defconfig"` 与 `[os_overrides."macos-27.3-26C5035r"]`（默认 `data_gib = 420`、`size_mib = 256`、`chip_id = "6050"`）。
  - 复用上游 `UniXNU/UniXNU` 的 `macos-27.3-26C5035r` profile、`build-adreno740-accelerator.py`（`IOAccelerator` 272 槽）和 `build-boot-runtime.py`（`target = "macos27"`、`make-macos-data-seed.py`、`boot_shims = true`）。
- **`configs/fuxi_macos_defconfig`**：基于 `UniXNU-sheng/configs/sheng_macos_defconfig` 与 `fuxi_defconfig` 合并（16K CPU / 4K GPU 混合页表，链接 `libShengSourceStorage.a`、`libFuxiTouchHid.a`、`libFuxiUsb.a`）。
- **`scripts/*-26C5035r.json` & `scripts/data/ioaccelerator-base-abi-26C5035r.json`**：从 `UniXNU-sheng` 与 `UniXNU` 同步的 macOS 27.3 ABI 夹具。
- **`scripts/build-fuxi-legacy-display-27.py`、`build-fuxi-touch-hid-27.py`、`build-fuxi-usb-27.py`**：支持 `UNIXNU_XNU_TARGET=macosx` / `UNIXNU_IPSW_BUILD=26C5035r` 双模式。
- **`package/BootWatchdogPolicy.c`、`package/HidInputProbe.cpp`**：在 `XNU_TARGET_OS_OSX` 下保留 `fskitd`，切换为 macOS 内建 boot-args，并屏蔽尚未移植的 iOS-only 模块调用。
- **`.github/workflows/package.yml`**：新增 `os_profile` 选择（默认 `macos-27.3-26C5035r`），`use_github_hosted` 默认改为 `true`。

## 首次启动策略（启用 vs 刻意关闭）
- **启用**：8 核 CPU + DVFS、12 GB 内存、UFS/APFS 根分区与 420 GiB 持久化 Data、三星 E6 120 Hz 显示、FTM5 触控、实体键、Adreno 740 (`NativeMetal`)、WCN7850 Wi-Fi/BT/AWDL、USB 2.0 Device 模式、`QcomIris` 视频硬解。
- **关闭（避免因硬件差异或未移植 HAL 卡死）**：
  - `dp=0`：小米 13 为 USB 2.0 Type-C，**无有线 DP 视频输出**。
  - `fingerprint=0`：`sheng` 为侧边 FPC1020，小米 13 为屏下光学指纹。
  - `adsp=0` / `audio=0`：小米 13 是双 CS35L41，尚无 macOS Audio HAL（`sheng` 为 8 扬声器 CS35L43）。
  - `cam=0` / `modem=0` / 传感器 / 闪光灯 / 线性马达：首版桌面验证后再逐项打开移植。

## 如何构建（需在 GitHub Actions 上执行）
本机未安装完整 Xcode 且剩余磁盘空间有限，请在 GitHub 上新建你自己的仓库并推送本目录后，进入 **Actions → package → Run workflow**：
- `os_profile`: `macos-27.3-26C5035r`
- `use_github_hosted`: `true`
- `ram`: `12gb`
- `init_data`: `true`
- `root_image`: `true`（首次安装必须生成 `userdata-root-sparse.img`）
- `data_size_gib`: 留空（默认 `420` GiB）

> 注意：如果首次 CI 在 `build-fuxi-touch-hid-27.py` / `build-fuxi-legacy-display-27.py` / `build-fuxi-usb-27.py` 或 `prelink` 阶段报错，把 **failure-logs** 发给我，我们可以按报错快速迭代修复（这也是社区适配 SM8550 macOS 的标准流程）。

## 刷入与回退
1. 下载构建产物 `userdata-root-sparse.img` 与 `boot-12gb.img`。
2. 手机进 Fastboot：
   ```sh
   fastboot flash userdata userdata-root-sparse.img
   fastboot reboot bootloader
   fastboot boot boot-12gb.img
   ```
3. **回退原 Android 系统**：使用小米官方 Fastboot 线刷包（`flash_all`，**不要选 `flash_all_lock`**）；关键底层分区与 GPT 已另行备份于上级目录 `partitions_backup_20261231_020202/`。
