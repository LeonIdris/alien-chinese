# ALIEN 人工生命模拟器 · 简体中文版

这是开源人工生命模拟器 **[ALIEN](https://github.com/chrxh/alien)**（Artificial Life Environment）的简体中文汉化版。

ALIEN 是一个基于 CUDA 的二维粒子引擎人工生命模拟器，可以模拟由神经网络驱动、能自我复制和演化的数字生命体。本项目在其官方 **v4.12.3** 源码基础上，将界面完整汉化为简体中文。

> 本项目是**非官方汉化版**，原项目由 [Christian Heinemann (chrxh)](https://github.com/chrxh/alien) 开发并维护，遵循 BSD 3-Clause 许可证。

---

## 📥 下载与安装

普通用户**无需自行编译**，直接到本仓库的 **[Releases](../../releases)** 页面下载安装程序：

1. 下载 `ALIEN-中文版-x.x.x-安装程序.exe`
2. 双击运行，按中文向导安装即可
3. 从开始菜单或桌面快捷方式启动

---

## 🖥️ 系统要求

- Windows 10 / 11 64 位
- **NVIDIA 显卡**，计算能力 6.0 或更高（GeForce 10 系列及以上）
- 已安装最新 NVIDIA 显卡驱动

> 没有 NVIDIA 显卡无法运行（这是引擎本身的要求，非汉化所致）。

---

## 🀄 汉化说明

- 完整汉化了游戏的菜单、窗口、参数、对话框、提示信息、入门指南、帮助文档等界面文本。
- 服务器上由用户上传的模拟作品名、作者名等**动态内容**保持原文（它们不在程序内，由服务器实时下载）。
- 系统文件选择对话框中的少量词汇（如 Search/Save）保持英文（属第三方库，且与系统导航逻辑耦合）。
- 中文字体使用 **Noto Sans SC（思源黑体）**，遵循 SIL Open Font License，可自由分发。

---

## 🔨 自行编译

如果你想自己编译（例如想改翻译或换字体）：

### 前置条件
- Visual Studio 2022（含「使用 C++ 的桌面开发」工作负载）
- CUDA Toolkit 12.8 或更高（新显卡需要；老显卡可用 11.2+）
- CMake（VS 自带即可）

### 步骤
```bash
# 1. 本仓库未包含 vcpkg 子模块，需先获取（完整克隆，勿用 --depth）
cd external
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg && bootstrap-vcpkg.bat
cd ../..

# 2. 配置（CUDA 架构按你的显卡设置，RTX 50 系为 120）
cmake -S . -B build -G "Ninja" -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=120

# 3. 编译
cmake --build build --config Release --target alien
```
生成的 `alien.exe` 在 `build/` 下，需连同 `resources/` 一起运行。

> 关于字体：默认使用开源的 Noto Sans SC（在 `source/Gui/StyleRepository.cpp` 中加载）。

---

## 📜 许可证与致谢

- 本汉化版遵循原项目的 **BSD 3-Clause** 许可证（见 `LICENSE`）。
- 衷心感谢原作者 **Christian Heinemann** 及所有贡献者创造了这个出色的项目。
- 原项目主页：<https://alien-project.org>
- 原项目源码：<https://github.com/chrxh/alien>
- 中文字体 [Noto Sans SC](https://fonts.google.com/noto/specimen/Noto+Sans+SC)，SIL Open Font License。

原作者的英文说明见 [README.en.md](README.en.md)。
