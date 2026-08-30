cmake_minimum_required(VERSION 3.20)

# WebView2 GUI 组件库 (STATIC): 定义 = 任何依赖 WebView2 框架的 GUI 组件库。
# 目前含 WebCodeEditor (网页版代码编辑器, 实现 ICodeEditor);
# 仅链接本库的程序才依赖 WebView2 (WebView2Loader.dll), 不使用则零依赖。
add_library(HiBerGUIWebView2 STATIC
    src/web_code_editor.cpp
        include/web_code_editor.h
)
target_include_directories(HiBerGUIWebView2
    PUBLIC  include
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/../HiBerGUILibrary/include
    PRIVATE src
)
target_link_libraries(HiBerGUIWebView2
    PUBLIC
        Qt6::Core
        Qt6::Widgets
    PRIVATE
        HiBerGUILibrary
        unofficial::webview2::webview2
)