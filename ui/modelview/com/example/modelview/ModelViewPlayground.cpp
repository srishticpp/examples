// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the Model/View Playground. One window, three tabs, each a view over a model that says what
// changed. List: a DefaultListModel of names behind a SortFilterListModel -- filter and sort, the selection
// staying on its people -- with icons and tooltips from item providers, rows carried by the pointer or by
// Primary+Alt and an arrow, and undo. Table: the staff in a TableView, the Team column drawn by an
// IconCellPainter and edited with a ChoiceCellEditor, Progress a bar and On site a tick, every cell typed
// into, rows carried, every edit and carry undone. Tree: the company's teams and people behind a
// FilterTreeModel, carried into another team as a drop validator allows, and undone. Beside them, every event
// the models fire, newest first. Run it with "table" or "tree" to open on that tab.
// Each class is a header and a source side by side in its package folder,
// com/example/modelview/, as a Java class is.
#include "com/example/modelview/PlaygroundWindow.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/UiMain.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::ui::Application;

namespace com::example::modelview {

/// The playground's entry point: opens its window.
class ModelViewPlayground {
public:
   static void main(const Array<String>& args) {
      PlaygroundWindow::open(args);
   }
};
} // namespace com::example::modelview

SRISHTI_UI_MAIN(com::example::modelview::ModelViewPlayground)
