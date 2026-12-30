// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/bean/UserBean.hpp"

namespace com::example::httpserver::minimal::bean {

struct UserBean::Data {
   slong  dId{ 0_sl };
   String dName;
   String dRole;
};

UserBean::UserBean() : mData(SafePointer<Data>::create()) {
}

UserBean::UserBean(snull) : DefaultObject(null), mData(null) {
}

UserBean::~UserBean() = default;

UserBean UserBean::populateBean(const UserEntity& entity) {
   UserBean bean;

   bean.setId(entity.getId());
   bean.setName(entity.getName());
   bean.setRole(entity.getRole());
   return(bean);
}

UserEntity UserBean::getEntity() const {
   this->requireNonNull();
   UserEntity entity;

   entity.setId(getId());
   entity.setName(getName());
   entity.setRole(getRole());
   return(entity);
}

slong UserBean::getId() const {
   return(mData->dId);
}

void UserBean::setId(slong value) {
   mData->dId = value;
}

String UserBean::getName() const {
   return(mData->dName);
}

void UserBean::setName(const String& value) {
   mData->dName = value;
}

String UserBean::getRole() const {
   return(mData->dRole);
}

void UserBean::setRole(const String& value) {
   mData->dRole = value;
}
}  // namespace com::example::httpserver::minimal::bean
