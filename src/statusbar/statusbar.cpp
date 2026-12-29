#include "statusbar.hpp"

#include <string>

using namespace cx::gui;

static void showCursor(Ui& ui, int page) {
    if (page != ui.getIndex("documents")) return;
    TextArea editor = ui.findPages("documents").findTextarea(page);
    ui.change("position", "Ln " + std::to_string(editor.getCursorLine()) + ", Col " + std::to_string(editor.getCursorColumn()));
}

void showPosition(Ui& ui) { showCursor(ui, ui.getIndex("documents")); }

Component statusBar() {
    return Component(
        [] {
            return statusBar(
                {"status", nullptr}, 
                label({"position", nullptr}, "Ln 1, Col 1"),
                spacer(),
                label({"zoom", nullptr}, "100%"),
                label({"encoding", nullptr}, "UTF-8")
            );
        },
        [](Ui& ui) { ui.onCursor("documents", showCursor); }
    );
}