#include "dialogs/find.hpp"
#include "dialogs/font.hpp"
#include "dialogs/goto.hpp"
#include "menubar/menubar.hpp"
#include "editor/editor.hpp"
#include "statusbar/statusbar.hpp"
#include "titlbar/titlebar.hpp"

using namespace cx::gui;

int main () {
    App notepad("NotePad", 1600, 1000);
    if (!notepad.watchStyle("style/style.css")) std::puts("style note found");

    notepad.add(titlebar());
    notepad.add(editor());
    notepad.add(menubar());
    notepad.add(findBar());
    notepad.add(goToDialog());
    notepad.add(statusBar());
    notepad.add(fontDialog());
    notepad.run();
}