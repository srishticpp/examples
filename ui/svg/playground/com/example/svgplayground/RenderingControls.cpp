// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/RenderingControls.hpp"

#include "com/example/svgplayground/ZoomScale.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/Card.hpp"
#include "com/srishticpp/ui/control/CheckBox.hpp"
#include "com/srishticpp/ui/control/ComboBox.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/Slider.hpp"
#include "com/srishticpp/ui/control/StringListModel.hpp"
#include "com/srishticpp/ui/event/Event.hpp"
#include "com/srishticpp/ui/event/EventType.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/layout/Row.hpp"

namespace com::example::svgplayground {
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::Card;
using com::srishticpp::ui::control::CheckBox;
using com::srishticpp::ui::control::ComboBox;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::ListModel;
using com::srishticpp::ui::control::Slider;
using com::srishticpp::ui::control::StringListModel;
using com::srishticpp::ui::event::Event;
using com::srishticpp::ui::event::EventType;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::layout::LayoutParameters;
using com::srishticpp::ui::layout::Row;

struct RenderingControls::Data {
   SafePointer<Card>              dCard;
   SafePointer<Slider>            dZoom;
   SafePointer<Label>             dZoomText;
   SafePointer<ComboBox<String> > dSizing;
   SafePointer<ComboBox<String> > dResolution;
   SafePointer<CheckBox>          dBounds;
   Function<void(sdouble)>        dOnZoom;
   Function<void(Sizing)>         dOnSizing;
   Function<void(sdouble)>        dOnResolution;
   Function<void(sbool)>          dOnShowBounds;
   /// The sizing last told to the window: a selection made from code fires no event.
   Sizing                         dReported = Sizing::FIT;
};

namespace {
/// Where `Sizing::ZOOM` sits in the sizing list.
const sint ZOOM_ROW = 3_si;

/// The sizing each row of the sizing list stands for, in its order.
Sizing sizingAt(sint index) {
   switch (index) {
   case 1:
      return(Sizing::FILL);

   case 2:
      return(Sizing::STRETCH);

   case 3:
      return(Sizing::ZOOM);

   default:
      return(Sizing::FIT);
   }
}

/// The zoom's figure, and whether it is applied: kept, not lost, under another sizing.
void showZoom(SafePointer<Slider> slider, SafePointer<ComboBox<String> > sizing, SafePointer<Label> text) {
   const sint  percent = static_cast<sint>(Math::round(ZoomScale::zoomAt(slider->value()) * 100.0_sd));
   const sbool applied = sizingAt(sizing->selectedIndex()) == Sizing::ZOOM;

   text->setText(applied ? String::format("{}%"_s, percent) :
                 String::format("{}% · not applied"_s, percent));
   text->setSecondary(!applied);
}

/// A control with its caption above it, the pair taking an equal share of the row.
SafePointer<Component> captioned(const String& caption, SafePointer<Component> control) {
   SafePointer<Column> column = SafePointer<Column>::create(4.0_sd);
   SafePointer<Label>  label  = SafePointer<Label>::create(caption);

   label->setSecondary(true);
   column->addChild(SafePointer<Component>(label));
   column->addChild(control);
   column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   return(SafePointer<Component>(column));
}

/// The resolutions offered, named by the pixels each makes of a document of @p content size.
Array<String> resolutionNames(Size content) {
   const Array<sdouble> multiples = RenderingControls::resolutions();
   DynamicArray<String> names(multiples.length());

   for (sint i = 0_si; i < multiples.length(); ++i) {
      // Rounded up, as the rasterizer rounds a fractional size to whole pixels.
      names.add(String::format("{}\u00d7 \u00b7 {:.0f} \u00d7 {:.0f}"_s, static_cast<sint>(multiples[i]),
                               Math::ceil(content.width() * multiples[i]),
                               Math::ceil(content.height() * multiples[i])));
   }
   return(names.releaseAsArray());
}

SafePointer<ComboBox<String> > choice(const Array<String>& items) {
   SafePointer<ComboBox<String> > combo = SafePointer<ComboBox<String> >::create(
      SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(items)));

   combo->selectIndex(0_si);
   return(combo);
}
} // namespace

Array<sdouble> RenderingControls::resolutions() {
   return(Array<sdouble>::of(1.0_sd, 2.0_sd, 4.0_sd, 8.0_sd));
}

