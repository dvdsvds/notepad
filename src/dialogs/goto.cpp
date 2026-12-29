#include "goto.hpp"

#include <charconv>
#include <string>

using namespace cx::gui;

static void openGoTo(Ui& ui) {
    TextArea editor = ui.findPages("documents").findTextarea(nullptr);
    ui.change("goto-line", std::to_string(editor.getCursorLine()));
    ui.setVisible("goto-dialog", true);
    ui.setFocus("goto-line");
}

static void goTo(Ui& ui) {
    std::string text = ui.getText("goto-line");
    int line = 0;
    std::from_chars(text.data(), text.data() + text.size(), line);
    if (!ui.findPages("documents").findTextarea(nullptr).goToLine(line)) return;
    ui.setVisible("goto-dialog", false);
    ui.setFocus("documents");
}

static void behave(Ui& ui) {
    ui.setShortcut("go-to", "Ctrl+G");
    ui.onClick("go-to", openGoTo);
    ui.onClick("goto-go", goTo);
    ui.onSubmit("goto-line", goTo);
    ui.onClick("goto-cancel", [](Ui& ui) { ui.setVisible("goto-dialog", false); });
}

Component goToDialog() {
    return Component(
        [] {
            return dialog(
                {"goto-dialog", nullptr},
                "Go To Line",
                column(
                    {nullptr, nullptr},
                    input({"goto-line", nullptr}, "Line number", ""),
                    row(
                        {"goto-buttons", nullptr},
                        spacer(),
                        button({"goto-go", nullptr}, "Go To", nullptr),
                        button({"goto-cancel", nullptr}, "Cancel", nullptr)
                    )
                )
            );
        },
        behave
    );
}