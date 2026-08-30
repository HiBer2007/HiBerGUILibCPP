#include <QApplication>
#include <QTabWidget>

#include "code_editor.h"
#include "web_code_editor.h"

// 最小集成示例: 同一窗口内同时展示 HiBerGUILibrary 的 Qt 版 CodeEditor
// 与 HiBerGUIWebView2 的 WebView2 版 WebCodeEditor (同一 ICodeEditor 接口)。
int main(int argc, char** argv)
{
    QApplication app(argc, argv);

    QTabWidget tabs;
    tabs.setWindowTitle(QStringLiteral("HiBerGUILibCPP demo"));

    auto* qtEditor = new HiBerGUI::CodeEditor(&tabs);
    qtEditor->setLanguage(QStringLiteral("json"));
    qtEditor->setPlainText(QStringLiteral("{\n  \"hello\": \"world\"\n}"));

    auto* webEditor = new HiBerGUI::WebCodeEditor(&tabs);
    webEditor->setLanguage(QStringLiteral("json"));
    webEditor->setPlainText(QStringLiteral("{\n  \"web\": \"view2\"\n}"));

    tabs.addTab(qtEditor, QStringLiteral("Qt CodeEditor"));
    tabs.addTab(webEditor, QStringLiteral("WebView2 CodeEditor"));
    tabs.resize(800, 500);
    tabs.show();

    return app.exec();
}