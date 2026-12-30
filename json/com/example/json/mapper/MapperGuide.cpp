/*
 * Runnable guide for JsonMapper reflection annotations.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/json/mapper/Person.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonMapper.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/time/TimeZone.hpp"

using com::srishticpp::collection::ArrayList;
using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;

namespace com::example::json::mapper {

/**
 * @brief Runnable guide to reflection-driven JSON mapping with JsonMapper.
 *
 * Person (with its PersonStatus and AccessCodeConverter) is described once, in
 * Person.reflect.cpp; JsonMapper reads and writes it from that description.
 */
class MapperGuide {
public:
   static void main(sunused const Array<String>& args) {
      showDeserialization();
      showSerialization();
      showDefaultsAndIncludePolicy();
   }

private:

   /**
    * @brief Reads JSON written with aliases, formats and a converted access code into a Person.
    */
   static void showDeserialization() {
      const String input =
         R"({"id":"u-001","fullName":"Ada Lovelace","age":36,)"
         R"("date_of_birth":"1815-12-10","joining_date":"1843-07-01 09:30:00",)"
         R"("access_code":"EMP-ADA","tags":["math","engine"]})"_s;

      Person person = JsonMapper::fromJson<Person>(input);

      System::out.println("fromJson name = "_s + person.getFullName());
      System::out.println("fromJson age = "_s + person.getAge());
      System::out.println("fromJson birth year = "_s + person.getDateOfBirth().getYear());
      System::out.println("fromJson joining hour = "_s + person.getJoiningDate().getHour());
      System::out.println("fromJson access code = "_s + person.getAccessCode());
      System::out.println("fromJson tags = "_s + person.getTags().size());
   }

   /**
    * @brief Writes a fully populated Person, showing property order, formats and the converter.
    */
   static void showSerialization() {
      Person            person("u-002"_s, "Grace Hopper"_s, 85_si);
      ArrayList<String> tags;

      person.setStatus(PersonStatus::DISABLED);
      person.setDateOfBirth(Date::of(1906_si, 12_si, 9_si, TimeZone::utc()));
      person.setJoiningDate(Date::of(1943_si, 7_si, 1_si, 8_si, 45_si, 0_si, TimeZone::utc()));
      person.setAccessCode("GH-85"_s);
      tags.add("compiler"_s);
      tags.add("navy"_s);
      person.setTags(tags);

      System::out.println("toJson = "_s + JsonMapper::toJson(person));
   }

   /**
    * @brief Reads a minimal document: missing properties take their declared defaults, and
    *        NON_NULL / NON_EMPTY properties are left out when written back.
    */
   static void showDefaultsAndIncludePolicy() {
      const String input = R"({"id":"u-003","full_name":"Alan Turing","age":41})"_s;

      Person person = JsonMapper::fromJson<Person>(input);

      System::out.println("default age = "_s + person.getAge());
      System::out.println("default birth year = "_s + person.getDateOfBirth().getYear());
      System::out.println("default toJson = "_s + Json::stringify(JsonMapper::toJsonElement(person)));
   }
};
} // namespace com::example::json::mapper

SRISHTI_MAIN(com::example::json::mapper::MapperGuide)
