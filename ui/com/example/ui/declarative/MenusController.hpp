// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MenusController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's menus page's controller.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_MENUSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_MENUSCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/CommandPalette.hpp"
#include "com/srishticpp/ui/control/FindBar.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::CommandPalette;
using com::srishticpp::ui::control::FindBar;
/// @endcond

/**
 * The menus page's controller: the handlers the page's commands run, the predicate that says whether Save may, the
 * palette it shows at its button, and the find bar it hides and shows again. The rest of the bar, the log and Reset are
 * the bench's.
 */
class MenusController : public PlaygroundBench {
public:
   MenusController();

   /// Injection point `palette`: the command palette the page defines.
   SafePointer<CommandPalette> palette() const;
   void setPalette(SafePointer<CommandPalette> value);

   /// Injection point `paletteButton`: where the palette is shown.
   SafePointer<Button> paletteButton() const;
   void setPaletteButton(SafePointer<Button> value);

   /// Injection point `find`: the find bar closeFind() hides and showFind() shows.
   SafePointer<FindBar> find() const;
   void setFind(SafePointer<FindBar> value);

   /// The commands' handlers: each logs what ran.
   void newDocument();
   void open();
   void save();
   void copy();
   void paste();

   /// Save's predicate, and the switch that flips it.
   sbool canSave();
   void toggleCanSave();

   /// Shows the palette below its button.
   void showPalette();

   /// The find bar's close handler, and the button that shows it again.
   void closeFind();
   void showFind();

protected:
   void resetValues() override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_MENUSCONTROLLER_HPP
