// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: RichTextController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's rich text page controller: bound sources, handlers and Reset.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_RICHTEXTCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_RICHTEXTCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/event/SelectionEvent.hpp"
#include "com/srishticpp/ui/graphics/Image.hpp"
#include "com/srishticpp/ui/richtext/RichTextDocument.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::event::SelectionEvent;
using com::srishticpp::ui::graphics::Image;
using com::srishticpp::ui::richtext::RichTextDocument;
/// @endcond

/**
 * What the rich text page binds to -- the notes' document and whether they may be edited -- and the handlers its
 * editors call. A picture the notes name is drawn here; a link the reader opens is logged, not followed.
 */
class RichTextController : public PlaygroundBench {
public:
   RichTextController();

   /// Closes the log's observers of the sources.
   ~RichTextController() override;

   /// The notes' document, both ways.
   Property<RichTextDocument> notesProperty();

   /// Whether the notes may be edited, both ways.
   Property<sbool> editableProperty();

   /// The caret or the selection moved in an editor: logged with its flat offsets.
   void selectionMoved(SafePointer<SelectionEvent> event);

   /// A link the reader opened: logged, never followed.
   void openLink(String href);

   /// A picture the notes name: a square drawn here, in the colour its source names.
   void resolveImage(String source, Function<void(Image)> deliver);

   /// Makes the notes read-only, or editable again, through the bound source.
   void toggleEditable();

   /// Replaces the notes with a short plain document, through the bound source.
   void replaceNotes();

protected:
   void record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) override;
   void resetValues() override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_RICHTEXTCONTROLLER_HPP
