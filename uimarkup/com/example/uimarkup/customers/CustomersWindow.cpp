// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: CustomersWindow.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The customer management window's view.
 */
#include "com/example/uimarkup/customers/CustomersWindow.hpp"

#include "com/example/uimarkup/customers/Customer.hpp"
#include "com/example/uimarkup/customers/CustomersController.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Process.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/MenuBar.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/control/TableView.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/markup/MarkupBindings.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/markup/MarkupLoadOptions.hpp"
#include "com/srishticpp/ui/markup/MarkupRegistry.hpp"
#include "com/srishticpp/util/ResourceBundle.hpp"

namespace com::example::uimarkup::customers {
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::control::TableView;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::markup::MarkupBindings;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::markup::MarkupRegistry;
using com::srishticpp::util::ResourceBundle;

String CustomersWindow::documentName() {
   return("customers.xml"_s);
}

File CustomersWindow::resourceDirectory() {
   return(File(File(Process::currentExecutablePath()).getParentFile(), "customers"_s));
}

void CustomersWindow::registerTypes() {
   static const sbool registered = []() {
                                      // A view of an application's own class is a tag only once it is registered.
                                      (void)MarkupRegistry::registerComponent<TableView<Customer> >();
                                      // The status column's text: a converter, so the row shows the language's word.
                                      MarkupBindings::registerConverter<sbool, String>(
                                         "customerStatus"_s, Function<String(sbool)>([](sbool active) {
            return(UiStrings::of(active ? "customers.status.active"_s : "customers.status.inactive"_s));
         }));
                                      return(true);
                                   }();

   (void)registered;
}

void CustomersWindow::installStrings(const Opener& opener) {
   // The bundles are read through the same opener as the document: "strings.customers" names
   // strings/customers.properties, and Spanish strings/customers_es.properties.
   const SafePointer<ResourceBundle::Control> control = SafePointer<ResourceBundle::Control>::create(opener);

   UiStrings::setProvider(Function<SafePointer<ResourceBundle>(Locale)>([control](Locale wanted) {
         return(ResourceBundle::getBundle("strings.customers"_s, wanted, control));
      }));
   UiStrings::setLocale(Locale::ENGLISH());
}

LoadedUi CustomersWindow::load(const Opener& opener) {
   registerTypes();
   return(MarkupLoader(MarkupLoadOptions().withOpener(opener)).load(documentName()));
}

Size CustomersWindow::openingSize() {
   return(Size(1000.0_sd, 660.0_sd));
}

Size CustomersWindow::minimumSize() {
   return(Size(760.0_sd, 520.0_sd));
}

void CustomersWindow::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();
   const Size minimum = minimumSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
   Window          window = loaded.window();
   const Rectangle opened = window.bounds();

   window.setMinimumSize(Size(Math::min(minimum.width(), opened.width()), Math::min(minimum.height(),
                                                                                    opened.height())));
   // A menu bar binds its items' shortcuts on the window when a menu is first opened. Bind them once the window
   // exists, so Ctrl+N, Ctrl+Z and the rest work before the reader has ever opened a menu.
   if (!shell->menuBar().isNull()) {
      shell->menuBar()->installCommands(window);
   }
}
} // namespace com::example::uimarkup::customers
