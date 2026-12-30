/*
 * Runnable guide for XmlMapper reflection annotations.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/xml/mapper/Person.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/time/TimeZone.hpp"
#include "com/srishticpp/xml/XmlMapper.hpp"

using com::srishticpp::collection::ArrayList;
using com::srishticpp::xml::XmlMapper;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;

namespace com::example::xml::mapper {

/**
 * @brief Runnable guide to reflection-driven XML mapping with XmlMapper.
 *
 * Person (with its PersonStatus and AccessCodeConverter) is described once, in
 * Person.reflect.cpp; XmlMapper reads and writes it from that description.
 */
class MapperGuide {
public:
   static void main(sunused const Array<String>& args) {
      showDeserialization();
      showSerialization();
      showDefaultsAndAliasInput();
   }

private:

   /**
    * @brief Reads XML written with an attribute, an alias, formats and a converted access code into a Person.
    */
   static void showDeserialization() {
      const String input =
         R"(<person id="u-001">)"
         R"(<fullName>Ada Lovelace</fullName>)"
         R"(<age>36</age>)"
         R"(<date-of-birth>1815-12-10</date-of-birth>)"
         R"(<joining-date>1843-07-01 09:30:00</joining-date>)"
         R"(<access-code>EMP-ADA</access-code>)"
         R"(<tag>math</tag><tag>engine</tag>)"
         R"(</person>)"_s;

      Person person = XmlMapper::fromXml<Person>(input);

      System::out.println("fromXml name = "_s + person.getFullName());
      System::out.println("fromXml age = "_s + person.getAge());
      System::out.println("fromXml birth year = "_s + person.getDateOfBirth().getYear());
      System::out.println("fromXml joining hour = "_s + person.getJoiningDate().getHour());
      System::out.println("fromXml access code = "_s + person.getAccessCode());
      System::out.println("fromXml tags = "_s + person.getTags().size());
   }

   /**
    * @brief Writes a fully populated Person as XML.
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

      System::out.println("toXml = "_s + XmlMapper::toXml(person));
   }

   /**
    * @brief Reads a sparse document: missing elements take their reflected defaults.
    */
   static void showDefaultsAndAliasInput() {
      const String input =
         R"(<person id="u-003">)"
         R"(<full-name>Alan Turing</full-name>)"
         R"(<age>41</age>)"
         R"(</person>)"_s;

      Person person = XmlMapper::fromXml<Person>(input);

      System::out.println("default age = "_s + person.getAge());
      System::out.println("default birth year = "_s + person.getDateOfBirth().getYear());
      System::out.println("default toXml = "_s + XmlMapper::toXml(person));
   }
};
} // namespace com::example::xml::mapper

SRISHTI_MAIN(com::example::xml::mapper::MapperGuide)
