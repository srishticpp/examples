// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the containers that decide where everything goes.
//
// A layout computes positions from constraints, so a window resizes without
// the application recomputing a single coordinate. Every container the
// framework has is here, each in its own panel, with the layout parameter that
// makes it interesting: grow, alignment, margin, dock, grid cell, and split
// weight.
//
// Drag the window wider and taller: every panel answers differently, which is
// the whole point of having more than one of them.
#include "com/example/ui/layout/LayoutsSized.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::layout {

/** @brief Shows every layout container side by side, each with the parameter that makes it interesting. */
class LayoutsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Layouts"_s);

      shell->setSubtitle("Every container, and the parameter that makes it "
                         "interesting"_s);

      SafePointer<Column> body = SafePointer<Column>::create(14.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));

      SafePointer<Row> top = SafePointer<Row>::create(14.0_sd);

      top->setLayoutParameters(top->layoutParameters().withGrow(1.0_sd));
      top->addChild(panel("Row and Column"_s,
                          "Grow shares what is left over: 1, 2, then 1 again"_s,
                          rowAndColumn()));
      top->addChild(panel("Alignment"_s,
                          "Where a child sits in the room it did not take"_s,
                          aligned()));
      top->addChild(panel("WrapLayout"_s,
                          "Runs on to the next line when the room runs out"_s,
                          wrapped()));
      body->addChild(SafePointer<Component>(top));

      SafePointer<Row> middle = SafePointer<Row>::create(14.0_sd);

      middle->setLayoutParameters(middle->layoutParameters().withGrow(1.0_sd));
      middle->addChild(panel("Grid"_s, "Cells, spans, and the gaps between"_s,
                             gridded()));
      middle->addChild(panel("BorderLayout"_s,
                             "Four edges and whatever is left in the middle"_s,
                             bordered()));
      middle->addChild(panel("Stack"_s, "One on top of another, all the way"_s,
                             stacked()));
      body->addChild(SafePointer<Component>(middle));

      SafePointer<Row> bottom = SafePointer<Row>::create(14.0_sd);

      bottom->setLayoutParameters(bottom->layoutParameters().withGrow(1.0_sd));
      bottom->addChild(panel("SplitView"_s,
                             "Panes the reader resizes by dragging between them"_s,
                             sized(split(), 200.0_sd)));
      bottom->addChild(panel("ScrollView"_s,
                             "More than fits, and a bar that says so"_s,
                             sized(scrolled(), 200.0_sd)));
      body->addChild(SafePointer<Component>(bottom));
      // The page scrolls when the window is too short for the panels, which
      // is the honest answer: nothing here is squeezed into less than it
      // asked for. The margin sits on a column inside the scroller, because
      // a scroll view shows its content at the content's own size and does
      // not read the margin around it.
      SafePointer<Column> scrolledBody = SafePointer<Column>::create(0.0_sd);

      scrolledBody->addChild(SafePointer<Component>(body));

      SafePointer<ScrollView> page = SafePointer<ScrollView>::create(
         SafePointer<Component>(scrolledBody));

      page->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      page->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      shell->setContent(SafePointer<Component>(page));
      shell->setStatusText("Drag the window: every panel answers the new size "
                           "differently"_s);
      shell->setCentredBounds(1000.0_sd, 760.0_sd);
      shell->open();
   }

