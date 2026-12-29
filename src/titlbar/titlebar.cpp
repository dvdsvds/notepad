#include "titlebar.hpp"
#include "../editor/editor.hpp"

#include <string>

using namespace cx::gui;

static const std::vector<FileFilter> kFilters = {{"Text documents", "txt"}, {"All files", "*"}};

static void removeTab(Ui& ui, int idx) {
    ui.findTabBar("tabs").remove(idx);
    ui.findPages("documents").remove(idx);
    ui.change("documents", ui.getIndex("tabs"));
}

static bool writeTab(Ui& ui, int idx, const std::string& path) {
    if (path.empty() || !writeText(path, ui.findPages("documents").findTextarea(idx).getText())) return false;
    TabBar tabs = ui.findTabBar("tabs");
    tabs.setData(idx, path);
    tabs.setDirty(idx, false);
    ui.findPages("documents").findTextarea(idx).setSaved();
    return true;
}

static void savedThenClose(Ui& ui, const std::string& path, int idx) { if (writeTab(ui, idx, path)) removeTab(ui, idx); }

static void tabAnswer(Ui& ui, int picked, int idx) {
    if (picked == 1) return removeTab(ui, idx); 
    if (picked == 0) return; 
    TabBar tabs = ui.findTabBar("tabs");
    std::string path = tabs.getData(idx);
    if (path.empty()) return ui.saveFile(kFilters, tabs.getTitle(idx), savedThenClose, idx);
    if (writeTab(ui, idx, path)) removeTab(ui, idx);
}

static void askTab(Ui& ui, int idx) {
    TabBar tabs = ui.findTabBar("tabs");
    if (!tabs.getDirty(idx)) return removeTab(ui, idx); 
    ui.ask("Save changes to " + tabs.getTitle(idx) + "?", {"Save", "Don't save", "Cancel"}, tabAnswer, idx);
}

static void closeNext(Ui& ui);

static void savedThenNext(Ui& ui, const std::string& path, int idx) { if (writeTab(ui, idx, path)) closeNext(ui); }

static void windowAnswer(Ui& ui, int picked, int idx) {
    TabBar tabs = ui.findTabBar("tabs");
    if (picked == 1) {
        tabs.setDirty(idx, false);
        return closeNext(ui);
    }
    if (picked != 0) return;
    std::string path = tabs.getData(idx);
    if (path.empty()) return ui.saveFile(kFilters, tabs.getTitle(idx), savedThenNext, idx);
    if (writeTab(ui, idx, path)) closeNext(ui);
}

static void closeNext(Ui& ui) {
    TabBar tabs = ui.findTabBar("tabs");
    for (int i = 0; i < tabs.getCount(); ++i) {
        if (!tabs.getDirty(i)) continue;
        ui.change("tabs", i);
        ui.change("documents", i);
        return ui.ask("Save changes to " + tabs.getTitle(i) + "?", {"Save", "Don't save", "Cancel"}, windowAnswer, i);
    }
    ui.close();
}

static void behave(Ui& ui) {
    ui.onChange("tabs", [](Ui& ui) { ui.change("documents", ui.getIndex("tabs")); });
    ui.onClick("add-tab", newTab);
    ui.onClose("tabs", askTab);
    ui.onClose("window", closeNext);
}

Component titlebar() {
    return Component(
        [] {
            return titleBar(
                {nullptr, nullptr},
                icon("icons.file"),
                tabBar({"tabs", nullptr}, {"Untitled"}, 0),
                button({"add-tab", nullptr, "New tab"}, nullptr, "icons.plus")
            );
        },
        behave
    );
}