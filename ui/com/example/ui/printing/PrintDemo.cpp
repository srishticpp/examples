// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a report printed, previewed, set up, and saved as a PDF.
//
// A Printable paints pages on a Canvas whose unit is the point; a PrintJob
// binds it to a title and a page setup. The same job goes to the platform's
// print panel, to the framework's preview, and to PdfPrinter, which writes
// it as a PDF with its text as text. Page Setup edits the job's page, and the
// report lays itself out again on whatever page comes back.
#include "com/example/ui/printing/Printing.hpp"
#include "com/example/ui/printing/Report.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::io;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::print;

namespace com::example::ui::printing {

/** @brief Prints, previews, sets up and saves as PDF one report job. */
class PrintDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Printing"_s);
      // The job: the report on the reader's default paper, held where the buttons can replace its page.
      SafePointer<Report>   report = SafePointer<Report>::create();
      SafePointer<PrintJob> job    = SafePointer<PrintJob>::create(
         "Quarterly report"_s, SafePointer<Printable>(report), PageSetup::defaultFor(Locale::getDefault()));

      shell->setSubtitle("One job: printed, previewed, set up, and saved as a PDF"_s);
      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      SafePointer<Label>      pages = SafePointer<Label>::create(describe(job.get()));
      SafePointer<WrapLayout> row   = SafePointer<WrapLayout>::create(10.0_sd, 8.0_sd);

      row->addChild(button("Print"_s, [shell, job]() mutable {
            Printing::answer(shell, "Print"_s, Printer::print(shell->window(), job.get()),
                             Function<String(Boolean)>([](Boolean printed) {
               return(printed.boolValue() ? "sent to the printer"_s : "cancelled"_s);
            }));
         }));
      row->addChild(button("Preview"_s, [shell, job]() mutable {
            Printing::answer(shell, "Preview"_s, Printer::showPrintPreview(shell->window(), job.get()),
                             Function<String(Boolean)>([](Boolean printed) {
               return(printed.boolValue() ? "printed from the preview"_s : "closed"_s);
            }));
         }));
      row->addChild(button("Page Setup"_s, [shell, job, pages]() mutable {
            // The page chosen replaces the job's: a job is a value, so the window keeps the new one.
            EventQueue owner = EventQueue::current();

            Printing::answer(shell, "Page Setup"_s, Printer::showPageSetupDialog(shell->window(), job->pageSetup()),
                             Function<String(PageSetup)>([job, pages, owner](PageSetup chosen) mutable {
               if (chosen.isNull()) {
                  return("cancelled"_s);
               }
               owner.invokeLater(Function<void()>([job, pages, chosen]() mutable {
                  job.get() = job->withPageSetup(chosen);
                  pages->setText(describe(job.get()));
               }));
               return(chosen.toString());
            }));
         }));
      row->addChild(button("Print Window"_s, [shell, job]() mutable {
            // The screen itself: the window's content as a one-page job, set on the report's paper so it lands
            // at the margins' corner of a printer's page rather than on paper of its own size.
            const PrintJob screen = PrintJob::ofWindow(shell->window()).withPageSetup(job->pageSetup());

            Printing::answer(shell, "Print Window"_s, Printer::print(shell->window(), screen),
                             Function<String(Boolean)>([](Boolean printed) {
               return(printed.boolValue() ? "sent to the printer"_s : "cancelled"_s);
            }));
         }));
      row->addChild(button("Save as PDF"_s, [shell, job]() mutable {
            // Where to save is the reader's choice: the platform's save dialog, then the PDF written on the UI
            // thread, where the job's pages are painted.
            const FileDialogRequest request(FileDialogMode::SAVE_FILE, "Save as PDF"_s, File(null),
                                            "quarterly-report.pdf"_s);
            EventQueue owner = EventQueue::current();

            Printing::answer(shell, "Save as PDF"_s, FileDialog::show(shell->window(), request),
                             Function<String(FileDialogResult)>([shell, job, owner](FileDialogResult result)
                                                                mutable {
               if (!result.isAccepted() || result.files().length() == 0_si) {
                  return("cancelled"_s);
               }
               const File file = result.files()[0_si];

               owner.invokeLater(Function<void()>([shell, job, file]() mutable {
                  PdfPrinter::write(job.get(), file);
                  shell->setStatusText("Save as PDF  ->  "_s + file.getAbsolutePath());
               }));
               return(file.getName());
            }));
         }));
      body->addChild(pages);
      body->addChild(row);
      shell->setContent(body);
      shell->setStatusText("Print, preview, or save the report; Page Setup changes its page"_s);
      // Tall enough for the preview and the page setup form: a framework dialog fits within its owner.
      shell->setCentredBounds(760.0_sd, 720.0_sd);
      shell->open();
   }

private:
   static String describe(const PrintJob& job) {
      const PageSetup page = job.pageSetup();

      return(String::format("{} pages on {} {}, {} by {} points"_s, job.pageCount(),
                            page.paperName().isEmpty() ? "custom paper"_s : page.paperName(),
                            page.orientation() == PageSetup::Orientation::LANDSCAPE ? "landscape"_s : "portrait"_s,
                            page.pageWidth(), page.pageHeight()));
   }

   static SafePointer<Component> button(const String& caption, Function<void()> pressed) {
      SafePointer<Button> made = SafePointer<Button>::create(caption);

      (void)made->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([pressed](SafePointer<Event>) mutable {
            pressed.apply();
         }));
      return(made);
   }
};
} // namespace com::example::ui::printing

SRISHTI_UI_MAIN(com::example::ui::printing::PrintDemo)
