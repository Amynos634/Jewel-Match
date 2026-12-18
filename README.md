# Jewel Match

数据结构综合实训：用 Qt 实现宝石消消乐。目前已配置构建环境和启动窗口，游戏逻辑待实现。

## 环境与运行

- C++17、Qt 6.5+（Core、Gui、Widgets）、CMake 3.21+。
- 本机使用 Qt 6.9.3 + MinGW 64-bit。

### Windows 安装与配置

1. 下载 [Qt Online Installer](https://www.qt.io/download-qt-installer-oss)，登录 Qt 账号，选择自定义安装。已有 Qt 的同学可运行安装目录里的 `MaintenanceTool.exe` 添加组件。
2. 选择一个 **Qt 6.5 或更新版本的 MinGW 64-bit** 桌面套件，并安装与它匹配的 **MinGW、Qt Creator、CMake、Ninja**。本项目只需要基础模块 Core、Gui、Widgets。
3. 打开 Qt Creator，在“首选项 / 设置 → Kits（构建套件）”中确认有对应的 Desktop Qt MinGW 套件。Qt 版本、编译器和 CMake 应齐全，不能把 MinGW 版 Qt 与 MSVC 编译器混用。
4. 通过“文件 → 打开文件或项目”选择仓库根目录的 `CMakeLists.txt`，勾选该套件，配置项目后构建并运行 `JewelMatch`。

若没有自动识别套件，在设置中手动添加以下工具，再将它们选入同一个 Kit（路径以本机安装位置为例）：

| 配置项 | 路径 |
| --- | --- |
| Qt Versions | `D:/Qt/6.9.3/mingw_64/bin/qmake.exe` |
| C++ 编译器 | `D:/Qt/Tools/mingw1310_64/bin/g++.exe` |
| CMake | `D:/Qt/Tools/CMake_64/bin/cmake.exe` |
| Ninja（生成器选择 Ninja） | `D:/Qt/Tools/Ninja/ninja.exe` |

版本不同，目录名也可能不同。找不到 Qt6 时，将项目的 CMake 配置项 `CMAKE_PREFIX_PATH` 设为 `D:/Qt/6.9.3/mingw_64`（不是 `bin` 目录）；更换 Qt 或编译器后清除原构建目录并重新配置。

配置方法参考 [Qt Creator 官方说明](https://doc.qt.io/qtcreator/creator-configuring.html)。

### 命令行运行

命令行构建（在 Qt 开发终端执行，Qt 路径按实际安装位置修改）：

确保 Qt 的 `bin`、匹配的 MinGW `bin`、CMake `bin` 和 Ninja 目录已加入当前终端的 `PATH`。

```powershell
cmake --preset debug -DCMAKE_PREFIX_PATH="D:/Qt/6.9.3/mingw_64"
cmake --build --preset debug
./build/debug/JewelMatch.exe
```

### VS Code

用 VS Code 打开仓库根目录，安装推荐的 **C/C++** 和 **CMake Tools** 扩展。
按 `Ctrl+Shift+P`，运行 **CMake: Select Configure Preset**，选 `local-debug`，再执行 **CMake: Configure** 和 **CMake: Build**。通过 **CMake: Run Without Debugging** 启动程序。Qt 头文件路径由 CMake Tools 提供给 IntelliSense。

`local-debug` 来自本机的 `CMakeUserPresets.json`。其他电脑可在匹配的 Qt 开发终端中启动 VS Code，按各自的安装位置修改 `.vscode/settings.json` 中的 CMake 路径，选择 `debug` 并在工作区设置中用 `cmake.configureEnvironment` 设置 `Qt6_ROOT` 为 Qt 套件根目录。构建整个 CMake 项目，避免使用“运行当前 C++ 文件”单独编译 `main.cpp`。

## 分工
棋盘算法待接入，目前显示空盘。参见 [规范](CONTRIBUTING.md)、[接口](docs/design.md)、[需求](docs/requirements.md)、[测试](docs/testing.md)。

|成员|分支|职责|
|---|---|---|
|赵晨阳 bobemanek767-lgtm|feature/turn|game.cpp 回合撤销、集成及 game.h|
|刘腾俊 MengPaul07|feature/board|board.cpp 棋盘规则|
|严子宁 MrNucleus|feature/ui|gameview.cpp 界面|
|崔津硕 Amynos634|test/gameplay|tests/ 固定盘与测试|
