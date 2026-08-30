cmake_minimum_required(VERSION 3.20)
project(HiBerGUILibCPP VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# ============================================================
# HiBerGUILibCPP — HiBer2007 系列软件的通用 GUI 组件库整体
#   1) HiBerGUILibrary    基础 GUI 组件库 (STATIC, HiBerGUI::, 零 WebView2)
#   2) HiBerGUIWebView2   任何依赖 WebView2 框架的 GUI 组件库 (STATIC, HiBerGUI::)
# 协议: LGPL-2.1 (见 LICENSE)
# ============================================================

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(unofficial-webview2 CONFIG REQUIRED)

add_subdirectory(HiBerGUILibrary)
add_subdirectory(HiBerGUIWebView2)

option(HIBERGUI_BUILD_EXAMPLES "Build examples" ON)
if(HIBERGUI_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()