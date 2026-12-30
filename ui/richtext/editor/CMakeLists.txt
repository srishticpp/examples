# Srishti UI: the Rich Text Editor. Laid out as a Java application is -- every class a header and
# a source side by side in its package folder, com/example/richtexteditor/, with this directory as the
# include root -- and built as one desktop UI example, UiRichTextEditor.
srishti_ui_example(UiRichTextEditor
  com/example/richtexteditor/DocumentFiles.cpp
  com/example/richtexteditor/EditorView.cpp
  com/example/richtexteditor/EditorWindow.cpp
  com/example/richtexteditor/HtmlPane.cpp
  com/example/richtexteditor/MarkdownPane.cpp
  com/example/richtexteditor/OutlineDrawer.cpp
  com/example/richtexteditor/OutlineScrim.cpp
  com/example/richtexteditor/RecoveryCopy.cpp
  com/example/richtexteditor/RibbonPanel.cpp
  com/example/richtexteditor/RichTextEditorApp.cpp
  com/example/richtexteditor/SampleDocument.cpp
  com/example/richtexteditor/SdocPane.cpp
  com/example/richtexteditor/StyleReport.cpp)
# The recovery copy checked on its own, in a temporary directory of its own:
# a console program that exits 1 at the first expectation that fails.
# Built only beside the window, so a platform without the desktop UI builds neither.
if(TARGET UiRichTextEditor)
  srishti_example(UiRichTextEditorRecoveryCheck
    com/example/richtexteditor/RecoveryCopyCheck.cpp
    com/example/richtexteditor/RecoveryCopy.cpp)
endif()
