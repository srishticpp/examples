// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/RecoveryCopy.hpp"

#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Objects.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ui/richtext/format/SrishtiDocumentFormat.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::io;
using com::srishticpp::ui::richtext::format::SrishtiDocumentFormat;

const String RecoveryCopy::DIRECTORY_PROPERTY("richtexteditor.recoveryDir");

struct RecoveryCopy::Data {
   File   dDirectory{ null };
   String dName;
   /// An earlier session's copy is on disk, unanswered for.
   sbool  dInherited = false;
   /// The copy on disk is this session's: written by it, or restored into it.
   sbool  dOwned = false;
};

RecoveryCopy::RecoveryCopy(const File& directory, const String& name) : mData(SafePointer<Data>::create()) {
   directory.requireNonNull("directory");
   name.requireNonNull("name");
   mData->dDirectory = directory;
   mData->dName      = name;
   mData->dInherited = file().exists();
}

RecoveryCopy::RecoveryCopy(snull) : Object(null), mData(null) {
}

RecoveryCopy::~RecoveryCopy() = default;

File RecoveryCopy::defaultDirectory() {
   const String chosen = System::getProperty(DIRECTORY_PROPERTY, String::EMPTY);

   if (!chosen.trim().isEmpty()) {
      return(File(chosen.trim()));
   }
   const String home = System::getUserHome();

   return(File((home.isNull() || home.trim().isEmpty() ? "."_s : home) + "/.srishti/recovery"_s));
}

File RecoveryCopy::file() const {
   return(File(mData->dDirectory, mData->dName + "."_s + SrishtiDocumentFormat::EXTENSION));
}

sbool RecoveryCopy::isInherited() const {
   return(mData->dInherited);
}

sbool RecoveryCopy::write(const RichTextDocument& document) {
   document.requireNonNull("document");
   // Another session's work waits for an answer: this one's is kept in memory meanwhile, never over it.
   if (mData->dInherited) {
      return(false);
   }
   (void)Files::createDirectories(mData->dDirectory);
   // Claimed before it is written, unless it is already this session's: another editor started beside this one
   // may have written it since this session looked, and its work is not this one's to overwrite or remove. The
   // claim is the file's creation, which only one of two sessions racing for it can make.
   const sbool claimed = !mData->dOwned;

   if (claimed && !file().createNewFile()) {
      return(false);
   }
   try {
      SrishtiDocumentFormat::write(document, file());
   } catch (...) {
      if (claimed) {
         (void)Files::deleteIfExists(file());   // the empty claim, which the next session would take for a copy
      }
      throw;
   }
   mData->dOwned = true;
   return(true);
}

sbool RecoveryCopy::release() {
   if (!mData->dOwned) {
      return(false);   // nothing of this session's, and an inherited copy is the reader's to answer for
   }
   mData->dOwned = false;
   return(Files::deleteIfExists(file()));
}

RichTextDocument RecoveryCopy::restore() {
   if (!mData->dInherited) {
      throw IllegalStateException("Invalid state: no earlier session's copy is waiting [operation=\"restore\"]"_s);
   }
   const RichTextDocument recovered = SrishtiDocumentFormat::read(file());

   mData->dInherited = false;
   mData->dOwned     = true;
   return(recovered);
}

void RecoveryCopy::discard() {
   if (!mData->dInherited) {
      return;
   }
   mData->dInherited = false;
   (void)Files::deleteIfExists(file());
}

File RecoveryCopy::setAside() {
   // A name no copy of this editor takes, beside the copy, kept for whoever wants to look at it.
   const File aside(mData->dDirectory, String::format("{}-unreadable-{}.{}"_s, mData->dName,
                                                      System::currentTimeMillis(),
                                                      SrishtiDocumentFormat::EXTENSION));

   Files::move(file(), aside);
   mData->dInherited = false;
   return(aside);
}

sbool RecoveryCopy::equals(const Object& other) const {
   const RecoveryCopy *that = Objects::getEqualsPointer(this, other);

   if (that == null) {
      return(false);
   }
   // One session's copy, through any of its handles: the state is the identity.
   return(mData.getPointer() == that->mData.getPointer());
}

HashCode RecoveryCopy::hashCode() const {
   return(isNull() ? HashCode::ZERO : file().hashCode());
}

sbool RecoveryCopy::isNull() const {
   return(!mData);
}

String RecoveryCopy::toString() const {
   return(isNull() ? String::NULLSTR :
          String::format("RecoveryCopy[file={}, inherited={}]"_s, file().getPath(), mData->dInherited));
}
} // namespace com::example::richtexteditor
