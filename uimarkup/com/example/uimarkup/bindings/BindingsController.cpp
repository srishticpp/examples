// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: BindingsController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the markup bindings playground.
 */
#include "com/example/uimarkup/bindings/BindingsController.hpp"

#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"

namespace com::example::uimarkup::bindings {
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;

namespace {
/// The log keeps the newest lines; the oldest is removed when another arrives.
constexpr sint LOG_LINES = 10_si;
} // namespace

struct BindingsController::Data {
   Property<String>                 dName { "Ada"_s };
   Property<sdouble>                dVolume { 0.4_sd };
   Property<sbool>                  dCanSave { false };
   Property<sbool>                  dShowDetails { true };
   Property<String>                 dStatus { "Set only by the controller: typing here changes nothing"_s };
   Property<SafePointer<Customer> > dCustomer { SafePointer<Customer>(null) };
   SafePointer<Customer>            dFirst { SafePointer<Customer>::create("Lin Wu"_s) };
   SafePointer<Customer>            dSecond { SafePointer<Customer>::create("Mae Li"_s) };
   SafePointer<Column>              dLog { null };
   SafePointer<Label>               dGreeting { null };
   SafePointer<Label>               dNameLabel { null };
   /// Where the name label was when it was taken out, so it goes back to its place.
   WeakPointer<Container>           dNameLabelHome;
   sint                             dNameLabelIndex { 0_si };
   sint                             dEvents { 0_si };

