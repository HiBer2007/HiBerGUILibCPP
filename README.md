# HiBerGUILibCPP — HiBer2007 系列软件通用 GUI 组件库（整体）

> HiBerGUILibrary（基础 GUI 组件）与 HiBerGUIWebView2（WebView2 框架组件）的
> 统一代码仓库，两者视为一个整体发布。
> 发布协议：**OIHS 1.2**（见 `LICENSE`）。仅依赖 **Qt6 + nlohmann-json + WebView2**，
> 零领域依赖，可独立复用于任意 C++/Qt 项目。

## 这是什么

仓库含两个静态库，共享命名空间 `HiBerGUI`：

| 目录 | 库 | 定义 | 说明 |
|------|----|------|------|
| `HiBerGUILibrary/` | `HiBerGUILibrary` | 基础 GUI 组件库 | 动画进度条、Toast、进度卡片、工作卡片、双树面板、文件内容编辑器、代码编辑器（Qt 版）、Git 面板、合并预览、深折叠行为、.gitignore 高亮器等。**零 WebView2 依赖** |
| `HiBerGUIWebView2/` | `HiBerGUIWebView2` | **任何依赖 WebView2 框架的 GUI 组件库** | 目前含 `WebCodeEditor`（WebView2 网页版代码编辑器，与 Qt 版 CodeEditor 实现同一 `ICodeEditor` 接口）。仅链接本库的程序才依赖 WebView2（WebView2Loader.dll） |

两者视为整体：两个库可以独立使用，也可以一起使用（`WebCodeEditor` 的接口与
基础库 `ICodeEditor` 完全一致，宿主可随时在 Qt 版 / Web 版之间切换）。

## 目录结构

```
HiBerGUILibCPP/
├── CMakeLists.txt            # 顶层: project + find_package + 两个子库 + 示例
├── vcpkg.json                # 依赖: nlohmann-json, webview2
├── LICENSE                   # OIHS 1.2
├── README.md
├── HiBerGUILibrary/          # 基础 GUI 组件库 (STATIC)
│   ├── CMakeLists.txt
│   ├── include/              # animated_progress / toast_notification / progress_card /
│   │                         # work_card / work_card_stack / code_editor_interface /
│   │                         # code_editor / gitignore_highlighter / merge_preview_dialog /
│   │                         # deep_tree_behavior / output_tree_panel / repo_tree_panel /
│   │                         # file_content_editor / git_panel
│   └── src/
├── HiBerGUIWebView2/         # WebView2 GUI 组件库 (STATIC)
│   ├── CMakeLists.txt
│   ├── include/web_code_editor.h
│   └── src/web_code_editor.cpp
└── examples/                 # 最小集成示例 (hibergui_demo, 库 + EXE 链接闭环验证)
    ├── CMakeLists.txt
    └── main.cpp
```

## 快速构建（Debug）

```powershell
# 需先 call vcvars64.bat（MSVC 环境）
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
cmake -B build -S . `
    -DCMAKE_TOOLCHAIN_FILE=H:/vcpkg/scripts/buildsystems/vcpkg.cmake `
    -DCMAKE_PREFIX_PATH=H:/Qt/6.11.1/msvc2022_64
cmake --build build --config Debug
```

本机路径（Qt / vcpkg）按实际环境调整；`webview2` port 首次安装会从 GitHub 下载
SDK，网络受限时需手动放入 vcpkg downloads 缓存。

产物（`build/Debug/`）：`HiBerGUILibrary.lib`、`HiBerGUIWebView2.lib`、
`hibergui_demo.exe`（可选示例，`-DHIBERGUI_BUILD_EXAMPLES=OFF` 关闭）。

## 集成（CMake）

```cmake
add_subdirectory(HiBerGUILibCPP)   # 或 add_subdirectory(路径 HiBerGUILibCPP_build)
target_link_libraries(MyApp PRIVATE HiBerGUILibrary HiBerGUIWebView2)
```

源码侧（组件均在 `namespace HiBerGUI`）：

```cpp
#include <code_editor.h>            // Qt 版编辑器 (零 WebView2)
#include <web_code_editor.h>        // WebView2 版编辑器 (仅链接 WebView2 库时)
#include <toast_notification.h>     // Toast 通知等

auto* ed = new HiBerGUI::CodeEditor(this);
ed->setLanguage("json");
ed->setPlainText("{ \"a\": 1 }");
```

## 公共接口速览

两个库均以 `namespace HiBerGUI` 提供；编辑组件统一走 `ICodeEditor`
（`code_editor_interface.h`）：

```cpp
enum class CodeEditorKind { Qt, Web };
void registerCodeEditorFactory(CodeEditorKind kind, CodeEditorFactoryFn fn);
ICodeEditor* createCodeEditor(CodeEditorKind kind, QWidget* parent);
```

- `HiBerGUILibrary`：`AnimatedProgress` / `ToastNotification` / `ProgressCard` /
  `WorkCard` / `WorkCardStack` / `CodeEditor`（Qt 版）/ `GitIgnoreHighlighter` /
  `MergePreviewDialog` / `DeepTreeBehavior` / `OutputTreePanel` / `RepoTreePanel` /
  `FileContentEditor` / `GitPanel`
- `HiBerGUIWebView2`：`WebCodeEditor`（WebView2 版，`createWebCodeEditor(parent)`
  或经工厂分发创建；系统缺失 WebView2 运行时显示错误占位，不崩溃）

## 示例

`examples/` 目录含最小集成示例（同一窗口并排 Qt 版与 WebView2 版编辑器）。
独立构建：

```powershell
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=<vcpkg.cmake> -DCMAKE_PREFIX_PATH=<Qt6>
cmake --build build --config Debug
```

## 在 HiBer2007 主工程中的使用

宿主工程以 **git submodule** 引用本仓库
（`modules/HiBerGUILibCPP`），构建时 `add_subdirectory` 直接获得两个库。
`EditorDemo` 演示 EXE 同时链接两库对比 Qt/Web 版编辑器。

## 许可证

本项目采用 **OH IT'S HiBer'S SHIT 私有许可证（OIHS）版本 1.2**。OIHS 是私有、源码可用的许可证，不是开源许可证，不向公众授予使用许可。

除 OIHS 1.2 明确允许的情形外，任何使用均须取得单独的书面 OIHS-UAL；商业使用须取得明确允许商业使用的 UAL。官方发布的二进制发行文件可无需 UAL 用于非商业用途。贡献受 OIHS-CLA 管辖（参见 https://github.com/HiBer2007/OIHS）。

- 英文正式文本：[LICENSE](LICENSE)
- 中文译本：[LICENSE.CN](LICENSE.CN)

SPDX-License-Identifier: LicenseRef-OIHS-1.2
