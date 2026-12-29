#include "font.hpp"

#include <algorithm>
#include <vector>
#include <string>

using namespace cx::gui;

static TextArea current(Ui& ui) { return ui.findPages("documents").findTextarea(nullptr); }

static void preview(Ui& ui) {
    Input sample = ui.findInput("font-preview");
    sample.setFont(ui.getText("font-family"));
    sample.setFontSize(static_cast<int>(ui.getNumber("font-size")));
}

static void openFont(Ui& ui) {
    TextArea editor = current(ui);
    std::vector<std::string> fonts = systemFonts();
    auto found = std::find(fonts.begin(), fonts.end(), editor.getFont());
    if (found != fonts.end()) ui.change("font-family", static_cast<int>(found - fonts.begin()));
    ui.change("font-size", static_cast<double>(editor.getFontSize()));
    preview(ui);
    ui.setVisible("font-dialog", true);
    ui.setFocus("font-family");
}

static void applyFont(Ui& ui) {
    Pages documents = ui.findPages("documents");
    std::string family = ui.getText("font-family");
    int size = static_cast<int>(ui.getNumber("font-size"));
    for (int i = 0; i < documents.getCount(); ++i) {
        documents.findTextarea(i).setFont(family);
        documents.findTextarea(i).setFontSize(size);
    }
    ui.setVisible("font-dialog", false);
    ui.setFocus("documents");
}

static void behave(Ui& ui) {
    ui.onClick("font", openFont);
    ui.onChange("font-family", preview);
    ui.onChange("font-size", preview);
    ui.onClick("font-ok", applyFont);
    ui.onClick("font-cancel", [](Ui& ui) { ui.setVisible("font-dialog", false); });
}


Component fontDialog() {
    return Component(
        [] {
            return dialog(
                {"font-dialog", nullptr},
                "Font",
                column(
                    {nullptr, nullptr},
                    dropdown({"font-family", nullptr}, systemFonts(), 0),
                    spin({"font-size", nullptr}, 8, 72, 17),
                    input({"font-preview", nullptr}, nullptr, "AaBbYyZz 가나다 123"),
                    row(
                        {"font-buttons", nullptr},
                        spacer(),
                        button({"font-ok", nullptr}, "OK", nullptr),
                        button({"font-cancel", nullptr}, "Cancel", nullptr)
                    )
                )
            );
        },
        behave
    );
}