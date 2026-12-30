// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/Sample.hpp"

#include "com/srishticpp/lang/Objects.hpp"

namespace com::example::svgplayground {
Sample::Sample(String name, String summary, String source) : mData(SafePointer<Data>::create()) {
   name.requireNonNull("name");
   summary.requireNonNull("summary");
   source.requireNonNull("source");
   mData->dName    = name;
   mData->dSummary = summary;
   mData->dSource  = source;
}

Sample::Sample(snull) : Object(null), mData(null) {
}

Sample::~Sample() = default;

String Sample::name() const {
   return(mData->dName);
}

String Sample::summary() const {
   return(mData->dSummary);
}

String Sample::source() const {
   return(mData->dSource);
}

sbool Sample::equals(const Object& other) const {
   const Sample *that = Objects::getEqualsPointer(this, other);

   if (that == null || isNull() || that->isNull()) {
      return(that != null && isNull() == that->isNull());
   }
   return(mData->dName.equals(that->mData->dName) && mData->dSource.equals(that->mData->dSource));
}

HashCode Sample::hashCode() const {
   if (isNull()) {
      return(HashCode::ZERO);
   }
   return(HashCode::of(mData->dName, mData->dSource));
}

String Sample::toString() const {
   return(isNull() ? "null"_s : mData->dName);
}

sbool Sample::isNull() const {
   return(!mData);
}
} // namespace com::example::svgplayground
