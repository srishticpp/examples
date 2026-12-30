# Srishti UI: the PDF Playground. Laid out as a Java application is -- every class a header and
# a source side by side in its package folder, com/example/pdfplayground/, with this directory as the
# include root -- and built as one desktop UI example, UiPdfPlayground.
srishti_ui_example(UiPdfPlayground
  com/example/pdfplayground/BookmarkCell.cpp
  com/example/pdfplayground/DocumentEditor.cpp
  com/example/pdfplayground/DocumentReport.cpp
  com/example/pdfplayground/GuidePages.cpp
  com/example/pdfplayground/Navigator.cpp
  com/example/pdfplayground/PdfPlayground.cpp
  com/example/pdfplayground/PlaygroundView.cpp
  com/example/pdfplayground/PlaygroundWindow.cpp
  com/example/pdfplayground/SampleDocument.cpp
  com/example/pdfplayground/Session.cpp)
# The sample document checked on its own, with no window: a console program
# that makes it, loads it again and exits 1 at the first expectation that fails.
# Built only beside the window, so a platform without the desktop UI builds neither.
if(TARGET UiPdfPlayground)
  srishti_example(UiPdfPlaygroundSampleCheck
    com/example/pdfplayground/SampleDocumentCheck.cpp
    com/example/pdfplayground/DocumentEditor.cpp
    com/example/pdfplayground/DocumentReport.cpp
    com/example/pdfplayground/GuidePages.cpp
    com/example/pdfplayground/SampleDocument.cpp)
endif()
