// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/ProxiesPane.hpp"

#include "com/example/modelview/Places.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::modelview {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;

namespace {
/** A table over @p model under a caption saying what it is. */
SafePointer<Component> captioned(const String& caption, SafePointer<TableModel<String> > model,
                                 sdouble columnWidth = 0.0_sd) {
   SafePointer<TableView<String> > table = SafePointer<TableView<String> >::create(model);

   if (columnWidth > 0.0_sd) {
      // Columns of a width of their own, so a table that gains columns scrolls sideways rather than squeezing
      // every one until its text is cut. Given again whenever the model's columns change: the table makes its
      // columns anew then, and its own listener, added first, has made them by the time this one is told.
      const WeakPointer<TableView<String> > held(table);
      Function<void()> widen([held, columnWidth]() {   // not const: it is called here as well as kept
                             SafePointer<TableView<String> > shown = held.lock();

                             for (sint column = 0_si; shown && column < shown->columnCount(); ++column) {
                                shown->setColumnWidth(column, columnWidth);
                             }
               });

      widen.apply();
      (void)model->addModelListener(Function<void(TableModelEvent<String>)>([widen](TableModelEvent<String> change) {
               if (change.kind() == ModelChangeKind::STRUCTURE_CHANGED || change.kind() == ModelChangeKind::RESET) {
                  Function<void()> again = widen;

                  again.apply();
               }
            }));
   }
   SafePointer<Label>  label = SafePointer<Label>::create(caption);
   SafePointer<Column> block = SafePointer<Column>::create(4.0_sd);

   label->setSecondary(true);
   table->setLayoutParameters(table->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   block->addChild(SafePointer<Component>(label));
   block->addChild(SafePointer<Component>(table));
   block->setLayoutParameters(block->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd).withSplitWeight(1.0_sd));
   return(SafePointer<Component>(block));
}
} // namespace

SafePointer<Component> ProxiesPane::make(EventLog log) {
   SafePointer<Places> cities = SafePointer<Places>::create();
   SafePointer<Places> towns  = SafePointer<Places>::create();

   cities->add("Lisbon"_s, "Portugal"_s, "545 000"_s);
   cities->add("Kyoto"_s, "Japan"_s, "1 460 000"_s);
   cities->add("Nairobi"_s, "Kenya"_s, "4 400 000"_s);
   towns->add("Hay-on-Wye"_s, "Wales"_s, "1 900"_s);
   towns->add("Giethoorn"_s, "Netherlands"_s, "2 800"_s);
   const SafePointer<TableModel<String> >   source(cities);
   SafePointer<IdentityTableModel<String> > capitals = IdentityTableModel<String>::of(source);

   capitals->setValueMapper(Function<String(String, sint, sint)>([](String value, sint row, sint column) {
         (void)row;
         return(column == 0_si ? value.toUpperCase() : value);
      }));
   SafePointer<TransposeTableModel<String> > sideways = TransposeTableModel<String>::of(source);

   // Each column named by the place it shows, rather than numbered.
   sideways->setColumnNameProvider(Function<String(sint)>([cities](sint row) {
         return(row < cities->rowCount() ? cities->get(row, 0_si) : String::EMPTY);
      }));
   SafePointer<ConcatenateTableModel<String> > joined = ConcatenateTableModel<String>::of(
      Array<SafePointer<TableModel<String> > >::of(source, SafePointer<TableModel<String> >(towns)));

   (void)capitals->addModelListener(Function<void(TableModelEvent<String>)>(
                                       [log](TableModelEvent<String> change) mutable {
         log.note("Identity"_s, change.toString());
      }));
   (void)sideways->addModelListener(Function<void(TableModelEvent<String>)>(
                                       [log](TableModelEvent<String> change) mutable {
         log.note("Transpose"_s, change.toString());
      }));
   (void)joined->addModelListener(Function<void(TableModelEvent<String>)>(
                                     [log](TableModelEvent<String> change) mutable {
         log.note("Concatenate"_s, change.toString());
      }));

   SafePointer<Button> addCity    = SafePointer<Button>::create("Add city"_s);
   SafePointer<Button> addTown    = SafePointer<Button>::create("Add town"_s);
   SafePointer<Button> removeCity = SafePointer<Button>::create("Remove last city"_s);
   SafePointer<Button> rotate     = SafePointer<Button>::create("First city to the end"_s);

   (void)addCity->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                      [cities](SafePointer<Event>) mutable {
         static sint made = 0_si;

         ++made;
         cities->add(String::format("City {}"_s, made), "Nowhere"_s, String::format("{} 000"_s, made * 111_si));
      }));
   (void)addTown->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                      [towns](SafePointer<Event>) mutable {
         static sint made = 0_si;

         ++made;
         towns->add(String::format("Town {}"_s, made), "Nowhere"_s, String::format("{}00"_s, made * 7_si));
      }));
   (void)removeCity->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                         [cities](SafePointer<Event>) mutable {
         cities->removeLast();
      }));
   (void)rotate->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                     [cities](SafePointer<Event>) mutable {
         cities->rotate();
      }));
   SafePointer<WrapLayout> tools = SafePointer<WrapLayout>::create(8.0_sd, 6.0_sd);

   tools->addChild(SafePointer<Component>(addCity));
   tools->addChild(SafePointer<Component>(addTown));
   tools->addChild(SafePointer<Component>(removeCity));
   tools->addChild(SafePointer<Component>(rotate));
   tools->setLayoutParameters(tools->layoutParameters().withMargin(Insets(8.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   // Four equal quarters, split by weight: a table that gains a column must not take room from the one beside it.
   SafePointer<SplitLayout> upper = SafePointer<SplitLayout>::create(Orientation::HORIZONTAL, 10.0_sd);

   upper->addChild(captioned("The cities, as their model has them"_s, source));
   upper->addChild(captioned("Identity proxy: the names in capitals"_s, SafePointer<TableModel<String> >(capitals)));
   upper->setLayoutParameters(upper->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd).withSplitWeight(1.0_sd));
   SafePointer<SplitLayout> lower = SafePointer<SplitLayout>::create(Orientation::HORIZONTAL, 10.0_sd);

   lower->addChild(captioned("Transpose proxy: a city a column"_s, SafePointer<TableModel<String> >(sideways),
                             96.0_sd));
   lower->addChild(captioned("Concatenate proxy: the cities, then the towns"_s,
                             SafePointer<TableModel<String> >(joined)));
   lower->setLayoutParameters(lower->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd).withSplitWeight(1.0_sd));
   SafePointer<SplitLayout> quarters = SafePointer<SplitLayout>::create(Orientation::VERTICAL, 8.0_sd);

   quarters->addChild(SafePointer<Component>(upper));
   quarters->addChild(SafePointer<Component>(lower));
   quarters->setLayoutParameters(quarters->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);

   pane->addChild(SafePointer<Component>(tools));
   pane->addChild(SafePointer<Component>(quarters));
   return(SafePointer<Component>(pane));
}
} // namespace com::example::modelview
