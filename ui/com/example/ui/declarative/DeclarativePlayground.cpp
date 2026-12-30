// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DeclarativePlayground.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground: every markup tag in every state of its matrix, a page for each batch of
 *              components. `--page <name>` chooses the page (README.md beside this file lists each one's tags):
 *              buttons (the default) the button family; layouts the layouts; inputs the text and numeric inputs;
 *              dates the date and time pickers; calendars the calendars; containers the split views, panels,
 *              accordions and group boxes; surfaces the cards, drawers, scroll views, selection scopes, status bars
 *              and resize handles; feedback the avatars, badges, progress bars, displays, spinners and skeletons;
 *              notices the banners, toasts and empty states; navigation the breadcrumbs, pagers, page indicators
 *              and navigation rails; tabs the tab views and swipe views; windows the dialogs, pop-ups, toasts,
 *              workspaces and a plain window; menus the menus, commands, tool bars, palette and find bar; lists the
 *              lists, combo boxes, segments, check trees and completers; data the tables, trees, column views and
 *              undo history; documents the code, log, HTML, Markdown, diff, formula, SVG, web, PDF and browser
 *              views; charts the charts; axes the chart axes and series; slots the images, effects, rich tooltips,
 *              a custom cursor, toggle buttons and the PDF editor; media the video, camera, Lottie, particle,
 *              graphics, 3D, map, diagram and keyboard views; and richtext the rich text editor, its toolbar and
 *              outline, and the ready-made field.
 */

// Each page also holds its registrations and its window's minimum size, which the regression tests open too.
#include "com/example/ui/declarative/ButtonFamilyPage.hpp"
#include "com/example/ui/declarative/ChartAxesPage.hpp"
#include "com/example/ui/declarative/ChartsPage.hpp"
#include "com/example/ui/declarative/ContainersPage.hpp"
#include "com/example/ui/declarative/DataPage.hpp"
#include "com/example/ui/declarative/DatesPage.hpp"
#include "com/example/ui/declarative/DocumentsPage.hpp"
#include "com/example/ui/declarative/FeedbackPage.hpp"
#include "com/example/ui/declarative/InputsPage.hpp"
#include "com/example/ui/declarative/LayoutsPage.hpp"
#include "com/example/ui/declarative/ListsPage.hpp"
#include "com/example/ui/declarative/MediaPage.hpp"
#include "com/example/ui/declarative/MenusPage.hpp"
#include "com/example/ui/declarative/NavigationPage.hpp"
#include "com/example/ui/declarative/SlotsPage.hpp"
#include "com/example/ui/declarative/WindowsPage.hpp"
#include "com/example/ui/declarative/RichTextPage.hpp"
#include "com/srishticpp/lang/StaticObject.hpp"
#include "com/srishticpp/ui/UiMain.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;

namespace com::example::ui::declarative {

/// Loads the page the arguments name and opens its window.
class DeclarativePlayground {
public:
   static void main(const Array<String>& args) {
      if (pageOf(args).equals("slots"_s)) {
         SlotsPage::prepareApplication();
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& slots = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(SlotsPage::document(), "views/slots.xml"_s, SlotsPage::options()));

         SlotsPage::open(slots);
         return;
      }
      if (pageOf(args).equals("axes"_s)) {
         ChartAxesPage::prepareApplication();
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& axes = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(ChartAxesPage::document(), "views/axes.xml"_s, MarkupLoadOptions()));

         ChartAxesPage::open(axes);
         return;
      }
      if (pageOf(args).equals("charts"_s)) {
         ChartsPage::prepareApplication();
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& charts = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(ChartsPage::document(), "views/charts.xml"_s, MarkupLoadOptions()));

         ChartsPage::open(charts);
         return;
      }
      if (pageOf(args).equals("media"_s)) {
         MediaPage::prepareApplication();
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& media = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(MediaPage::document(), "views/media.xml"_s, MediaPage::options()));

         MediaPage::open(media);
         return;
      }
      if (pageOf(args).equals("documents"_s)) {
         DocumentsPage::prepareApplication();
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& documents = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(DocumentsPage::document(), "views/documents.xml"_s, DocumentsPage::options()));

         DocumentsPage::open(documents);
         return;
      }
      if (pageOf(args).equals("data"_s)) {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& data = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(DataPage::document(), "views/data.xml"_s, MarkupLoadOptions()));

         DataPage::open(data);
         return;
      }
      if (pageOf(args).equals("lists"_s)) {
         ListsPage::registerTypes();
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& lists = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(ListsPage::document(), "views/lists.xml"_s, MarkupLoadOptions()));

         ListsPage::open(lists);
         return;
      }
      if (pageOf(args).equals("menus"_s)) {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& menus = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(MenusPage::document(), "views/menus.xml"_s, MarkupLoadOptions()));

         MenusPage::open(menus);
         return;
      }
      if (pageOf(args).equals("windows"_s)) {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& windows = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(WindowsPage::document(), "views/windows.xml"_s, MarkupLoadOptions()));

         WindowsPage::open(windows);
         return;
      }
      if (pageOf(args).equals("navigation"_s) || pageOf(args).equals("tabs"_s)) {
         const sbool first = pageOf(args).equals("navigation"_s);
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& navigation = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(first ? NavigationPage::document() : NavigationPage::tabsDocument(),
                                        first ? "views/navigation.xml"_s : "views/tabs.xml"_s,
                                        MarkupLoadOptions()));

         NavigationPage::open(navigation);
         return;
      }
      if (pageOf(args).equals("feedback"_s) || pageOf(args).equals("notices"_s)) {
         const sbool status = pageOf(args).equals("feedback"_s);
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& feedback = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(status ? FeedbackPage::document() : FeedbackPage::noticesDocument(),
                                        status ? "views/feedback.xml"_s : "views/notices.xml"_s,
                                        MarkupLoadOptions()));

         FeedbackPage::open(feedback);
         return;
      }
      if (pageOf(args).equals("containers"_s) || pageOf(args).equals("surfaces"_s)) {
         const sbool first = pageOf(args).equals("containers"_s);
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& containers = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(first ? ContainersPage::document() : ContainersPage::surfacesDocument(),
                                        first ? "views/containers.xml"_s : "views/surfaces.xml"_s,
                                        MarkupLoadOptions()));

         ContainersPage::open(containers);
         return;
      }
      if (pageOf(args).equals("calendars"_s)) {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& calendars = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(DatesPage::calendarDocument(), "views/calendars.xml"_s,
                                        MarkupLoadOptions()));

         DatesPage::open(calendars);
         return;
      }
      if (pageOf(args).equals("dates"_s)) {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& dates = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(DatesPage::document(), "views/dates.xml"_s, MarkupLoadOptions()));

         DatesPage::open(dates);
         return;
      }
      if (pageOf(args).equals("inputs"_s)) {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& inputs = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(InputsPage::document(), "views/inputs.xml"_s, MarkupLoadOptions()));

         InputsPage::open(inputs);
         return;
      }
      if (pageOf(args).equals("layouts"_s)) {
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& layouts = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(LayoutsPage::document(), "views/layouts.xml"_s, MarkupLoadOptions()));

         LayoutsPage::open(layouts);
         return;
      }
      if (pageOf(args).equals("richtext"_s)) {
         RichTextPage::prepareApplication();
         // Kept for the life of the program: the window works only while its LoadedUi lives.
         static LoadedUi& richText = StaticObject<LoadedUi>::of(
            MarkupLoader().loadDocument(RichTextPage::document(), "views/richtext.xml"_s, RichTextPage::options()));

         RichTextPage::open(richText);
         return;
      }
      static LoadedUi& buttons = StaticObject<LoadedUi>::of(
         MarkupLoader().loadDocument(ButtonFamilyPage::document(), "views/button-family.xml"_s, MarkupLoadOptions()));

      ButtonFamilyPage::open(buttons);
   }

private:
   /// The value after `--page`, or `buttons` when there is none.
   static String pageOf(const Array<String>& args) {
      for (sint i = 0_si; i + 1_si < args.length(); ++i) {
         if (args[i].equals("--page"_s)) {
            return(args[i + 1_si]);
         }
      }
      return("buttons"_s);
   }
};
} // namespace com::example::ui::declarative

SRISHTI_UI_MAIN(com::example::ui::declarative::DeclarativePlayground)
