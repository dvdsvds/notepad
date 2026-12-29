#include "menubar.hpp"
#include "recent.hpp"
#include "../editor/editor.hpp"

#include <cx/gui/text_file.hpp>
#include <ctime>
#include <format>

using namespace cx::gui;

static void openPath(Ui& ui, const std::string& path) {
    std::string text;
    if (path.empty() || !readText(path, text)) return;
    newTab(ui);
    TabBar tabs = ui.findTabBar("tabs");
    int idx = tabs.getCount() - 1;
    tabs.setTitle(idx, path.substr(path.find_last_of("\\/") + 1));
    tabs.setData(idx, path);
    ui.findPages("documents").findTextarea(nullptr).setText(text);
    pushRecent(path);
    ui.change("recent", recentFiles());
}

static void clearRecentList(Ui& ui) {
    clearRecent();
    ui.change("recent", std::vector<std::string>{});
}

static void savedAs(Ui& ui, const std::string& path, int idx) {
    if (path.empty() || !writeText(path, ui.findPages("documents").findTextarea(idx).getText())) return;
    TabBar tabs = ui.findTabBar("tabs");
    tabs.setDirty(idx, false);
    ui.findPages("documents").findTextarea(idx).setSaved();
    tabs.setData(idx, path);
    tabs.setTitle(idx, path.substr(path.find_last_of("\\/") + 1));
    pushRecent(path);
    ui.change("recent", recentFiles());
}

static void saveAs(Ui& ui) {
    int idx = ui.getIndex("tabs");
    ui.saveFile({{"Text documents", "txt"}, {"All files", "*"}}, ui.findTabBar("tabs").getTitle(idx), savedAs, idx);
}

static void save(Ui& ui) {
    int idx = ui.getIndex("tabs");
    TabBar tabs = ui.findTabBar("tabs");
    std::string path = tabs.getData(idx);
    if (path.empty()) return saveAs(ui);
    if (!writeText(path, ui.findPages("documents").findTextarea(idx).getText())) return;
    tabs.setDirty(idx, false);
    ui.findPages("documents").findTextarea(idx).setSaved();
}

static void saveAll(Ui& ui) {
    TabBar tabs = ui.findTabBar("tabs");
    Pages documents = ui.findPages("documents");
    int untitled = -1;
    for (int i = 0; i < tabs.getCount(); ++i) {
        if (!tabs.getDirty(i)) continue;
        std::string path = tabs.getData(i);
        if (path.empty()) {
            if (untitled < 0) untitled = i;
            continue;
        }
        if (writeText(path, documents.findTextarea(i).getText())) { tabs.setDirty(i, false); documents.findTextarea(i).setSaved(); }
    }
    if (untitled < 0) return;
    ui.change("tabs", untitled);
    saveAs(ui);
}

static void closeTab(Ui& ui) {
    TabBar tabs = ui.findTabBar("tabs");
    if (tabs.getCount() > 0) tabs.close(ui.getIndex("tabs"));
}

static TextArea current(Ui& ui) { return ui.findPages("documents").findTextarea(nullptr); }

static void updateEdit(Ui& ui) {
    TextArea editor = current(ui);
    bool selected = !editor.getSelection().empty();
    ui.setEnabled("undo", editor.canUndo() && !selected);
    ui.setEnabled("cut", selected);
    ui.setEnabled("copy", selected);
    ui.setEnabled("del", selected);
}

static void timeDate(Ui& ui) {
    std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    int hour = local.tm_hour % 12 == 0 ? 12 : local.tm_hour % 12;
    current(ui).replace(std::format("{}:{:02} {} {}/{}/{}", hour, local.tm_min, local.tm_hour < 12 ? "AM" : "PM", local.tm_mon + 1, local.tm_mday, local.tm_year + 1900));
}

static void wordWrap(Ui& ui) {
    Pages documents = ui.findPages("documents");
    bool on = ui.getChecked("word-wrap");
    for (int i = 0; i < documents.getCount(); ++i) documents.findTextarea(i).setWordWrap(on);
}

static void showZoom(Ui& ui, int per) { ui.change("zoom", std::to_string(per) + "%"); }

static void zoomAll(Ui& ui, int delta) {
    Pages documents = ui.findPages("documents");
    int next = delta = 0 ? 100 : current(ui).getZoom() + delta;
    for (int i = 0; i < documents.getCount(); ++i) documents.findTextarea(i).setZoom(next);
    showZoom(ui, current(ui).getZoom());
}

static void wheelZoom(Ui& ui, int page) {
    Pages documents = ui.findPages("documents");
    int per = documents.findTextarea(page).getZoom();
    for (int i = 0; i < documents.getCount(); ++i) documents.findTextarea(i).setZoom(per);
    showZoom(ui, per);
}

