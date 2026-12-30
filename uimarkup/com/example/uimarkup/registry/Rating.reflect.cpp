// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: Rating's reflection -- the same SR_CLASS and SA_Ui* annotations the framework's controls carry.

#include "com/example/uimarkup/registry/Rating.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// Rating.hpp includes Control.hpp, and that is all of Control this file needs: SR_BASE names it, and its reflection
// is registered by the framework -- an application never registers a framework class.
// A tag in cpp:com::example::uimarkup::registry. stars is registered first but applied after maximum, which it is
// checked against: SA_UiAfter says so, and the order a document writes the two in never matters.
SR_CLASS(::com::example::uimarkup::registry::Rating,
   SR_CLASS_ANNOTATIONS(
      SA_UiTag()
   ),
   SR_BASE(::com::srishticpp::ui::control::Control),
   SR_PROPERTY(stars, setStars,
      SA_UiProperty(),
      SA_UiDefault(0_si),
      SA_UiAfter("maximum")
   ),
   SR_PROPERTY(maximum, setMaximum,
      SA_UiProperty(),
      SA_UiDefault(5_si)
   )
);
