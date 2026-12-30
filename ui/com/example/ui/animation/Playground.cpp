// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Playground: the animation playground's shared state, one field per control and per measure of the run.
#include "com/example/ui/animation/Playground.hpp"

namespace com::example::ui::animation {

struct Playground::Data {
   SafePointer<Preview>               dPreview;
   SafePointer<TabView>               dTabs;
   SafePointer<Slider>                dTimeline;
   SafePointer<Slider>                dDuration;
   SafePointer<Slider>                dStiffness;
   SafePointer<Slider>                dDamping;
   SafePointer<ComboBox<String> >     dEasing;
   SafePointer<ComboBox<String> >     dCrowdSize;
   SafePointer<CheckBox>              dRepeat;
   SafePointer<CheckBox>              dAlternate;
   SafePointer<Label>                 dTimelineCaption;
   SafePointer<Label>                 dDurationCaption;
   SafePointer<Label>                 dSpringCaption;
   SafePointer<Label>                 dStatus;
   WeakPointer<Button>                dPause;
   WeakPointer<Button>                dRetarget;
   SafePointer<NumericField>          dDurationField;
   DynamicArray<SafePointer<Button> > dPresets;
   SafePointer<ComboBox<String> >     dShape;
   SafePointer<ComboBox<String> >     dColour;
   SafePointer<ComboBox<String> >     dMotion;
   SafePointer<Slider>                dSize;
   SafePointer<Label>                 dSizeCaption;
   SafePointer<Label>                 dTimelineHint;
   SafePointer<ExpansionPanel>        dAdvanced;
   SafePointer<Label>                 dValueField;
   SafePointer<Label>                 dElapsedField;
   SafePointer<Label>                 dProgressField;
   SafePointer<Label>                 dEasedField;
   SafePointer<Label>                 dFrameField;
   SafePointer<Label>                 dRateField;
   SafePointer<Label>                 dLateField;
   DynamicArray<String>               dLog;
   DynamicArray<SafePointer<Label> >  dLogLines;
   slong                              dLogOrigin{ 0_sl };
   DynamicArray<Animation>            dParts;
   Timeline                           dTimelineRun{ null };
   Animation                          dClock{ null };
   sbool                              dClockTheRun{ false };
   sdouble                            dScrubbed{ -1.0_sd };
   String                             dValue{ "0.000"_s };
   sdouble                            dEased{ 0.0_sd };
   DynamicArray<Point>                dCrowdAt;
   FrameStats                         dStats;
   slong                              dStartNanos{ 0_sl };
   slong                              dPausedAtNanos{ 0_sl };
   slong                              dPausedNanos{ 0_sl };
   sbool                              dPaused{ false };
   slong                              dTotalMillis{ 0_sl };
   sbool                              dRepeating{ false };
   sbool                              dSyncing{ false };
};

Playground::Playground() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

Playground::Playground(snull) : DefaultObject(null), mData(null) {
}

Playground::~Playground() = default;

sbool Playground::isNull() const {
   return(!mData);
}

SafePointer<Preview> Playground::getPreview() const {
   return(mData->dPreview);
}

void Playground::setPreview(SafePointer<Preview> value) {
   mData->dPreview = value;
}

SafePointer<TabView> Playground::getTabs() const {
   return(mData->dTabs);
}

void Playground::setTabs(SafePointer<TabView> value) {
   mData->dTabs = value;
}

SafePointer<Slider> Playground::getTimeline() const {
   return(mData->dTimeline);
}

void Playground::setTimeline(SafePointer<Slider> value) {
   mData->dTimeline = value;
}

SafePointer<Slider> Playground::getDuration() const {
   return(mData->dDuration);
}

void Playground::setDuration(SafePointer<Slider> value) {
   mData->dDuration = value;
}

SafePointer<Slider> Playground::getStiffness() const {
   return(mData->dStiffness);
}

void Playground::setStiffness(SafePointer<Slider> value) {
   mData->dStiffness = value;
}

SafePointer<Slider> Playground::getDamping() const {
   return(mData->dDamping);
}

void Playground::setDamping(SafePointer<Slider> value) {
   mData->dDamping = value;
}

SafePointer<ComboBox<String> > Playground::getEasing() const {
   return(mData->dEasing);
}

void Playground::setEasing(SafePointer<ComboBox<String> > value) {
   mData->dEasing = value;
}

SafePointer<ComboBox<String> > Playground::getCrowdSize() const {
   return(mData->dCrowdSize);
}

void Playground::setCrowdSize(SafePointer<ComboBox<String> > value) {
   mData->dCrowdSize = value;
}

SafePointer<CheckBox> Playground::getRepeat() const {
   return(mData->dRepeat);
}

void Playground::setRepeat(SafePointer<CheckBox> value) {
   mData->dRepeat = value;
}

SafePointer<CheckBox> Playground::getAlternate() const {
   return(mData->dAlternate);
}

void Playground::setAlternate(SafePointer<CheckBox> value) {
   mData->dAlternate = value;
}

SafePointer<Label> Playground::getTimelineCaption() const {
   return(mData->dTimelineCaption);
}

void Playground::setTimelineCaption(SafePointer<Label> value) {
   mData->dTimelineCaption = value;
}

SafePointer<Label> Playground::getDurationCaption() const {
   return(mData->dDurationCaption);
}

void Playground::setDurationCaption(SafePointer<Label> value) {
   mData->dDurationCaption = value;
}

SafePointer<Label> Playground::getSpringCaption() const {
   return(mData->dSpringCaption);
}

void Playground::setSpringCaption(SafePointer<Label> value) {
   mData->dSpringCaption = value;
}

SafePointer<Label> Playground::getStatus() const {
   return(mData->dStatus);
}

void Playground::setStatus(SafePointer<Label> value) {
   mData->dStatus = value;
}

WeakPointer<Button> Playground::getPause() const {
   return(mData->dPause);
}

void Playground::setPause(WeakPointer<Button> value) {
   mData->dPause = value;
}

WeakPointer<Button> Playground::getRetarget() const {
   return(mData->dRetarget);
}

void Playground::setRetarget(WeakPointer<Button> value) {
   mData->dRetarget = value;
}

SafePointer<NumericField> Playground::getDurationField() const {
   return(mData->dDurationField);
}

void Playground::setDurationField(SafePointer<NumericField> value) {
   mData->dDurationField = value;
}

DynamicArray<SafePointer<Button> > Playground::getPresets() const {
   return(mData->dPresets);
}

void Playground::setPresets(DynamicArray<SafePointer<Button> > value) {
   mData->dPresets = value;
}

SafePointer<ComboBox<String> > Playground::getShape() const {
   return(mData->dShape);
}

void Playground::setShape(SafePointer<ComboBox<String> > value) {
   mData->dShape = value;
}

SafePointer<ComboBox<String> > Playground::getColour() const {
   return(mData->dColour);
}

void Playground::setColour(SafePointer<ComboBox<String> > value) {
   mData->dColour = value;
}

SafePointer<ComboBox<String> > Playground::getMotion() const {
   return(mData->dMotion);
}

void Playground::setMotion(SafePointer<ComboBox<String> > value) {
   mData->dMotion = value;
}

SafePointer<Slider> Playground::getSize() const {
   return(mData->dSize);
}

void Playground::setSize(SafePointer<Slider> value) {
   mData->dSize = value;
}

SafePointer<Label> Playground::getSizeCaption() const {
   return(mData->dSizeCaption);
}

void Playground::setSizeCaption(SafePointer<Label> value) {
   mData->dSizeCaption = value;
}

SafePointer<Label> Playground::getTimelineHint() const {
   return(mData->dTimelineHint);
}

void Playground::setTimelineHint(SafePointer<Label> value) {
   mData->dTimelineHint = value;
}

SafePointer<ExpansionPanel> Playground::getAdvanced() const {
   return(mData->dAdvanced);
}

void Playground::setAdvanced(SafePointer<ExpansionPanel> value) {
   mData->dAdvanced = value;
}

SafePointer<Label> Playground::getValueField() const {
   return(mData->dValueField);
}

void Playground::setValueField(SafePointer<Label> value) {
   mData->dValueField = value;
}

SafePointer<Label> Playground::getElapsedField() const {
   return(mData->dElapsedField);
}

void Playground::setElapsedField(SafePointer<Label> value) {
   mData->dElapsedField = value;
}

SafePointer<Label> Playground::getProgressField() const {
   return(mData->dProgressField);
}

void Playground::setProgressField(SafePointer<Label> value) {
   mData->dProgressField = value;
}

SafePointer<Label> Playground::getEasedField() const {
   return(mData->dEasedField);
}

void Playground::setEasedField(SafePointer<Label> value) {
   mData->dEasedField = value;
}

SafePointer<Label> Playground::getFrameField() const {
   return(mData->dFrameField);
}

void Playground::setFrameField(SafePointer<Label> value) {
   mData->dFrameField = value;
}

SafePointer<Label> Playground::getRateField() const {
   return(mData->dRateField);
}

void Playground::setRateField(SafePointer<Label> value) {
   mData->dRateField = value;
}

SafePointer<Label> Playground::getLateField() const {
   return(mData->dLateField);
}

void Playground::setLateField(SafePointer<Label> value) {
   mData->dLateField = value;
}

DynamicArray<String> Playground::getLog() const {
   return(mData->dLog);
}

void Playground::setLog(DynamicArray<String> value) {
   mData->dLog = value;
}

DynamicArray<SafePointer<Label> > Playground::getLogLines() const {
   return(mData->dLogLines);
}

void Playground::setLogLines(DynamicArray<SafePointer<Label> > value) {
   mData->dLogLines = value;
}

slong Playground::getLogOrigin() const {
   return(mData->dLogOrigin);
}

void Playground::setLogOrigin(slong value) {
   mData->dLogOrigin = value;
}

DynamicArray<Animation> Playground::getParts() const {
   return(mData->dParts);
}

void Playground::setParts(DynamicArray<Animation> value) {
   mData->dParts = value;
}

Timeline Playground::getTimelineRun() const {
   return(mData->dTimelineRun);
}

void Playground::setTimelineRun(Timeline value) {
   mData->dTimelineRun = value;
}

Animation Playground::getClock() const {
   return(mData->dClock);
}

void Playground::setClock(Animation value) {
   mData->dClock = value;
}

sbool Playground::isClockTheRun() const {
   return(mData->dClockTheRun);
}

void Playground::setClockTheRun(sbool value) {
   mData->dClockTheRun = value;
}

sdouble Playground::getScrubbed() const {
   return(mData->dScrubbed);
}

void Playground::setScrubbed(sdouble value) {
   mData->dScrubbed = value;
}

String Playground::getValue() const {
   return(mData->dValue);
}

void Playground::setValue(const String& value) {
   mData->dValue = value;
}

sdouble Playground::getEased() const {
   return(mData->dEased);
}

void Playground::setEased(sdouble value) {
   mData->dEased = value;
}

DynamicArray<Point> Playground::getCrowdAt() const {
   return(mData->dCrowdAt);
}

void Playground::setCrowdAt(DynamicArray<Point> value) {
   mData->dCrowdAt = value;
}

FrameStats Playground::getStats() const {
   return(mData->dStats);
}

void Playground::setStats(FrameStats value) {
   mData->dStats = value;
}

slong Playground::getStartNanos() const {
   return(mData->dStartNanos);
}

void Playground::setStartNanos(slong value) {
   mData->dStartNanos = value;
}

slong Playground::getPausedAtNanos() const {
   return(mData->dPausedAtNanos);
}

void Playground::setPausedAtNanos(slong value) {
   mData->dPausedAtNanos = value;
}

slong Playground::getPausedNanos() const {
   return(mData->dPausedNanos);
}

void Playground::setPausedNanos(slong value) {
   mData->dPausedNanos = value;
}

sbool Playground::isPaused() const {
   return(mData->dPaused);
}

void Playground::setPaused(sbool value) {
   mData->dPaused = value;
}

slong Playground::getTotalMillis() const {
   return(mData->dTotalMillis);
}

void Playground::setTotalMillis(slong value) {
   mData->dTotalMillis = value;
}

sbool Playground::isRepeating() const {
   return(mData->dRepeating);
}

void Playground::setRepeating(sbool value) {
   mData->dRepeating = value;
}

sbool Playground::isSyncing() const {
   return(mData->dSyncing);
}

void Playground::setSyncing(sbool value) {
   mData->dSyncing = value;
}
} // namespace com::example::ui::animation
