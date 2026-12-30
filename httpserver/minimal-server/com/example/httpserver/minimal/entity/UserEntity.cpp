// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/entity/UserEntity.hpp"

namespace com::example::httpserver::minimal::entity {

struct UserEntity::Data {
   slong  dId { 0_sl };
   String dName;
   String dRole;
};

UserEntity::UserEntity() : mData(SafePointer<Data>::create()) {
}

UserEntity::UserEntity(snull) : DefaultObject(null), mData(null) {
}

UserEntity::~UserEntity() = default;

slong UserEntity::getId() const {
   return(mData->dId);
}

void UserEntity::setId(slong value) {
   mData->dId = value;
}

String UserEntity::getName() const {
   return(mData->dName);
}

void UserEntity::setName(const String& value) {
   mData->dName = value;
}

String UserEntity::getRole() const {
   return(mData->dRole);
}

void UserEntity::setRole(const String& value) {
   mData->dRole = value;
}
} // namespace com::example::httpserver::minimal::entity
