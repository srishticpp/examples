// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/DocumentPanel.hpp"

#include "com/example/svgplayground/OutlineReport.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/Card.hpp"
#include "com/srishticpp/ui/control/CodeLanguage.hpp"
#include "com/srishticpp/ui/control/CodeView.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/ScrollView.hpp"
#include "com/srishticpp/ui/control/Tab.hpp"
#include "com/srishticpp/ui/control/TabView.hpp"
#include "com/srishticpp/ui/event/Event.hpp"
#include "com/srishticpp/ui/event/EventType.hpp"
#include "com/srishticpp/ui/geometry/Insets.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"

namespace com::example::svgplayground {
using com::srishticpp::ui::Component;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::Card;
using com::srishticpp::ui::control::CodeLanguage;
using com::srishticpp::ui::control::CodeView;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::ScrollView;
using com::srishticpp::ui::control::Tab;
using com::srishticpp::ui::control::TabView;
using com::srishticpp::ui::event::Event;
using com::srishticpp::ui::event::EventType;
using com::srishticpp::ui::geometry::Insets;
using com::srishticpp::ui::layout::Column;

struct DocumentPanel::Data {
   /// An untitled card, as the controls beside it are a card: the tabs title it.
   SafePointer<Card>     dCard;
   SafePointer<TabView>  dTabs;
   SafePointer<Label>    dSummary;
   SafePointer<Label>    dWhat;
   SafePointer<Label>    dScale;
   SafePointer<Label>    dBitmap;
   SafePointer<CodeView> dSource;
   SafePointer<Label>    dCounts;
   SafePointer<CodeView> dTree;
   SafePointer<Column>   dTimings;
   Function<void()>      dMeasure;
};

namespace {
/// The panel's height: the source scrolls within it rather than pushing the
/// panes out of the window.
const sdouble MOST_HEIGHT = 230.0_sd;

SafePointer<Label> note(const String& text) {
   SafePointer<Label> label = SafePointer<Label>::create(text);

   label->setSecondary(true);
   return(label);
}

/// A length in user units as written: whole numbers whole, fractions to two places.
String units(sdouble value) {
   // Formatted as a floating-point value, never narrowed: a document's size
   // may be far past any integer.
   if (value == Math::floor(value)) {
      return(String::format("{:.0f}"_s, value));
   }
   String text = String::format("{:.2f}"_s, value);

   while (text.endsWith("0"_s)) {
      text = text.substring(0_si, text.length() - 1_si);
   }
   return(text);
}

/// A title in quotes, or the plain word when the document has none.
String named(const SvgDocument& document) {
   const String title = document.title();

   return(title.isEmpty() ? "Untitled"_s : String::format("“{}”"_s, title));
}
} // namespace

DocumentPanel::DocumentPanel(Sample sample, SvgDocument document) : mData(SafePointer<Data>::create()) {
   mData->dSummary = SafePointer<Label>::create(String::EMPTY);
   mData->dWhat    = note(String::EMPTY);
   mData->dScale   = note(String::EMPTY);
   mData->dBitmap  = note(String::EMPTY);
   mData->dSource  = SafePointer<CodeView>::create(String::EMPTY);
   mData->dSource->setLanguage(CodeLanguage::XML);
   mData->dSource->setEditable(false);

   SafePointer<Column> about = SafePointer<Column>::create(6.0_sd);

   about->addChild(SafePointer<Component>(mData->dSummary));
   about->addChild(SafePointer<Component>(mData->dWhat));
   about->addChild(SafePointer<Component>(mData->dScale));
   about->addChild(SafePointer<Component>(mData->dBitmap));
   about->addChild(SafePointer<Component>(note("Squares behind the picture mark transparency"_s)));
   about->setLayoutParameters(about->layoutParameters().withMargin(Insets(12.0_sd)));

   // The outline, counted and written out: what was read, what was skipped.
   mData->dCounts = note(String::EMPTY);
   mData->dTree   = SafePointer<CodeView>::create(String::EMPTY);
   mData->dTree->setLanguage(CodeLanguage::PLAIN_TEXT);
   SafePointer<Column> inspector = SafePointer<Column>::create(6.0_sd);

   inspector->addChild(SafePointer<Component>(mData->dCounts));
   inspector->addChild(SafePointer<Component>(SafePointer<ScrollView>::create(SafePointer<Component>(mData->dTree))));
   inspector->setLayoutParameters(inspector->layoutParameters().withMargin(Insets(12.0_sd, 12.0_sd, 0.0_sd, 12.0_sd)));

   // The costs, taken when asked: parsing, rasterising, and each pane's last paint.
   const WeakPointer<Data> weak(mData);
   SafePointer<Button>     measure = SafePointer<Button>::create("Measure"_s);

   (void)measure->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (data && !data->dMeasure.isNull()) {
            data->dMeasure.apply();
         }
      }));
   mData->dTimings = SafePointer<Column>::create(6.0_sd);
   SafePointer<Column> timings = SafePointer<Column>::create(8.0_sd);

   timings->addChild(SafePointer<Component>(note("Each measured on its own, on this machine, now"_s)));
   timings->addChild(SafePointer<Component>(mData->dTimings));
   timings->addChild(SafePointer<Component>(measure));
   timings->setLayoutParameters(timings->layoutParameters().withMargin(Insets(12.0_sd)));
   mData->dTabs = SafePointer<TabView>::create(Array<Tab>::of(
                                                  Tab("about"_s, "About this document"_s,
                                                      SafePointer<Component>(about)),
                                                  Tab("inspector"_s, "Inspector"_s,
                                                      SafePointer<Component>(inspector)),
                                                  Tab("timings"_s, "Timings"_s,
                                                      SafePointer<Component>(timings)),
                                                  Tab("source"_s, "SVG source"_s,
                                                      SafePointer<Component>(SafePointer<ScrollView>::create(
                                                                                SafePointer<Component>(
                                                                                   mData->dSource))))));
   mData->dCard = SafePointer<Card>::create();
   mData->dCard->body()->addChild(SafePointer<Component>(mData->dTabs));
   setDocument(sample, document);
   setLayoutParameters(layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
}

