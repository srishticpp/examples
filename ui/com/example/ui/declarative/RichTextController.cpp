// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: RichTextController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's rich text page controller: bound sources, handlers and Reset.
 */
#include "com/example/ui/declarative/RichTextController.hpp"
#include "com/example/ui/declarative/RichTextPage.hpp"
#include "com/srishticpp/image/Color.hpp"
#include "com/srishticpp/image/Image.hpp"
#include "com/srishticpp/image/ImageFormat.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/image/PixelFormat.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/PropertyBinding.hpp"
#include "com/srishticpp/ui/richtext/RichTextToolbarPreset.hpp"
#include "com/srishticpp/ui/richtext/SrishtiRichTextEditor.hpp"
#include "com/srishticpp/ui/richtext/format/MarkdownFormat.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::richtext::RichTextToolbarPreset;
using com::srishticpp::ui::richtext::SrishtiRichTextEditor;
using com::srishticpp::ui::richtext::format::MarkdownFormat;

namespace {
/// The notes as the page opens with them, and as Reset puts them back.
RichTextDocument firstNotes() {
   return(MarkdownFormat().read(RichTextPage::notes()));
}
} // namespace

struct RichTextController::Data {
   Property<RichTextDocument>    dNotes { firstNotes() };
   Property<sbool>               dEditable { true };
   /// The log's observers of the sources, which reach this controller: closed when it goes.
   DynamicArray<PropertyBinding> dObservers;
};

RichTextController::RichTextController()
   : PlaygroundBench(RichTextPage::styleSheet()), mData(SafePointer<Data>::create()) {
   // A change the reader makes reaches the log through the bound source, which has it before the editor's event.
   mData->dObservers.add(mData->dNotes.observe(Function<void(RichTextDocument)>([this](RichTextDocument value) {
         append(String::format("Notes: {} blocks, {} characters"_s, value.blockCount(),
                               value.toPlainText().length()));
      })));
   mData->dObservers.add(mData->dEditable.observe(Function<void(sbool)>([this](sbool value) {
         append(value ? "Notes: editable"_s : "Notes: read-only"_s);
      })));
}

RichTextController::~RichTextController() {
   for (sint i = 0_si; i < mData->dObservers.size(); ++i) {
      mData->dObservers[i].unbind();
   }
}

Property<RichTextDocument> RichTextController::notesProperty() {
   return(mData->dNotes);
}

Property<sbool> RichTextController::editableProperty() {
   return(mData->dEditable);
}

void RichTextController::selectionMoved(SafePointer<SelectionEvent> event) {
   const SafePointer<Component> source = Class::tryCast<Component>(event->target());

   append(String::format("{}: selection {} to {}"_s,
                         source ? source->getClass().getSimpleName() : "?"_s, event->anchor(), event->caret()));
}

void RichTextController::openLink(String href) {
   append("Link opened: "_s + href);
}

void RichTextController::resolveImage(String source, Function<void(Image)> deliver) {
   namespace image = com::srishticpp::image;
   // A picture named "pictures/blue" is a blue square; any other, an orange one. Nothing is read or fetched.
   const image::Color colour = source.endsWith("blue"_s) ? image::Color::of(0.2_sd, 0.45_sd, 0.8_sd) :
                               image::Color::of(0.9_sd, 0.5_sd, 0.2_sd);
   const Array<subyte> bytes = image::ImageIO::encode(image::Image::filled(96_si, 64_si, image::PixelFormat::RGBA8,
                                                                           colour), image::ImageFormat::Png);

   append("Picture asked for: "_s + source);
   deliver.apply(Image::decode(bytes));
}

void RichTextController::toggleEditable() {
   mData->dEditable.set(!mData->dEditable.get());
}

void RichTextController::replaceNotes() {
   mData->dNotes.set(RichTextDocument::fromPlainText("Replaced through the bound source.\nA second paragraph."_s));
}

void RichTextController::record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) {
   // The field's document came from a resource, not a source: it is put back as it was, with its preset.
   SafePointer<SrishtiRichTextEditor> field = Class::tryCast<SrishtiRichTextEditor>(component);

   if (field && !field->documentProperty().isBound()) {
      const RichTextDocument      document = field->document();
      const RichTextToolbarPreset preset   = field->toolbarPreset();

      out.add(Function<void()>([field, document, preset]() mutable {
            field->setToolbarPreset(preset);
            field->setDocument(document);
         }));
   }
}

void RichTextController::resetValues() {
   mData->dNotes.set(firstNotes());
   mData->dEditable.set(true);
}
} // namespace com::example::ui::declarative
