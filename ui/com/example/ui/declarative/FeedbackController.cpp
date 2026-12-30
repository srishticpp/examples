// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: FeedbackController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's feedback pages' controller.
 */

#include "com/example/ui/declarative/FeedbackController.hpp"
#include "com/example/ui/declarative/FeedbackPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Badge.hpp"
#include "com/srishticpp/ui/control/Banner.hpp"
#include "com/srishticpp/ui/control/LcdNumber.hpp"
#include "com/srishticpp/ui/control/ProgressBar.hpp"
#include "com/srishticpp/ui/control/Toast.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::Badge;
using com::srishticpp::ui::control::BadgeKind;
using com::srishticpp::ui::control::Banner;
using com::srishticpp::ui::control::LcdNumber;
using com::srishticpp::ui::control::ProgressBar;
using com::srishticpp::ui::control::Toast;

namespace {
constexpr sdouble INITIAL_PROGRESS = 40.0_sd;
constexpr sdouble INITIAL_COUNT    = 26.0_sd;

/// Every toast at or under @p root, in tree order.
void collectToasts(const SafePointer<Component>& root, DynamicArray<SafePointer<Toast> >& out) {
   SafePointer<Toast>           toast     = Class::tryCast<Toast>(root);
   const SafePointer<Container> container = Class::tryCast<Container>(root);

   if (toast) {
      out.add(toast);
   }
   if (container) {
      for (const SafePointer<Component>& child : container->children()) {
         collectToasts(child, out);
      }
   }
}
} // namespace

struct FeedbackController::Data {
   Property<sdouble> dProgress { INITIAL_PROGRESS };
   Property<sdouble> dCount { INITIAL_COUNT };
   Property<sbool>   dBusy { true };
};

FeedbackController::FeedbackController()
   : PlaygroundBench(FeedbackPage::styleSheet()), mData(SafePointer<Data>::create()) {
}

Property<sdouble> FeedbackController::progressProperty() {
   return(mData->dProgress);
}

Property<sdouble> FeedbackController::countProperty() {
   return(mData->dCount);
}

Property<sbool> FeedbackController::busyProperty() {
   return(mData->dBusy);
}

void FeedbackController::changeValues() {
   Data& data = mData.get();

   data.dProgress.set(data.dProgress.get() >= 100.0_sd ? 0.0_sd : data.dProgress.get() + 15.0_sd);
   data.dCount.set(data.dCount.get() + 1.0_sd);
   data.dBusy.set(!data.dBusy.get());
   append(String::format("Values changed from code: progress {}, count {}, busy {}"_s, data.dProgress.get(),
                         data.dCount.get(), data.dBusy.get()));
}

void FeedbackController::showToasts() {
   const SafePointer<Component> matrix = SafePointer<Component>(this->matrix());
   Window window = Application::windowContaining(matrix);
   DynamicArray<SafePointer<Toast> > toasts;
   sint shown = 0_si;

   collectToasts(matrix, toasts);
   for (sint i = 0_si; i < toasts.size(); ++i) {
      SafePointer<Toast> toast = toasts[i];

      if (!toast->isShowing() && !toast->isVisibleHeld()) {
         toast->show(window);
         ++shown;
      }
   }
   append(String::format("Toasts shown again: {}"_s, shown));
}

void FeedbackController::record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) {
   // A control bound to a source is put back by putting the source back; the rest are put back one by one: a
   // dismissed banner or toast shown again, a bar and a display their values. A toast made visible again stands from
   // when it is next drawn, as one shown with show(window) does.
   SafePointer<ProgressBar> bar    = Class::tryCast<ProgressBar>(component);
   SafePointer<LcdNumber>   lcd    = Class::tryCast<LcdNumber>(component);
   SafePointer<Banner>      banner = Class::tryCast<Banner>(component);
   SafePointer<Badge>       badge  = Class::tryCast<Badge>(component);
   SafePointer<Toast>       toast  = Class::tryCast<Toast>(component);

   if (bar && !bar->valueProperty().isBound()) {
      const sdouble value = bar->value();

      out.add(Function<void()>([bar, value]() mutable {
            bar->setValue(value);
         }));
   } else if (lcd && !lcd->valueProperty().isBound()) {
      const String shown = lcd->text();

      out.add(Function<void()>([lcd, shown]() mutable {
            lcd->setText(shown);
         }));
   } else if (banner && !banner->isVisibleHeld()) {
      const sbool shown = banner->isVisible();

      out.add(Function<void()>([banner, shown]() mutable {
            banner->setVisible(shown);
         }));
   } else if (toast && !toast->isVisibleHeld()) {
      const sbool shown = toast->isVisible();

      out.add(Function<void()>([toast, shown]() mutable {
            toast->setVisible(shown);
         }));
   } else if (badge) {
      const String    text = badge->text();
      const BadgeKind kind = badge->kind();

      out.add(Function<void()>([badge, text, kind]() mutable {
            badge->setStatus(text, kind);
         }));
   }
}

void FeedbackController::resetValues() {
   mData->dProgress.set(INITIAL_PROGRESS);
   mData->dCount.set(INITIAL_COUNT);
   mData->dBusy.set(true);
}
} // namespace com::example::ui::declarative