DocumentPanel::DocumentPanel(snull) : Container(null), mData(null) {
}

DocumentPanel::~DocumentPanel() = default;

void DocumentPanel::setDocument(Sample sample, SvgDocument document) {
   const String width  = units(document.size().width());
   const String height = units(document.size().height());

   mData->dSummary->setText(sample.summary());
   mData->dWhat->setText(String::format("{} \u2014 {} elements, {} \u00d7 {} user units"_s, named(document),
                                        document.elementCount(), width, height));
   mData->dScale->setText(String::format("Zoom 100% draws it at {} \u00d7 {}, a user unit to a pixel"_s,
                                         width, height));
   mData->dSource->setText(sample.source());
   mData->dCounts->setText(OutlineReport::summary(document.outline()));
   mData->dTree->setText(OutlineReport::tree(document.outline()));
   // Figures taken of another document say nothing of this one.
   setTimings(Array<String>::of("Press Measure to time this document"_s));
}

void DocumentPanel::setMeasureAction(Function<void()> action) {
   mData->dMeasure = action;
}

void DocumentPanel::setTimings(Array<String> lines) {
   mData->dTimings->clearChildren();
   for (sint i = 0_si; i < lines.length(); ++i) {
      SafePointer<Label> line = SafePointer<Label>::create(lines[i]);

      mData->dTimings->addChild(SafePointer<Component>(line));
   }
}

void DocumentPanel::setBitmapNote(String value) {
   mData->dBitmap->setText(value);
}

sbool DocumentPanel::isNull() const {
   return(!mData || Container::isNull());
}

Size DocumentPanel::onMeasure(Constraints constraints) {
   attach();
   (void)mData->dCard->measure(constraints);
   // One height whichever tab is showing, so switching tabs moves nothing; and
   // no width of its own, so in a row it takes an equal share with its neighbour.
   return(constraints.constrain(Size(0.0_sd, MOST_HEIGHT)));
}

void DocumentPanel::onArrange(Rectangle localBounds) {
   attach();
   mData->dCard->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void DocumentPanel::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dCard));
   }
}
} // namespace com::example::svgplayground
