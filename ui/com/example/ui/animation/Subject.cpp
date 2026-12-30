// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Subject: the moving shape's properties, copied as a value so each frame changes its own copy.
#include "com/example/ui/animation/Subject.hpp"

#include "com/example/ui/animation/Stage.hpp"

namespace com::example::ui::animation {

struct Subject::Data {
   sdouble dAlong{ 0.0_sd };
   sdouble dOpacity{ 1.0_sd };
   sdouble dScale{ 1.0_sd };
   sdouble dAngle{ 0.0_sd };
   Color   dTint{ Color::of(0.15_sd, 0.45_sd, 0.95_sd) };
   Point   dAt{ null };
   sint    dShape{ 0_si };
   sdouble dSize{ Stage::BOX };
   sint    dMotion{ 0_si };
};

Subject::Subject() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

Subject::Subject(snull) : DefaultObject(null), mData(null) {
}

Subject::Subject(const Subject& other)
   : Object(other), DefaultObject(other),
   mData(other.mData.isNull() ? null : SafePointer<Data>::create(other.mData.get())) {
}

Subject& Subject::operator=(const Subject& other) {
   if (this != &other) {
      DefaultObject::operator=(other);
      mData = other.mData.isNull() ? SafePointer<Data>(null) : SafePointer<Data>::create(other.mData.get());
   }
   return(*this);
}

Subject::~Subject() = default;

sbool Subject::isNull() const {
   return(!mData);
}

sdouble Subject::getAlong() const {
   return(mData->dAlong);
}

void Subject::setAlong(sdouble value) {
   mData->dAlong = value;
}

sdouble Subject::getOpacity() const {
   return(mData->dOpacity);
}

void Subject::setOpacity(sdouble value) {
   mData->dOpacity = value;
}

sdouble Subject::getScale() const {
   return(mData->dScale);
}

void Subject::setScale(sdouble value) {
   mData->dScale = value;
}

sdouble Subject::getAngle() const {
   return(mData->dAngle);
}

void Subject::setAngle(sdouble value) {
   mData->dAngle = value;
}

Color Subject::getTint() const {
   return(mData->dTint);
}

void Subject::setTint(Color value) {
   mData->dTint = value;
}

Point Subject::getAt() const {
   return(mData->dAt);
}

void Subject::setAt(Point value) {
   mData->dAt = value;
}

sint Subject::getShape() const {
   return(mData->dShape);
}

void Subject::setShape(sint value) {
   mData->dShape = value;
}

sdouble Subject::getSize() const {
   return(mData->dSize);
}

void Subject::setSize(sdouble value) {
   mData->dSize = value;
}

sint Subject::getMotion() const {
   return(mData->dMotion);
}

void Subject::setMotion(sint value) {
   mData->dMotion = value;
}
} // namespace com::example::ui::animation
