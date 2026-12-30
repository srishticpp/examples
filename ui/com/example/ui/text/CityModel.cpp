// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the rows of InputValidationDemo's editable table.
#include "com/example/ui/text/CityModel.hpp"

#include "com/srishticpp/lang/Objects.hpp"

namespace com::example::ui::text {

CityModel::CityModel() : mData(SafePointer<Data>::create()) {
   add("Hyderabad"_s, "42"_s, "(040) 234-5678"_s);
   add("Hubli"_s, "17"_s, "(083) 622-0000"_s);
   add("Mumbai"_s, "88"_s, "(022) 266-1234"_s);
}

CityModel::CityModel(snull) : Object(null), mData(null) {
}

sint CityModel::rowCount() const {
   return(mData->dNames.size());
}

sint CityModel::columnCount() const {
   return(3_si);
}

String CityModel::columnName(sint column) const {
   return(column == 0_si ? "City"_s : column == 1_si ? "Share %"_s : "Phone"_s);
}

String CityModel::get(sint row, sint column) const {
   return(column == 0_si ? mData->dNames[row] : column == 1_si ? mData->dShares[row] :
          mData->dPhones[row]);
}

sbool CityModel::put(sint row, sint column, const String& text) {
   if (column == 0_si) {
      mData->dNames[row] = text;
   } else if (column == 1_si) {
      mData->dShares[row] = text;
   } else {
      mData->dPhones[row] = text;
   }
   return(true);
}

sbool CityModel::isNull() const {
   return(!mData);
}

sbool CityModel::equals(const Object& other) const {
   const CityModel *that = Objects::getEqualsPointer(this, other);

   return(that != null && mData.getPointer() == that->mData.getPointer());
}

HashCode CityModel::hashCode() const {
   return(isNull() ? HashCode::ZERO : mData.hashCode());
}

String CityModel::toString() const {
   return(isNull() ? String::NULLSTR : "CityModel"_s);
}

void CityModel::add(const String& name, const String& share, const String& phone) {
   mData->dNames.add(name);
   mData->dShares.add(share);
   mData->dPhones.add(phone);
}
} // namespace com::example::ui::text
