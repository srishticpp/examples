// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/MarkdownPane.hpp"

#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/example/richtexteditor/StyleReport.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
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
using namespace com::srishticpp::ui::richtext::format;
using Alignment = com::srishticpp::ui::layout::LayoutParameters::Alignment;

struct MarkdownPane::Data {
   SafePointer<Column>     dColumn;
   SafePointer<Column>     dLossBox;
   SafePointer<Label>      dLossTitle;
   SafePointer<WrapLayout> dLosses;
   SafePointer<CodeView>   dText;
   SafePointer<CopyButton> dCopy;
   SafePointer<Label>      dStatus;
   String                  dNotice{ String::EMPTY };
   RichTextDocument        dDocument;
   Window                  dOwner{ null };
};

namespace {
/// The most of a data: URL the preview shows before it says how long the rest is.
const sint SHOWN_DATA = 48_si;

/**
 * @p markdown as the preview shows it: each data: URL destination longer than SHOWN_DATA
 * cut to its media type and a note of its size. An embedded picture is written
 * as megabytes of base64, and the preview's code view lays every character of
 * it out again on every keystroke -- with two photos in the document, over a
 * second of every few. Copy and Export keep the Markdown whole.
 */
String shownMarkdown(const String& markdown) {
   if (markdown.indexOf("](data:"_s) < 0_si) {
      return(markdown);
   }
   StringBuilder out;
   sint          from = 0_si;

   // Only a link's or an image's destination -- "](" as the writer puts it, its bracket no escaped one --
   // not "(data:" in the words, which the writer writes as they are.
   for (sint at = markdown.indexOf("](data:"_s); at >= 0_si; at = markdown.indexOf("](data:"_s, from)) {
      const sint start = at + 2_si;

      // Escaped only by an odd run of backslashes: "\\\\](" is an escaped backslash, then the bracket.
      sint slashes = 0_si;

      while (at - slashes > 0_si && markdown.charAt(at - slashes - 1_si) == '\\') {
         ++slashes;
      }
      if (slashes % 2_si == 1_si) {
         out.append(markdown.substring(from, start));
         from = start;
         continue;
      }
      // The URL ends at the link's closing parenthesis, or the space before a title: searched for, since a
      // byte-by-byte walk over megabytes of base64 would cost every keystroke what it set out to save.
      const sint paren = markdown.indexOf(")"_s, start);
      const sint space = markdown.indexOf(" "_s, start);
      const sint close = paren < 0_si ? markdown.length() : paren;
      const sint end   = space >= 0_si && space < close ? space : close;
      const sint comma = markdown.indexOf(","_s, start);

      out.append(markdown.substring(from, start));
      if (end - start > SHOWN_DATA && comma > start && comma < end) {
         const sdouble kilobytes = static_cast<sdouble>(end - comma - 1_si) * 3.0_sd / 4.0_sd / 1024.0_sd;

         out.append(markdown.substring(start, comma + 1_si))
         .append(kilobytes >= 1024.0_sd ? String::format(u8"\u2026 ({:.1f} MB)"_s, kilobytes / 1024.0_sd) :
                 String::format(u8"\u2026 ({:.0f} KB)"_s, kilobytes));
      } else {
         out.append(markdown.substring(start, end));
      }
      from = end;
   }
   out.append(markdown.substring(from));
   return(out.toString());
}

/// Waits off the UI thread for @p pending, and hands its value back to the UI thread.
template<typename T>
void whenDone(CompletableFuture<T> pending, Function<void(T)> then) {
   EventQueue          owner   = EventQueue::current();
   SafePointer<Thread> waiting = Thread::of([pending, then, owner]() mutable {
            T value(null);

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

MarkdownPane::MarkdownPane() : mData(SafePointer<Data>::create()) {
   const WeakPointer<Data> weak(mData);
   SafePointer<Label>      heading = SafePointer<Label>::create("Markdown"_s);

   heading->setHeading(true);
   heading->setLayoutParameters(heading->layoutParameters().withGrow(1.0_sd)
                                .withAlignment(Alignment::START, Alignment::CENTER));
   mData->dCopy = SafePointer<CopyButton>::create("Copy"_s, String::EMPTY);
   mData->dCopy->setTooltip("Copy the Markdown"_s);

   SafePointer<Button> exporting = SafePointer<Button>::create("Export Markdown..."_s);

   exporting->setTooltip("Save the document as a Markdown file: asks first if formatting would be lost"_s);
   (void)exporting->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data || data->dOwner.isNull()) {
            return;
         }
         const FileDialogRequest request(FileDialogMode::SAVE_FILE, "Export as Markdown"_s, File(null),
                                         "document.md"_s, Array<FileDialogFilter>::of(
                                            FileDialogFilter("Markdown"_s, Array<String>::of("md"_s))));

         whenDone(FileDialog::show(data->dOwner, request), Function<void(FileDialogResult)>(
                     [weak](FileDialogResult chosen) {
            SafePointer<Data> held = weak.lock();

            if (!held || !chosen.isAccepted() || chosen.files().length() == 0_si) {
               return;
            }
            const File file = chosen.files()[0_si];
            const RichTextDocument document = held->dDocument;
            const MarkdownFormat markdown;
            auto save = [weak, file](const String& text, const String& how) {
                           Files::writeString(file, text);
                           if (SafePointer<Data> after = weak.lock()) {
                              after->dStatus->setText(String::format("Exported {}: {}"_s, how,
                                                                     file.getName()));
                           }
                        };

            // Strict first: a document Markdown holds whole is written without a question.
            try {
               save(markdown.write(document), "whole"_s);
               return;
            } catch (const FormatLossException&) {
            }
            const Array<FormatLoss> lost = markdown.losses(document);
            DynamicArray<String>    names(lost.length());

            for (sint i = 0_si; i < lost.length(); ++i) {
               names.add(String::format("No {} in Markdown"_s, StyleReport::lossName(lost[i])));
            }
            MessageDialog question(MessageType::WARNING, "Export loses formatting"_s,
                                   "Markdown cannot hold some of this document's formatting. The document itself "
                                   "keeps it; the file would not. Export anyway?"_s, names.releaseAsArray(),
                                   Array<MessageDialogButton>::of(MessageDialogButton::YES,
                                                                  MessageDialogButton::CANCEL));

            whenDone(question.show(held->dOwner), Function<void(DialogResult)>(
                        [save, document](DialogResult answer) mutable {
               if (answer.isAccepted()) {
                  save(MarkdownFormat().write(document, LossPolicy::ALLOW), "without what Markdown cannot hold"_s);
               }
            }));
         }));
      }));

