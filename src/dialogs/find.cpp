#include "find.hpp"

using namespace cx::gui;

struct FindBar {
    bool replace = false;
};

static TextArea current(Ui& ui) {
    return ui.findPages("documents").findTextarea(nullptr);
}

static void search(Ui& ui, bool backward) {
    FindOptions options;
    options.matchCase = ui.getChecked("find-case");
    options.backward = backward;
    current(ui).find(ui.getText("find-text"), options);
}

static void showReplace(Ui& ui, bool on) {
    ui.state<FindBar>().replace = on;
    ui.setVisible("replace-row", on);
}

static void openBar(Ui& ui, bool replace) {
    std::string selected = current(ui).getSelection();
    if (!selected.empty()) ui.change("find-text", selected);
    ui.setVisible("find-bar", true);
    showReplace(ui, replace);
    ui.setFocus("find-text");
}

static void replaceOne(Ui& ui) {
    TextArea editor = current(ui);
    if (!editor.getSelection().empty()) editor.replace(ui.getText("replace-text"));
    search(ui, false);
}

static void replaceAll(Ui& ui) {
    FindOptions options;
    options.matchCase = ui.getChecked("find-case");
    current(ui).replaceAll(ui.getText("find-text"), ui.getText("replace-text"), options);
}

static void findKey(Ui& ui, const std::string& key) {
    if (key != "Esc") return;
    ui.setVisible("find-bar", false);
    ui.setFocus("documents");
}

static void behave(Ui& ui) {
    ui.setVisible("find-bar", false);
    ui.onKey("find-bar", findKey);
    ui.setShortcut("find", "Ctrl+F");
    ui.onClick("find", openBar, false);
    ui.setShortcut("find-next", "F3");
    ui.onClick("find-next", search, false);
    ui.setShortcut("find-previous", "Shift+F3");
    ui.onClick("find-previous", search, true);
    ui.setShortcut("replace", "Ctrl+H");
    ui.onClick("replace", openBar, true);
    ui.onClick("find-down", search, false);
    ui.onClick("find-up", search, true);
    ui.onSubmit("find-text", search, false);
    ui.onClick("find-toggle", [](Ui& ui) { showReplace(ui, !ui.state<FindBar>().replace); });
    ui.onClick("find-close", [](Ui& ui) { ui.setVisible("find-bar", false); });
    ui.onClick("replace-one", replaceOne);
    ui.onClick("replace-all", replaceAll);
}

Component findBar() {
    return Component(
        [] {
            return column(
                {"find-bar", nullptr},
                row(
                    {"find-row", nullptr},
                    button({"find-toggle", nullptr, "Toggle replace"}, nullptr, "icons.chevron-right"),
                    input({"find-text", nullptr}, "Find", ""),
                    button({"find-down", nullptr, "Next"}, nullptr, "icons.chevron-down"),
                    button({"find-up", nullptr, "Previous"}, nullptr, "icons.chevron-up"),
                    checkbox({"find-case", nullptr}, "Aa", false),
                    button({"find-close", nullptr, "Close"}, nullptr, "icons.close")
                ),
                row(
                    {"replace-row", nullptr},
                    input({"replace-text", nullptr}, "Replace", ""),
                    button({"replace-one", nullptr}, "Replace", nullptr),
                    button({"replace-all", nullptr}, "Replace all", nullptr)
                )
            );
        },
        behave
    );
}