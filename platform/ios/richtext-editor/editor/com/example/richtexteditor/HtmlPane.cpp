// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/HtmlPane.hpp"

#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::io;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;
using Alignment = com::srishticpp::ui::layout::LayoutParameters::Alignment;

struct HtmlPane::Data {
   SafePointer<Column>     dColumn;
   SafePointer<CodeView>   dText;
   SafePointer<CopyButton> dCopy;
   SafePointer<Label>      dSize;
   String                  dHtml{ String::EMPTY };
   Window                  dOwner{ null };
};

namespace {
/// The most of a data: URL the view shows before it says how long the rest is.
const sint SHOWN_DATA = 48_si;

/**
 * @p html as the view shows it: each quoted data: URL longer than SHOWN_DATA
 * cut to its media type and a note of its size. Every formula travels as a
 * PNG in base64, and the code view would lay out every character of it.
 */
String shownHtml(const String& html) {
   StringBuilder out;
   sint          from = 0_si;

   for (sint at = html.indexOf("\"data:"_s); at >= 0_si; at = html.indexOf("\"data:"_s, from)) {
      const sint start = at + 1_si;
      const sint close = html.indexOf("\""_s, start);
      const sint end   = close < 0_si ? html.length() : close;
      const sint comma = html.indexOf(","_s, start);

      out.append(html.substring(from, start));
      if (end - start > SHOWN_DATA && comma > start && comma < end) {
         const sdouble kilobytes = static_cast<sdouble>(end - comma - 1_si) * 3.0_sd / 4.0_sd / 1024.0_sd;

         out.append(html.substring(start, comma + 1_si))
         .append(String::format(u8"… ({:.1f} KB)"_s, kilobytes));
      } else {
         out.append(html.substring(start, end));
      }
      from = end;
   }
   out.append(html.substring(from));
   return(out.toString());
}

/// Waits off the UI thread for @p pending, and hands its value back to the UI thread.
void whenChosen(CompletableFuture<FileDialogResult> pending, Function<void(FileDialogResult)> then) {
   EventQueue          owner   = EventQueue::current();
   SafePointer<Thread> waiting = Thread::of([pending, then, owner]() mutable {
            FileDialogResult value(null);

            try {
               value = pending.get();
            } catch (const Throwable&) {
               return;   // the dialog could not be shown: there is no answer to hand back
            }
            owner.invokeLater(Function<void()>([then, value]() mutable {
               then.apply(value);
            }));
         });

   waiting->start();
   waiting->detach();
}
} // namespace

HtmlPane::HtmlPane() : mData(SafePointer<Data>::create()) {
   SafePointer<Label> heading = SafePointer<Label>::create("HTML"_s);

   heading->setHeading(true);
   heading->setLayoutParameters(heading->layoutParameters().withGrow(1.0_sd)
                                .withAlignment(Alignment::START, Alignment::CENTER));
   mData->dCopy = SafePointer<CopyButton>::create("Copy"_s, String::EMPTY);
   mData->dCopy->setTooltip("Copy the HTML as text"_s);

   // Export: the HTML whole, its pictures inside it, as a page a browser opens.
   // HTML holds everything the document does, so nothing is asked first.
   const WeakPointer<Data> weak(mData);
   SafePointer<Button>     exporting = SafePointer<Button>::create("Export HTML..."_s);

   exporting->setTooltip("Save the document as an HTML file"_s);
   (void)exporting->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data || data->dOwner.isNull()) {
            return;
         }
         const FileDialogRequest request(FileDialogMode::SAVE_FILE, "Export as HTML"_s, File(null), "document.html"_s,
                                         Array<FileDialogFilter>::of(
                                            FileDialogFilter("HTML"_s, Array<String>::of("html"_s, "htm"_s))));

         whenChosen(FileDialog::show(data->dOwner, request), Function<void(FileDialogResult)>(
                       [weak](FileDialogResult chosen) {
            SafePointer<Data> held = weak.lock();

            if (!held || !chosen.isAccepted() || chosen.files().length() == 0_si) {
               return;
            }
            const File file = chosen.files()[0_si];

            try {
               Files::writeString(file, held->dHtml);
               held->dSize->setText(String::format("Exported: {}"_s, file.getName()));
            } catch (const Throwable&) {
               held->dSize->setText(String::format("Could not write {}"_s, file.getName()));
            }
         }));
      }));

   SafePointer<Row> title = SafePointer<Row>::create(8.0_sd);

   title->addChild(SafePointer<Component>(heading));
   title->addChild(SafePointer<Component>(mData->dCopy));
   title->addChild(SafePointer<Component>(exporting));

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

HtmlPane::HtmlPane(snull) : Container(null), mData(null) {
}

HtmlPane::~HtmlPane() = default;

void HtmlPane::show(const RichTextDocument& document) {
   const String html = RichTextEditor::clipboardHtmlOf(document);

   mData->dHtml = html;

   mData->dText->setText(shownHtml(html));   // pictures' bytes shortened: see shownHtml()
   mData->dCopy->setContent(html);           // the HTML whole
   mData->dSize->setText(String::format("{:,d} characters of HTML"_s, html.length()));
}

void HtmlPane::setOwner(Window owner) {
   mData->dOwner = owner;
}

sbool HtmlPane::isNull() const {
   return(!mData || Container::isNull());
}

Size HtmlPane::onMeasure(Constraints constraints) {
   attach();
   return(mData->dColumn->measure(constraints));
}

void HtmlPane::onArrange(Rectangle localBounds) {
   attach();
   mData->dColumn->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void HtmlPane::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dColumn));
   }
}
} // namespace com::example::richtexteditor