   void append(const String& line) {
      if (dLog.isNull()) {
         return;
      }
      ++dEvents;
      if (dLog->childCount() >= LOG_LINES) {
         (void)dLog->removeChild(dLog->children()[0_si]);
      }
      dLog->addChild(SafePointer<Component>(SafePointer<Label>::create(String::format("{}. {}"_s, dEvents, line))));
   }
};

BindingsController::BindingsController() : mData(SafePointer<Data>::create()) {
   mData->dCustomer.set(mData->dFirst);
   observeChanges();
}

Property<String> BindingsController::nameProperty() {
   return(mData->dName);
}

Property<sdouble> BindingsController::volumeProperty() {
   return(mData->dVolume);
}

Property<sbool> BindingsController::canSaveProperty() {
   return(mData->dCanSave);
}

Property<sbool> BindingsController::showDetailsProperty() {
   return(mData->dShowDetails);
}

ReadOnlyProperty<String> BindingsController::statusProperty() {
   return(mData->dStatus.asReadOnly());
}

Property<SafePointer<Customer> > BindingsController::customerProperty() {
   return(mData->dCustomer);
}

SafePointer<Column> BindingsController::log() const {
   return(mData->dLog);
}

void BindingsController::setLog(SafePointer<Column> log) {
   mData->dLog = log;
}

SafePointer<Label> BindingsController::greeting() const {
   return(mData->dGreeting);
}

void BindingsController::setGreeting(SafePointer<Label> greeting) {
   mData->dGreeting = greeting;
}

SafePointer<Label> BindingsController::nameLabel() const {
   return(mData->dNameLabel);
}

void BindingsController::setNameLabel(SafePointer<Label> label) {
   mData->dNameLabel = label;
}

void BindingsController::takeOutNameLabel() {
   Data& data = mData.get();
   SafePointer<Container> owner = data.dNameLabel->parent();         // not const: it is changed

   if (!owner) {
      append("The name label is already out of the window"_s);
      return;
   }
   for (sint index = 0_si; index < owner->childCount(); ++index) {
      if (owner->childAt(index).getPointer() == data.dNameLabel.getPointer()) {
         data.dNameLabelIndex = index;
      }
   }
   data.dNameLabelHome = WeakPointer<Container>(owner);
   (void)owner->removeChild(SafePointer<Component>(data.dNameLabel));
   // Out of the UI the label is unbound: this write is accepted, and the name no longer reaches it.
   data.dNameLabel->setText("Written while out of the window"_s);
   append("Name label taken out: unbound, a C++ write accepted"_s);
}

void BindingsController::putBackNameLabel() {
   Data& data = mData.get();
   SafePointer<Container> home = data.dNameLabelHome.lock();         // not const: it is changed

   if (data.dNameLabel->parent() || !home) {
      append("The name label is already in the window"_s);
      return;
   }
   home->addChild(data.dNameLabelIndex, SafePointer<Component>(data.dNameLabel));
   append(String::format("Name label put back: bound again, showing \"{}\""_s, data.dNameLabel->text()));
}

void BindingsController::save() {
   append(String::format("Saved \"{}\""_s, mData->dName.get()));
}

void BindingsController::nameFromCode() {
   mData->dName.set("Grace Hopper"_s);
}

void BindingsController::volumeFromCode() {
   mData->dVolume.set(0.75_sd);
}

void BindingsController::chooseFirstCustomer() {
   mData->dCustomer.set(mData->dFirst);
}

void BindingsController::chooseSecondCustomer() {
   mData->dCustomer.set(mData->dSecond);
}

void BindingsController::chooseNoCustomer() {
   mData->dCustomer.set(SafePointer<Customer>(null));
}

void BindingsController::writeBoundLabel() {
   try {
      mData->dGreeting->setText("Written from C++"_s);
      append("The bound label took a C++ write"_s);
   } catch (const IllegalStateException&) {
      // The refusal is the binding's: the label's text belongs to its source until it is unbound.
      append("C++ setText refused: the label is bound"_s);
   }
}

void BindingsController::reset() {
   Data& data = mData.get();

   data.dName.set("Ada"_s);
   data.dVolume.set(0.4_sd);
   data.dCanSave.set(false);
   data.dShowDetails.set(true);
   data.dFirst->nameProperty().set("Lin Wu"_s);
   data.dSecond->nameProperty().set("Mae Li"_s);
   data.dCustomer.set(data.dFirst);
   putBackNameLabel();
   for (const SafePointer<Component>& line : data.dLog->children()) {
      (void)data.dLog->removeChild(line);
   }
   data.dEvents = 0_si;
   append("Reset"_s);
}

void BindingsController::initialize(const LoadedUi& loaded) {
   append(String::format("Initialized, bindings made: \"{}\" ({} ids)"_s, mData->dName.get(),
                         loaded.ids().length()));
}

void BindingsController::append(const String& line) {
   mData->append(line);
}

void BindingsController::observeChanges() {
   // Each observer holds the controller's data weakly: a bound label holds its source property, which may outlive
   // the controller, and must not keep the data -- or a dangling this -- alive with it.
   const WeakPointer<Data> data(mData);

   (void)mData->dName.observe(Function<void(String)>([data](String value) mutable {
         SafePointer<Data> held = data.lock();

         if (!held.isNull()) {
            held->append(String::format("name is \"{}\""_s, value));
         }
      }));
   (void)mData->dVolume.observe(Function<void(sdouble)>([data](sdouble value) mutable {
         SafePointer<Data> held = data.lock();

         if (!held.isNull()) {
            held->append(String::format("volume is {:.2f}"_s, value));
         }
      }));
   (void)mData->dCanSave.observe(Function<void(sbool)>([data](sbool value) mutable {
         SafePointer<Data> held = data.lock();

         if (!held.isNull()) {
            held->append(value ? "canSave true: Save enabled"_s : "canSave false: Save disabled"_s);
         }
      }));
   (void)mData->dShowDetails.observe(Function<void(sbool)>([data](sbool value) mutable {
         SafePointer<Data> held = data.lock();

         if (!held.isNull()) {
            held->append(value ? "showDetails is true"_s : "showDetails is false"_s);
         }
      }));
   (void)mData->dCustomer.observe(Function<void(SafePointer<Customer>)>([data](SafePointer<Customer> value) mutable {
         SafePointer<Data> held = data.lock();

         if (!held.isNull()) {
            held->append(value.isNull() ? "customer is null: fields show nothing"_s
                                           : String::format("customer is \"{}\""_s, value->nameProperty().get()));
         }
      }));
}
} // namespace com::example::uimarkup::bindings
