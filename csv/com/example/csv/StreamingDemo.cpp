// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti CSV: parse named columns and print a new RFC 4180 document.
#include "com/srishticpp/csv/CsvFormat.hpp"
#include "com/srishticpp/csv/CsvParser.hpp"
#include "com/srishticpp/csv/CsvPrinter.hpp"
#include "com/srishticpp/io/StringWriter.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::csv;
using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;

namespace com::example::csv {

class StreamingDemo {
public:
   static void main(sunused const Array<String>& args) {
      CsvFormat format = CsvFormat::RFC4180().builder().setHeader().build();
      CsvParser parser = CsvParser::parse(
         "Id,Name\r\n101,Ada\r\n102,Linus\r\n"_s, format);

      for (const CsvRecord& record : parser) {
         System::out.println(record.get("Name"_s));
      }

      SafePointer<StringWriter> writer = SafePointer<StringWriter>::create();
      CsvPrinter printer(writer, CsvFormat::RFC4180());
      printer.printRecord("Id"_s, "Name"_s);
      printer.printRecord("201"_s, "Grace, Hopper"_s);
      System::out.println(writer->toString());
   }
};
} // namespace com::example::csv

SRISHTI_MAIN(com::example::csv::StreamingDemo)
