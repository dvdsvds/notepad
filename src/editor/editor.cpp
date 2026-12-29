#include "editor.hpp"

using namespace cx::gui;

void newTab(Ui& ui) {
    Pages documents = ui.findPages("documents");
    TextArea first = documents.findTextarea(0);
    ui.findTabBar("tabs").add("Untitled");
    documents.add(textarea({nullptr, "doc"}, nullptr, ""));
    ui.change("documents", documents.getCount() - 1);
    TextArea page = documents.findTextarea(nullptr);
    page.setWordWrap(ui.getChecked("word-wrap"));
    page.setZoom(first.getZoom());
    page.setFont(first.getFont());
    page.setFontSize(first.getFontSize());
}

static void makeDirty(Ui& ui) { ui.findTabBar("tabs").setDirty(ui.getIndex("documents"), ui.findPages("documents").findTextarea(nullptr).getModified()); }

Component editor() {
    return Component(
        [] { 
            std::vector<NodePtr> first;
            first.push_back(textarea({nullptr, "doc"}, nullptr, ""));
            return pages({"documents", nullptr}, std::move(first), 0);
        },
        [](Ui& ui) { ui.onChange("documents", makeDirty); }
    );
}