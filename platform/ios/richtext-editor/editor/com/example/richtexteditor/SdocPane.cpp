// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/SdocPane.hpp"

#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/richtext/format/SrishtiDocumentFormat.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::richtext::format;
using Alignment = com::srishticpp::ui::layout::LayoutParameters::Alignment;

struct SdocPane::Data {
   SafePointer<Column>     dColumn;
   SafePointer<CodeView>   dText;
   SafePointer<CopyButton> dCopy;
   SafePointer<Label>      dSize;
   /// Which show() is the latest, on the UI thread: a source written for an earlier one is not put in.
   slong                   dShown = 0_sl;
};

SdocPane::SdocPane() : mData(SafePointer<Data>::create()) {
   SafePointer<Label> heading = SafePointer<Label>::create("Srishti Document"_s);

   heading->setHeading(true);
   heading->setLayoutParameters(heading->layoutParameters().withGrow(1.0_sd)
                                .withAlignment(Alignment::START, Alignment::CENTER));
   mData->dCopy = SafePointer<CopyButton>::create("Copy"_s, String::EMPTY);
   mData->dCopy->setTooltip("Copy the document's XML and its styles as text"_s);

   SafePointer<Row> title = SafePointer<Row>::create(8.0_sd);

   title->addChild(SafePointer<Component>(heading));
   title->addChild(SafePointer<Component>(mData->dCopy));
   mData->dText = SafePointer<CodeView>::create(String::EMPTY);
   // A CodeView draws its text and does not scroll: in a scroll view, as its
   // documentation asks, down only, since its lines wrap to the width.
   SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(SafePointer<Component>(mData->dText));

   scroller->setHorizontalPolicy(ScrollBarPolicy::NEVER);
   scroller->setLayoutParameters(scroller->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   mData->dSize = SafePointer<Label>::create(String::EMPTY);
   mData->dSize->setSecondary(true);

   mData->dColumn = SafePointer<Column>::create(8.0_sd);
   mData->dColumn->addChild(SafePointer<Component>(title));
   mData->dColumn->addChild(SafePointer<Component>(scroller));
   mData->dColumn->addChild(SafePointer<Component>(mData->dSize));
}

SdocPane::SdocPane(snull) : Container(null), mData(null) {
}

SdocPane::~SdocPane() = default;

void SdocPane::show(const RichTextDocument& document) {
   // Written on a worker and put in when it is ready: a book's XML takes seconds to write, and the tab shows at
   // once, saying so. A document is a value no edit changes, so the worker reads it as it was when asked for.
   const slong             asked = ++mData->dShown;
   const WeakPointer<Data> weak(mData);
   const EventQueue        owner = EventQueue::current();

   mData->dText->setText(String::EMPTY);
   mData->dCopy->setContent(String::EMPTY);
   mData->dSize->setText("Writing the XML..."_s);
   SafePointer<Thread> writer = Thread::of([document, weak, owner, asked]() {
         // The two parts the archive holds as text, each named as its part: the
         // media beside them are the pictures' bytes, named in document.xml.
         String source = String::EMPTY;
         String size   = String::EMPTY;

         try {
            source = String::format("<!-- document.xml -->\n{}\n\n<!-- styles.xml -->\n{}"_s,
                                    SrishtiDocumentFormat::documentXmlOf(document),
                                    SrishtiDocumentFormat::stylesXmlOf(document));
            size = String::format("{:,d} characters of XML; pictures are kept beside them in media/"_s,
                                  source.length());
         } catch (const Throwable& failure) {
            size = String::format("The XML could not be written: {}"_s, failure.getMessage());
         }
         owner.invokeLater(Function<void()>([weak, asked, source, size]() {
            SafePointer<Data> held = weak.lock();

            if (!held || held->dShown != asked) {
               return;   // the pane is gone, or shows a later document now
            }
            held->dText->setText(source);
            held->dCopy->setContent(source);
            held->dSize->setText(size);
         }));
      });

   writer->setDaemon(true);   // a source still being written at exit is not worth waiting for
   writer->start();
   writer->detach();
}

sbool SdocPane::isNull() const {
   return(!mData || Container::isNull());
}

Size SdocPane::onMeasure(Constraints constraints) {
   attach();
   return(mData->dColumn->measure(constraints));
}

void SdocPane::onArrange(Rectangle localBounds) {
   attach();
   mData->dColumn->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void SdocPane::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dColumn));
   }
}
} // namespace com::example::richtexteditor
