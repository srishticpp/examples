// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * RecoveryCopyCheck.cpp
 * The editor's recovery copy checked on its own: a session writes and removes
 * only its own copy, never one an earlier session left until the reader
 * answers for it, and an unreadable copy is set aside rather than removed.
 * Every file it makes is in a temporary directory of its own -- the reader's
 * profile is never touched. Exits 1 at the first expectation that fails.
 */
#include "com/example/richtexteditor/RecoveryCopy.hpp"

#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ui/richtext/format/SrishtiDocumentFormat.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::richtext;
using namespace com::srishticpp::ui::richtext::format;

namespace com::example::richtexteditor {

/// The recovery copy checked in a temporary directory: exits 1 at the first expectation that fails.
class RecoveryCopyCheck {
public:
   static void main(sunused const Array<String>& args) {
      const File             directory = Files::createTempDirectory("recovery-check"_s);
      const File             other(directory, "AnotherEditor.sdoc"_s);
      const RichTextDocument earlier = RichTextDocument::fromPlainText("an earlier session's work"_s);
      const RichTextDocument now     = RichTextDocument::fromPlainText("this session's work"_s);

      // Another document's copy in the same directory: nothing below may touch it.
      SrishtiDocumentFormat::write(earlier, other);

      // A first session: nothing inherited; it writes its copy, and a save removes it.
      RecoveryCopy first(directory, "UiRichTextEditor"_s);

      expect(!first.isInherited(), "a fresh session inherits nothing"_s);
      expect(!first.release(), "a session with no copy removes nothing"_s);
      expect(first.write(now) && first.file().exists(), "unsaved work is written"_s);
      expect(first.release() && !first.file().exists(), "a save removes the session's own copy"_s);

      // A session that ends with its copy on disk...
      expect(first.write(earlier), "the copy a session leaves behind"_s);
      // ...is the next session's to offer, and nothing that session does before the answer touches it.
      RecoveryCopy second(directory, "UiRichTextEditor"_s);

      expect(second.isInherited(), "the next session finds it"_s);
      expect(!second.write(now), "an edit before the answer writes nothing over it"_s);
      expect(!second.release(), "a save or close before the answer removes nothing"_s);
      expect(SrishtiDocumentFormat::read(second.file()).equals(earlier), "it is as it was left"_s);
      // Restored, it becomes this session's: written over, and removed by a save.
      expect(second.restore().equals(earlier) && !second.isInherited(), "restored"_s);
      expect(second.write(now), "this session's work over it once restored"_s);
      expect(second.release() && !second.file().exists(), "removed by a save once restored"_s);
      expectThrows(second, "restore with nothing waiting"_s);

      // Crash after crash. A session that restores, writes its own work and ends without a save leaves that
      // work -- not the copy it restored -- for the next; one that ends straight after restoring still leaves
      // the restored copy, since restoring removes nothing.
      expect(first.write(earlier), "a copy left by a crash"_s);
      {
         RecoveryCopy restoring(directory, "UiRichTextEditor"_s);

         expect(restoring.restore().equals(earlier) && restoring.write(now), "restored, then edited"_s);
      }
      {
         RecoveryCopy after(directory, "UiRichTextEditor"_s);

         expect(after.isInherited() && SrishtiDocumentFormat::read(after.file()).equals(now),
                "the next session finds the edited work"_s);
         expect(after.restore().equals(now), "restored again, and it crashes at once"_s);
      }
      RecoveryCopy last(directory, "UiRichTextEditor"_s);

      expect(last.isInherited() && SrishtiDocumentFormat::read(last.file()).equals(now),
             "a crash straight after restoring keeps the copy"_s);
      last.discard();
      expect(!last.file().exists(), "declined at last, it goes"_s);

      // Declined: removed then, and only then.
      expect(first.write(earlier), "another copy left behind"_s);
      RecoveryCopy third(directory, "UiRichTextEditor"_s);

      expect(third.isInherited() && !third.release() && third.file().exists(), "kept until the answer"_s);
      third.discard();
      expect(!third.file().exists() && !third.isInherited(), "declined, it goes"_s);

      // Two editors started side by side, before either wrote: neither inherits, and the first to write claims
      // the copy. The other then writes nothing over it, and its save or close removes nothing of it.
      RecoveryCopy left(directory, "UiRichTextEditor"_s);
      RecoveryCopy right(directory, "UiRichTextEditor"_s);

      expect(!left.isInherited() && !right.isInherited(), "two fresh sessions inherit nothing"_s);
      expect(left.write(earlier), "the first to write claims the copy"_s);
      expect(!right.write(now), "the other writes nothing over it"_s);
      expect(!right.release() && left.file().exists(), "the other's save removes nothing of it"_s);
      expect(SrishtiDocumentFormat::read(left.file()).equals(earlier), "the claimed copy is as it was written"_s);
      expect(left.write(now) && left.release() && !left.file().exists(), "its own session writes and removes it"_s);

      // Unreadable: moved aside under another name, never removed.
      Files::writeString(File(directory, "UiRichTextEditor.sdoc"_s), "not a document"_s);
      RecoveryCopy fourth(directory, "UiRichTextEditor"_s);
      sbool        unreadable = false;

      try {
         (void)fourth.restore();
      } catch (const Throwable&) {
         unreadable = true;
      }
      expect(unreadable && fourth.isInherited() && fourth.file().exists(), "an unreadable copy stays as it is"_s);
      const File aside = fourth.setAside();

      expect(aside.exists() && !fourth.file().exists() && Files::readString(aside).equals("not a document"_s),
             "set aside whole"_s);
      // And the other document's copy is exactly as it was.
      expect(SrishtiDocumentFormat::read(other).equals(earlier), "another document's copy untouched"_s);

      // The directory a test points the editor at, read from the system property.
      System::setProperty(RecoveryCopy::DIRECTORY_PROPERTY, directory.getPath());
      expect(RecoveryCopy::defaultDirectory().getPath().equals(directory.getPath()), "the directory property"_s);

      (void)Files::deleteIfExists(aside);
      (void)Files::deleteIfExists(other);
      (void)Files::deleteIfExists(directory);
      System::out.println("RecoveryCopyCheck: all expectations met"_s);
   }

private:
   static void expect(sbool held, const String& what) {
      if (!held) {
         throw IllegalStateException(String::format("Expectation failed: {}"_s, what));
      }
   }

   static void expectThrows(RecoveryCopy& copy, const String& what) {
      try {
         (void)copy.restore();
      } catch (const IllegalStateException&) {
         return;
      }
      throw IllegalStateException(String::format("Expectation failed: {} did not throw"_s, what));
   }
};
} // namespace com::example::richtexteditor

SRISHTI_MAIN(com::example::richtexteditor::RecoveryCopyCheck)
