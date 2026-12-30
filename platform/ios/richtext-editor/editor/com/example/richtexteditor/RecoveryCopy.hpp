/*
 * The editor's recovery copy: unsaved work kept on disk, and never another session's thrown away.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_RECOVERYCOPY_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_RECOVERYCOPY_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/HashCode.hpp"
#include "com/srishticpp/lang/Object.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/richtext/RichTextDocument.hpp"

namespace com::example::richtexteditor {
/// @cond INTERNAL
using com::srishticpp::io::File;
using namespace com::srishticpp::lang;
using com::srishticpp::ui::richtext::RichTextDocument;
/// @endcond

/**
 * @brief One editor session's recovery copy of its unsaved work, a Srishti
 *        Document in a directory of its own.
 *
 * @details The copy on disk is either this session's, written by `write()`,
 * or one an earlier session left behind -- `isInherited()` -- which stays
 * exactly as it was until the reader answers for it: `restore()` reads it and
 * makes it this session's, `discard()` removes it, and `setAside()` moves an
 * unreadable one beside it under another name. Until then `write()` and
 * `release()` leave it alone, so an edit, a New, an Open or a close before the
 * answer never overwrites or removes another session's work. `release()`
 * removes only this session's copy, and is for a successful save or the
 * reader's deliberate choice to let the work go.
 *
 * The directory is `-Drichtexteditor.recoveryDir=...` where that is set -- a
 * test points it at a directory of its own, never the reader's profile -- and
 * `~/.srishti/recovery` otherwise. Handle copies share the session's state.
 * Not thread-safe: the editor uses it on its UI thread.
 *
 * @par Usage
 * @code
 *   RecoveryCopy copy(RecoveryCopy::defaultDirectory(), "UiRichTextEditor"_s);
 *   if (copy.isInherited()) {
 *      RichTextDocument earlier = copy.restore();   // now this session's
 *   }
 *   copy.write(document);   // unsaved work kept
 *   copy.release();         // saved: the copy goes
 * @endcode
 *
 * @since SCPP1.0
 */
class RecoveryCopy final : public Object {
public:
   /// The system property that moves the recovery directory.
   static const String DIRECTORY_PROPERTY;

   /**
    * @brief A session's copy named @p name in @p directory: inherited if a
    *        file is already there.
    * @param directory Where the copy is kept; made when the copy is first written.
    * @param name The copy's name, without the extension.
    * @throws NullPointerException if @p directory or @p name is null-state.
    * @par Usage
    * @code
    *   RecoveryCopy copy(File("/tmp/recovery"_s), "UiRichTextEditor"_s);
    *   copy.file().getName();   // "UiRichTextEditor.sdoc"
    * @endcode
    */
   RecoveryCopy(const File& directory, const String& name);

   /**
    * @brief Creates the null-state copy.
    * @param value The `null` literal selecting the null-state overload.
    */
   RecoveryCopy(snull value);

   /**
    * @brief Destroys this handle; the session's state is shared with any copy, and the file stays.
    */
   ~RecoveryCopy() override;

   /**
    * @brief Where copies are kept: the system property's directory, else `~/.srishti/recovery`.
    * @return The directory.
    * @par Usage
    * @code
    *   System::setProperty(RecoveryCopy::DIRECTORY_PROPERTY, "/tmp/recovery"_s);
    *   RecoveryCopy::defaultDirectory().getPath();   // "/tmp/recovery"
    * @endcode
    */
   static File defaultDirectory();

   /**
    * @brief The copy's file.
    * @return The file, there or not.
    * @throws NullPointerException if this copy is null-state.
    */
   File file() const;

   /**
    * @brief Whether an earlier session's copy is waiting for the reader's answer.
    * @return `true` from creation over an existing file until `restore()`, `discard()` or `setAside()`.
    * @throws NullPointerException if this copy is null-state.
    */
   sbool isInherited() const;

   /**
    * @brief Keeps @p document as this session's unsaved work; nothing while an inherited copy waits.
    * @details The first write claims the file by creating it, which only one session can do: a copy another
    *          editor running beside this one wrote since this session started is neither overwritten nor, by
    *          `release()`, removed.
    * @param document The document.
    * @return `true` when written; `false` while an inherited copy waits or another session holds the file.
    * @throws NullPointerException if this copy or @p document is null-state.
    * @throws IOException if the copy cannot be written.
    * @par Usage
    * @code
    *   copy.write(RichTextDocument::fromPlainText("draft"_s));   // true, unless an earlier copy waits
    * @endcode
    */
   sbool write(const RichTextDocument& document);

   /**
    * @brief Removes this session's copy: its work saved, or let go. Never an inherited one.
    * @return `true` when a file was removed.
    * @throws NullPointerException if this copy is null-state.
    * @par Usage
    * @code
    *   copy.write(document);
    *   copy.release();   // true: the file is gone
    * @endcode
    */
   sbool release();

   /**
    * @brief Reads the inherited copy, which becomes this session's.
    * @return The document it holds.
    * @throws NullPointerException if this copy is null-state.
    * @throws IllegalStateException if there is no inherited copy.
    * @throws IOException if it cannot be read; it is then left as it is.
    * @par Usage
    * @code
    *   if (copy.isInherited()) {
    *      editor->setDocument(copy.restore());   // isInherited() now false
    *   }
    * @endcode
    */
   RichTextDocument restore();

   /**
    * @brief Removes the inherited copy: the reader chose not to restore it.
    * @throws NullPointerException if this copy is null-state.
    * @par Usage
    * @code
    *   copy.discard();   // the earlier session's copy is gone; isInherited() is false
    * @endcode
    */
   void discard();

   /**
    * @brief Moves an inherited copy that cannot be read out of the way, under a name of its own beside it.
    * @return Where it now is.
    * @throws NullPointerException if this copy is null-state.
    * @throws IOException if it cannot be moved.
    * @par Usage
    * @code
    *   const File kept = copy.setAside();   // "UiRichTextEditor-unreadable-<millis>.sdoc", beside it
    * @endcode
    */
   File setAside();

   /**
    * @brief Whether @p other is a handle onto the same session's copy.
    * @param other The object to compare with.
    * @return `true` for the same session's copy, or both null-state.
    */
   sbool equals(const Object& other) const override;

   /**
    * @brief A hash of the copy's file.
    * @return The hash, or `HashCode::ZERO` for null-state.
    */
   HashCode hashCode() const override;

   /**
    * @brief Whether this is the null-state copy.
    * @return `true` for `RecoveryCopy(null)`.
    */
   sbool isNull() const override;

   /**
    * @brief A readable form.
    * @return `"RecoveryCopy[file=..., inherited=false]"` and the like.
    */
   String toString() const override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::richtexteditor

#endif // COM_EXAMPLE_RICHTEXTEDITOR_RECOVERYCOPY_HPP