private:
   /** @brief A column of rows, with grow deciding who takes the extra. */
   static SafePointer<Component> rowAndColumn() {
      SafePointer<Column> column = SafePointer<Column>::create(6.0_sd);
      SafePointer<Row>    row    = SafePointer<Row>::create(6.0_sd);

      row->addChild(grown("grow 1"_s, 1.0_sd));
      row->addChild(grown("grow 2"_s, 2.0_sd));
      row->addChild(grown("grow 1"_s, 1.0_sd));
      row->setLayoutParameters(row->layoutParameters().withGrow(1.0_sd));
      column->addChild(SafePointer<Component>(row));
      column->addChild(block("no grow: its own height"_s));
      return(SafePointer<Component>(column));
   }

   /** @brief The same block, put in each corner and in the middle. */
   static SafePointer<Component> aligned() {
      SafePointer<Column> column = SafePointer<Column>::create(6.0_sd);
      const LayoutParameters::Alignment across[] = { LayoutParameters::Alignment::START,
                                                     LayoutParameters::Alignment::CENTER,
                                                     LayoutParameters::Alignment::END };
      const Array<String> names = Array<String>::of("START"_s, "CENTER"_s, "END"_s);

      for (sint i = 0_si; i < 3_si; ++i) {
         SafePointer<Component> made = block(names[i]);

         made->setLayoutParameters(made->layoutParameters()
                                   .withAlignment(across[i],
                                                  LayoutParameters::Alignment::CENTER));
         column->addChild(made);
      }
      return(SafePointer<Component>(column));
   }

   /** @brief Enough chips that the room runs out and the line wraps. */
   static SafePointer<Component> wrapped() {
      SafePointer<WrapLayout> wrap = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);

      const Array<String> words = Array<String>::of("one"_s, "two"_s, "three"_s, "four"_s, "five"_s,
                                                    "six"_s, "seven"_s, "eight"_s, "nine"_s, "ten"_s,
                                                    "eleven"_s, "twelve"_s);

      for (sint i = 0_si; i < 12_si; ++i) {
         wrap->addChild(SafePointer<Component>(SafePointer<Chip>::create(words[i])));
      }
      return(SafePointer<Component>(wrap));
   }

   /** @brief A grid, with one cell spanning two columns. */
   static SafePointer<Component> gridded() {
      SafePointer<Grid> grid = SafePointer<Grid>::create();

      grid->setSpacing(6.0_sd, 6.0_sd);
      for (sint row = 0_si; row < 2_si; ++row) {
         for (sint column = 0_si; column < 3_si; ++column) {
            SafePointer<Component> made = block(String::format("{},{}"_s, row, column));

            made->setLayoutParameters(made->layoutParameters().atGrid(row, column));
            grid->addChild(made);
         }
      }
      SafePointer<Component> wide = block("one cell, three columns"_s);

      wide->setLayoutParameters(wide->layoutParameters().atGrid(2_si, 0_si, 1_si, 3_si));
      grid->addChild(wide);
      return(SafePointer<Component>(grid));
   }

   /** @brief The four edges and the middle. */
   static SafePointer<Component> bordered() {
      SafePointer<BorderLayout> border = SafePointer<BorderLayout>::create();

      border->addChild(block("TOP"_s), LayoutParameters::Dock::TOP);
      border->addChild(block("LEFT"_s), LayoutParameters::Dock::LEFT);
      border->addChild(block("RIGHT"_s), LayoutParameters::Dock::RIGHT);
      border->addChild(block("BOTTOM"_s), LayoutParameters::Dock::BOTTOM);
      border->addChild(block("CENTER"_s), LayoutParameters::Dock::CENTER);
      return(SafePointer<Component>(border));
   }

   /** @brief Three blocks in the same place, each smaller than the last. */
   static SafePointer<Component> stacked() {
      SafePointer<Stack> stack = SafePointer<Stack>::create();

      stack->addChild(block("under"_s));

      SafePointer<Component> middle = block("over"_s);

      middle->setLayoutParameters(middle->layoutParameters().withMargin(Insets(18.0_sd)));
      stack->addChild(middle);

      SafePointer<Component> top = block("on top"_s);

      top->setLayoutParameters(top->layoutParameters().withMargin(Insets(36.0_sd)));
      stack->addChild(top);
      return(SafePointer<Component>(stack));
   }

   /** @brief Two panes and a divider the reader can drag. */
   static SafePointer<Component> split() {
      SafePointer<SplitView> view = SafePointer<SplitView>::create(Orientation::HORIZONTAL);

      // The weight is the pane's, given as it is added: two panes, and the
      // second takes twice what the first does until the reader drags between
      // them.
      view->addPane(block("weight 1"_s), 1.0_sd);
      view->addPane(block("weight 2"_s), 2.0_sd);
      return(SafePointer<Component>(view));
   }

   /** @brief More rows than the panel can show, and the bar that says so. */
   static SafePointer<Component> scrolled() {
      SafePointer<Column> column = SafePointer<Column>::create(6.0_sd);

      for (sint i = 1_si; i <= 8_si; ++i) {
         column->addChild(block("row "_s + String::valueOf(i)));
      }
      SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(
         SafePointer<Component>(column));

      scroller->setHorizontalPolicy(ScrollBarPolicy::NEVER);
      scroller->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      return(SafePointer<Component>(scroller));
   }

   /** @brief A block of colour with a word on it, so a layout's work is visible. */
   static SafePointer<Component> block(const String& text) {
      SafePointer<Card>  card  = SafePointer<Card>::create();
      SafePointer<Label> label = SafePointer<Label>::create(text);

      // A card's content goes in its body: the card itself owns the padding, the
      // heading and the badge around it.
      card->body()->addChild(SafePointer<Component>(label));
      return(SafePointer<Component>(card));
   }

   static SafePointer<Component> grown(const String& text, sdouble grow) {
      SafePointer<Component> made = block(text);

      made->setLayoutParameters(made->layoutParameters().withGrow(grow));
      return(made);
   }

   static SafePointer<Component> sized(SafePointer<Component> content, sdouble height) {
      return(SafePointer<Component>(SafePointer<LayoutsSized>::create(content, height)));
   }

   static SafePointer<Label> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setHeading(true);
      return(label);
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief One panel: a heading, a line about it, and the container itself. */
   static SafePointer<Component> panel(const String& title, const String& says,
                                       SafePointer<Component> content) {
      SafePointer<Column> column = SafePointer<Column>::create(6.0_sd);

      column->addChild(SafePointer<Component>(heading(title)));
      column->addChild(SafePointer<Component>(note(says)));
      // Each panel takes the height its container asks for. The page scrolls
      // rather than squeezing them: a container given less than it wants is not
      // re-laid out, it is cut off, and half a card says nothing about layout.
      column->addChild(content);
      column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd));
      return(SafePointer<Component>(column));
   }
};
} // namespace com::example::ui::layout

SRISHTI_UI_MAIN(com::example::ui::layout::LayoutsDemo)