RenderingControls::RenderingControls(Size content, sdouble zoom) : mData(SafePointer<Data>::create()) {
   const WeakPointer<Data> weak(mData);

   mData->dZoom       = SafePointer<Slider>::create(ZoomScale::LEAST, ZoomScale::MOST, ZoomScale::positionOf(zoom));
   mData->dZoomText   = SafePointer<Label>::create(String::EMPTY);
   mData->dSizing     = choice(Array<String>::of("Fit"_s, "Fill"_s, "Stretch"_s, "Zoom"_s));
   mData->dResolution = choice(resolutionNames(content));
   mData->dBounds     = SafePointer<CheckBox>::create("Show bounds"_s);
   showZoom(mData->dZoom, mData->dSizing, mData->dZoomText);

   // Named for where it goes: it also turns the zoom on.
   SafePointer<Button> reset = SafePointer<Button>::create("100%"_s);

   (void)mData->dZoom->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                           [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data) {
            return;
         }
         if (!data->dOnZoom.isNull()) {
            data->dOnZoom.apply(ZoomScale::zoomAt(data->dZoom->value()));
         }
         // The zoom is what the zoom sizing shows: moving the slider asks for it.
         data->dSizing->selectIndex(ZOOM_ROW);
         report(data);
      }));
   (void)reset->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data) {
            return;
         }
         // Back to the document's own size, shown: already there, the slider
         // reports no change, so the sizing is asked for here as well.
         data->dZoom->setValue(ZoomScale::positionOf(1.0_sd));
         data->dSizing->selectIndex(ZOOM_ROW);
         report(data);
      }));
   (void)mData->dSizing->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                             [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (data) {
            report(data);
         }
      }));
   (void)mData->dResolution->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                                 [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (data && !data->dOnResolution.isNull()) {
            const sint chosen = Math::max(0_si, data->dResolution->selectedIndex());

            data->dOnResolution.apply(resolutions()[chosen]);
         }
      }));
   (void)mData->dBounds->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                             [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (data && !data->dOnShowBounds.isNull()) {
            data->dOnShowBounds.apply(data->dBounds->isSelected());
         }
      }));

   // The two choices side by side, each under its caption.
   SafePointer<Row> choices = SafePointer<Row>::create(16.0_sd);

   choices->addChild(captioned("Sizing mode"_s, SafePointer<Component>(mData->dSizing)));
   choices->addChild(captioned("Bitmap resolution"_s, SafePointer<Component>(mData->dResolution)));

   // "Zoom", then its figure and the way back to 100% at the far end.
   typedef LayoutParameters::Alignment Along;
   SafePointer<Label> zoomLabel = SafePointer<Label>::create("Zoom"_s);

   zoomLabel->setLayoutParameters(zoomLabel->layoutParameters().withGrow(1.0_sd)
                                  .withAlignment(Along::START, Along::CENTER));
   mData->dZoomText->setLayoutParameters(mData->dZoomText->layoutParameters()
                                         .withAlignment(Along::END, Along::CENTER));
   SafePointer<Row> zoomHeader = SafePointer<Row>::create(10.0_sd);

   zoomHeader->addChild(SafePointer<Component>(zoomLabel));
   zoomHeader->addChild(SafePointer<Component>(mData->dZoomText));
   zoomHeader->addChild(SafePointer<Component>(reset));

   // The slider and its marks, one under the other, as wide as each other.
   SafePointer<Column> zoomColumn = SafePointer<Column>::create(2.0_sd);

   zoomColumn->addChild(SafePointer<Component>(mData->dZoom));
   zoomColumn->addChild(SafePointer<Component>(SafePointer<ZoomScale>::create()));

   mData->dCard = SafePointer<Card>::create("Rendering controls"_s);
   mData->dCard->body()->addChild(SafePointer<Component>(choices));
   mData->dCard->body()->addChild(SafePointer<Component>(zoomHeader));
   mData->dCard->body()->addChild(SafePointer<Component>(zoomColumn));
   mData->dCard->body()->addChild(SafePointer<Component>(mData->dBounds));
   // Laid out in a row, it shares the width with its neighbour.
   setLayoutParameters(layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
}

void RenderingControls::report(SafePointer<Data> data) {
   const Sizing sizing = sizingAt(data->dSizing->selectedIndex());

   showZoom(data->dZoom, data->dSizing, data->dZoomText);
   // Told once a change, whichever way it came: the user's pick fires an
   // event, and a pick made here does not.
   if (sizing != data->dReported) {
      data->dReported = sizing;
      if (!data->dOnSizing.isNull()) {
         data->dOnSizing.apply(sizing);
      }
   }
}

RenderingControls::RenderingControls(snull) : Container(null), mData(null) {
}

RenderingControls::~RenderingControls() = default;

void RenderingControls::setContentSize(Size value) {
   // The same multiple, named for the new document's pixels.
   const sint chosen = Math::max(0_si, mData->dResolution->selectedIndex());

   mData->dResolution->setModel(SafePointer<ListModel<String> >(
                                   SafePointer<StringListModel>::create(resolutionNames(value))));
   mData->dResolution->selectIndex(chosen);
}

void RenderingControls::selectResolution(sdouble multiple) {
   const Array<sdouble> multiples = resolutions();

   for (sint i = 0_si; i < multiples.length(); ++i) {
      if (multiples[i] == multiple) {
         mData->dResolution->selectIndex(i);
         return;
      }
   }
}

sdouble RenderingControls::resolution() const {
   return(resolutions()[Math::max(0_si, mData->dResolution->selectedIndex())]);
}

void RenderingControls::onZoom(Function<void(sdouble)> listener) {
   mData->dOnZoom = listener;
}

void RenderingControls::onSizing(Function<void(Sizing)> listener) {
   mData->dOnSizing = listener;
}

void RenderingControls::onResolution(Function<void(sdouble)> listener) {
   mData->dOnResolution = listener;
}

void RenderingControls::onShowBounds(Function<void(sbool)> listener) {
   mData->dOnShowBounds = listener;
}

sbool RenderingControls::isNull() const {
   return(!mData || Container::isNull());
}

Size RenderingControls::onMeasure(Constraints constraints) {
   attach();
   const Size wanted = mData->dCard->measure(constraints);

   // No width of its own: in a row it takes an equal share with its neighbour.
   return(constraints.constrain(Size(0.0_sd, wanted.height())));
}

void RenderingControls::onArrange(Rectangle localBounds) {
   attach();
   mData->dCard->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void RenderingControls::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dCard));
   }
}
} // namespace com::example::svgplayground
