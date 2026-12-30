// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: LevelMeter's reflection -- the same SR_CLASS and SA_Ui* annotations the framework's controls carry.

#include "com/example/uimarkup/validator/LevelMeter.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// A tag in cpp:com::example::uimarkup::validator. level is applied after segments, which it is checked against.
SR_CLASS(::com::example::uimarkup::validator::LevelMeter,
   SR_CLASS_ANNOTATIONS(
      SA_UiTag()
   ),
   SR_BASE(::com::srishticpp::ui::control::Control),
   SR_PROPERTY(level, setLevel,
      SA_UiProperty(),
      SA_UiDefault(0_si),
      SA_UiAfter("segments")
   ),
   SR_PROPERTY(segments, setSegments,
      SA_UiProperty(),
      SA_UiDefault(8_si)
   )
);