   SafePointer<Row> title = SafePointer<Row>::create(8.0_sd);

   title->addChild(SafePointer<Component>(heading));
   title->addChild(SafePointer<Component>(mData->dCopy));
   title->addChild(SafePointer<Component>(exporting));

   mData->dLossTitle = SafePointer<Label>::create(String::EMPTY);
   mData->dLosses    = SafePointer<WrapLayout>::create(6.0_sd, 6.0_sd);
   mData->dLossBox   = SafePointer<Column>::create(6.0_sd);
   mData->dLossBox->addChild(SafePointer<Component>(mData->dLossTitle));
   mData->dLossBox->addChild(SafePointer<Component>(mData->dLosses));
   mData->dLossBox->setVisible(false);
   mData->dText = SafePointer<CodeView>::create(String::EMPTY);
   // A CodeView draws its text and does not scroll: in a scroll view, as its
   // documentation asks, down only, since its lines wrap to the width.
   SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(SafePointer<Component>(mData->dText));

   scroller->setHorizontalPolicy(ScrollBarPolicy::NEVER);
   scroller->setLayoutParameters(scroller->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   mData->dStatus = SafePointer<Label>::create(String::EMPTY);
   mData->dStatus->setSecondary(true);

   mData->dColumn = SafePointer<Column>::create(8.0_sd);
   mData->dColumn->addChild(SafePointer<Component>(title));
   mData->dColumn->addChild(SafePointer<Component>(mData->dLossBox));
   mData->dColumn->addChild(SafePointer<Component>(scroller));
   mData->dColumn->addChild(SafePointer<Component>(mData->dStatus));
}

MarkdownPane::MarkdownPane(snull) : Container(null), mData(null) {
}

MarkdownPane::~MarkdownPane() = default;

void MarkdownPane::show(const RichTextDocument& document) {
   // A preview, so it writes lossy on purpose -- and says above it what that left out.
   const MarkdownFormat    markdownFormat;
   const String            markdown = markdownFormat.write(document, LossPolicy::ALLOW);
   const Array<FormatLoss> lost     = markdownFormat.losses(document);

   mData->dDocument = document;
   mData->dText->setText(shownMarkdown(markdown));   // pictures' bytes shortened: see shownMarkdown()
   mData->dCopy->setContent(markdown);               // the Markdown whole
   mData->dNotice = StyleReport::losses(lost);
   mData->dLossTitle->setText(String::format("Not in this Markdown -- {} kind{} of formatting:"_s, lost.length(),
                                             lost.length() == 1_si ? String::EMPTY : "s"_s));
   while (mData->dLosses->childCount() > 0_si) {
      (void)mData->dLosses->removeChildAt(0_si);
   }
   for (sint i = 0_si; i < lost.length(); ++i) {
      mData->dLosses->addChild(SafePointer<Component>(SafePointer<Chip>::create(StyleReport::lossName(lost[i]))));
   }
   mData->dLossBox->setVisible(lost.length() > 0_si);
}

String MarkdownPane::lossNotice() const {
   return(mData->dNotice);
}

void MarkdownPane::setOwner(Window owner) {
   mData->dOwner = owner;
}

sbool MarkdownPane::isNull() const {
   return(!mData || Container::isNull());
}

Size MarkdownPane::onMeasure(Constraints constraints) {
   attach();
   return(mData->dColumn->measure(constraints));
}

void MarkdownPane::onArrange(Rectangle localBounds) {
   attach();
   // Measured again at the width it is given: a split view may have measured it
   // at another, and the loss chips wrap into as many rows as this width needs.
   (void)mData->dColumn->measure(Constraints(localBounds.width(), localBounds.width(), 0.0_sd,
                                             localBounds.height()));
   mData->dColumn->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void MarkdownPane::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dColumn));
   }
}
} // namespace com::example::richtexteditor