Component menubar() {
    return Component(
        [] {
            return menuBar(
                {nullptr, nullptr},
                menu(
                    {nullptr, nullptr},
                    "File",
                    item({"new-tab", nullptr}, "New tab", nullptr),
                    item({"new-window", nullptr}, "New window", nullptr),
                    item({"new-markdown-tab", nullptr}, "New Markdown tab", nullptr),
                    item({"open", nullptr}, "Open", nullptr),
                    submenu(
                        {nullptr, nullptr},
                        "Recent",
                        itemList({"recent", nullptr}, recentFiles()),
                        separator(),
                        item({"clear-recent", nullptr}, "Clear list", nullptr)
                    ),
                    item({"save", nullptr}, "Save", nullptr),
                    item({"save-as", nullptr}, "Save as", nullptr),
                    item({"save-all", nullptr}, "Save all", nullptr),
                    separator(),
                    item({"page-setup", nullptr}, "Page setup", nullptr),
                    item({"print", nullptr}, "Print", nullptr),
                    separator(),
                    item({"close-tab", nullptr}, "Close tab", nullptr),
                    item({"close-window", nullptr}, "Close Window", nullptr),
                    item({"exit", nullptr}, "Exit", nullptr)
                ),
                menu(
                    {"edit", nullptr},
                    "Edit",
                    item({"undo", nullptr}, "Undo", nullptr),
                    separator(),
                    item({"cut", nullptr}, "Cut", nullptr),
                    item({"copy", nullptr}, "Copy", nullptr),
                    item({"paste", nullptr}, "Paste", nullptr),
                    item({"del", nullptr}, "Delete", nullptr),
                    separator(),
                    item({"clear-formatting", nullptr}, "Clear formatting", nullptr),
                    separator(),
                    item({"find", nullptr}, "Find", nullptr),
                    item({"find-next", nullptr}, "Find next", nullptr),
                    item({"find-previous", nullptr}, "Find previous", nullptr),
                    item({"replace", nullptr}, "Replace", nullptr),
                    item({"go-to", nullptr}, "Go to...", nullptr),
                    separator(),
                    item({"select-all", nullptr}, "Select all", nullptr),
                    item({"time-date", nullptr}, "Time/Date", nullptr),
                    separator(),
                    item({"font", nullptr}, "Font", nullptr)
                ),
                menu(
                    {"view", nullptr},
                    "View",
                    submenu(
                        {nullptr, nullptr},
                        "Zoom",
                        item({"zoom-in", nullptr}, "Zoom in", nullptr),
                        item({"zoom-out", nullptr}, "Zoom out", nullptr),
                        item({"zoom-reset", nullptr}, "Restore default zoom", nullptr)
                    ),
                    checkItem({"status-bar", nullptr}, "Status bar", true),
                    checkItem({"word-wrap", nullptr}, "Word wrap", true),
                    item({"markdown", nullptr}, "Markdown", nullptr)
                )
            );
        },
        [](Ui& ui) {
            ui.setShortcut("new-tab", "Ctrl+N");
            ui.onClick("new-tab", newTab);
            
            ui.setShortcut("new-window", "Ctrl+Shift+N");
            ui.onClick("new-window", [](Ui& ui) { ui.openNew(); });
            
            ui.setShortcut("open", "Ctrl+O");
            ui.onClick("open", [](Ui& ui) { ui.openFile({{"Text documents", "txt"}, {"All files", "*"}}, openPath); });

            ui.onClick("recent", [](Ui& ui) { openPath(ui, ui.getText("recent")); });
            ui.onClick("clear-recent", clearRecentList);
            
            ui.setShortcut("save", "Ctrl+S");
            ui.onClick("save", save);

            ui.setShortcut("save-as", "Ctrl+Shift+S");
            ui.onClick("save-as", saveAs);
            
            ui.setShortcut("save-all", "Ctrl+Alt+S");
            ui.onClick("save-all", saveAll);
            
            ui.setShortcut("close-tab", "Ctrl+W");
            ui.onClick("close-tab", closeTab);
            
            ui.setShortcut("close-window", "Ctrl+Shift+W");
            ui.onClick("close-window", [](Ui& ui) { ui.close(); });
            ui.onClick("exit", [](Ui& ui) { ui.close(); });
            
            ui.onOpen("edit", updateEdit);
            ui.setShortcut("undo", "Ctrl+Z");
            ui.onClick("undo", [](Ui& ui) { current(ui).undo(); });

            ui.setShortcut("cut", "Ctrl+X");
            ui.onClick("cut", [](Ui& ui) { current(ui).cut(); });

            ui.setShortcut("copy", "Ctrl+C");
            ui.onClick("copy", [](Ui& ui) { current(ui).copy(); });

            ui.setShortcut("paste", "Ctrl+V");
            ui.onClick("paste", [](Ui& ui) { current(ui).paste(); });

            ui.setShortcut("del", "Del");
            ui.onClick("del", [](Ui& ui) { current(ui).replace(""); });

            ui.setShortcut("select-all", "Ctrl+A");
            ui.onClick("select-all", [](Ui& ui) { current(ui).selectAll(); });
            
            ui.setShortcut("time-date", "F5");
            ui.onClick("time-date", timeDate);
            ui.onChange("word-wrap", wordWrap);
            
            ui.setShortcut("zoom-in", "Ctrl+Plus");
            ui.onClick("zoom-in", zoomAll, 10);

            ui.setShortcut("zoom-out", "Ctrl+Minus");
            ui.onClick("zoom-out", zoomAll, -10);

            ui.setShortcut("zoom-reset", "Ctrl+0");
            ui.onClick("zoom-reset", zoomAll, 0);
            ui.onZoom("documents", wheelZoom);
        }
    );
}