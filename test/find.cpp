#include "find.h"
#include <QTest>
#include <QAction>
#include <QToolBar>
#include <QCheckBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include "../src/document_window.h"
#include "../src/find_dialog.h"

void TestFind::initTestCase()
{
}

void TestFind::cleanupTestCase()
{
}

void TestFind::init()
{
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    window = new MainWindow();
    window->Start("");
    window->show();
    QVERIFY(QTest::qWaitForWindowExposed(window));
}

void TestFind::cleanup()
{
    delete window;
}

//The find action opens a non-modal dialog with Ctrl+F; typing searches and reports the match count
void TestFind::testFindDialog()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->WaitTask(document->InsertString("ababcd", true));
    QCOMPARE(QString::fromStdU32String(document->ToText()), QString("ababcd"));

    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);
    QVERIFY(find_action->shortcut() == QKeySequence(QKeySequence::Find));
    find_action->trigger();

    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    QVERIFY(dialog->isVisible());
    QVERIFY(!dialog->isModal()); //the document stays editable while the dialog is open

    auto edit = dialog->findChild<QLineEdit*>("search_edit");
    QVERIFY(edit);
    edit->setText("ab");

    auto count = dialog->findChild<QLabel*>("search_count");
    QVERIFY(count);
    QTRY_COMPARE(count->text(), QString("1/2"));

    //a compact fixed-size window: not resizable, no minimize/maximize buttons
    QVERIFY(dialog->minimumSize() == dialog->maximumSize());
    QVERIFY(!(dialog->windowFlags() & Qt::WindowMaximizeButtonHint));
    QVERIFY(!(dialog->windowFlags() & Qt::WindowMinimizeButtonHint));
    QVERIFY(dialog->windowFlags() & Qt::WindowCloseButtonHint);
    //a tool window (NET::UTILITY on X11): KWin makes every transient dialog minimizable
    //(MWM hints are ignored), while a utility window is not minimizable and skips the taskbar
    QVERIFY((dialog->windowFlags() & Qt::WindowType_Mask) == Qt::Tool);

    //the find dialog contains no replace row
    QVERIFY(!dialog->IsReplaceMode());
    auto replace_edit = dialog->findChild<QLineEdit*>("replace_edit");
    QVERIFY(replace_edit);
    QVERIFY(!replace_edit->isVisible());
    //the close button is labelled, not a cross
    QVERIFY(dialog->findChild<QPushButton*>("close_button")->text() == "Close");

    //Escape closes the dialog and deactivates the search
    QTest::keyClick(dialog, Qt::Key_Escape);
    QVERIFY(!dialog->isVisible());
    uint found = 1, current = 1;
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            document->GetSearchState(found, current);
            return found == 0 && current == 0;
        }));
}

//The standard toolbar carries the find and replace buttons next to undo/redo
void TestFind::testFindToolbarButtons()
{
    auto toolbar = window->findChild<QToolBar*>("standard_toolbar");
    QVERIFY(toolbar);

    //the language change recreates the toolbars - find the actions through the toolbar itself
    QAction* find_button = nullptr;
    QAction* replace_button = nullptr;
    for (auto a : toolbar->actions())
    {
        if (a->objectName() == "find_action")
            find_button = a;
        if (a->objectName() == "replace_action")
            replace_button = a;
    }
    QVERIFY(find_button);
    QVERIFY(replace_button);

    //the buttons sit after paste, separated by a separator
    auto actions = toolbar->actions();
    int paste_pos = -1, find_pos = -1, replace_pos = -1, separator_pos = -1;
    for (int i = 0; i < actions.size(); ++i)
    {
        if (actions[i]->objectName() == "find_action")
            find_pos = i;
        if (actions[i]->objectName() == "replace_action")
            replace_pos = i;
        if (actions[i] == window->paste_action)
            paste_pos = i;
        if (actions[i]->isSeparator() && paste_pos >= 0 && find_pos < 0)
            separator_pos = i;
    }
    QVERIFY(paste_pos >= 0);
    QVERIFY(separator_pos == paste_pos + 1);
    QVERIFY(find_pos == separator_pos + 1);
    QVERIFY(replace_pos == find_pos + 1);

    //the buttons open the dialog in the corresponding mode
    find_button->trigger();
    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    QVERIFY(dialog->isVisible());
    QVERIFY(!dialog->IsReplaceMode());

    replace_button->trigger();
    QVERIFY(dialog->IsReplaceMode());
    QVERIFY(dialog->findChild<QLineEdit*>("replace_edit")->isVisible());
}

//The find dialog turns into the replace dialog when the replace action is triggered, and back
void TestFind::testFindReplaceMode()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->WaitTask(document->InsertString("ab", true));

    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);
    find_action->trigger();

    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    QVERIFY(dialog->isVisible());
    QVERIFY(!dialog->IsReplaceMode());
    QVERIFY(!dialog->findChild<QLineEdit*>("replace_edit")->isVisible());

    //Replace (menu action / Ctrl+H) replaces the find dialog with the replace dialog - the same single instance
    auto replace_action = window->findChild<QAction*>("replace_action");
    QVERIFY(replace_action);
    QVERIFY(replace_action->shortcut() == QKeySequence(QKeySequence::Replace));
    int find_height = dialog->height();
    replace_action->trigger();
    QVERIFY(dialog->IsReplaceMode());
    QVERIFY(dialog->findChild<QLineEdit*>("replace_edit")->isVisible());
    QVERIFY(window->findChildren<FindDialog*>().size() == 1);

    //the replace mode grows the dialog by its row only - the minimal height is kept
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            return dialog->height() > find_height;
        }));

    //the search keeps running while the dialog is in the replace mode
    dialog->findChild<QLineEdit*>("search_edit")->setText("ab");
    QTRY_COMPARE(dialog->findChild<QLabel*>("search_count")->text(), QString("1/1"));

    //Find switches the dialog back to the find mode
    find_action->trigger();
    QVERIFY(!dialog->IsReplaceMode());
    QVERIFY(!dialog->findChild<QLineEdit*>("replace_edit")->isVisible());
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            return dialog->height() == find_height;
        }));
}

//The whole word checkbox skips matches surrounded by word characters
void TestFind::testFindWholeWord()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->WaitTask(document->InsertString("cat catalog", true));

    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);
    find_action->trigger();

    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    auto edit = dialog->findChild<QLineEdit*>("search_edit");
    edit->setText("cat");

    auto count = dialog->findChild<QLabel*>("search_count");
    QVERIFY(count);
    QTRY_VERIFY2(count->text().endsWith("/2"), count->text().toUtf8().constData());

    //only the standalone occurrence stays a whole word
    auto whole_word = dialog->findChild<QCheckBox*>("match_whole_word");
    QVERIFY(whole_word);
    whole_word->setCheckState(Qt::Checked);
    QTRY_COMPARE(count->text(), QString("1/1"));
}

//The open dialog retargets to the current tab - the search acts on the new document
void TestFind::testFindTabSwitch()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->WaitTask(document->InsertString("ab", true));

    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);
    find_action->trigger();

    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    auto count = dialog->findChild<QLabel*>("search_count");
    QVERIFY(count);
    dialog->findChild<QLineEdit*>("search_edit")->setText("ab");
    QTRY_COMPARE(count->text(), QString("1/1"));

    //a new tab becomes current - the dialog follows it
    window->AddEditorTab("test", "test");
    QTest::qWait(300);
    auto new_document = window->GetCurrentDocument();
    QVERIFY(new_document && new_document != document);
    new_document->WaitTask(new_document->InsertString("abab", true));
    QTRY_COMPARE(count->text(), QString("1/2"));
}

//The next/previous buttons move the selection over the matches
void TestFind::testFindNavigation()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->WaitTask(document->InsertString("abab", true));

    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);
    find_action->trigger();

    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    auto edit = dialog->findChild<QLineEdit*>("search_edit");
    edit->setText("ab");

    uint found = 0, current = 0;
    document->GetSearchState(found, current);
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            document->GetSearchState(found, current);
            return found == 2;
        }));

    //the search itself has selected the first match, so the first click goes to the second one
    dialog->findChild<QPushButton*>("find_next_button")->click();
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            document->GetSearchState(found, current);
            return current == 1;
        }));

    //the second click wraps around to the first match
    dialog->findChild<QPushButton*>("find_next_button")->click();
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            document->GetSearchState(found, current);
            return current == 0;
        }));

    //backward from the first match wraps around to the last one
    dialog->findChild<QPushButton*>("find_prev_button")->click();
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            document->GetSearchState(found, current);
            return current == 1;
        }));

    //Enter and Shift+Enter in the search edit navigate from the keyboard
    auto search_edit = dialog->findChild<QLineEdit*>("search_edit");
    search_edit->setFocus();
    QTest::keyClick(search_edit, Qt::Key_Return);
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            document->GetSearchState(found, current);
            return current == 0;
        }));
    QTest::keyClick(search_edit, Qt::Key_Return, Qt::ShiftModifier);
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            document->GetSearchState(found, current);
            return current == 1;
        }));
}

//The match case checkbox switches between case-insensitive and case-sensitive search
void TestFind::testFindMatchCase()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->WaitTask(document->InsertString("Ab", true));

    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);
    find_action->trigger();

    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    auto edit = dialog->findChild<QLineEdit*>("search_edit");
    edit->setText("ab");

    auto count = dialog->findChild<QLabel*>("search_count");
    QVERIFY(count);
    QTRY_COMPARE(count->text(), QString("1/1"));

    auto match_case = dialog->findChild<QCheckBox*>("match_case");
    QVERIFY(match_case);
    match_case->setCheckState(Qt::Checked);
    QTRY_COMPARE(count->text(), QString("Not found"));
}

//Closing the dialog clears the search highlights
void TestFind::testFindClose()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->WaitTask(document->InsertString("ab", true));

    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);
    find_action->trigger();

    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    auto edit = dialog->findChild<QLineEdit*>("search_edit");
    edit->setText("ab");

    auto count = dialog->findChild<QLabel*>("search_count");
    QVERIFY(count);
    QTRY_COMPARE(count->text(), QString("1/1"));

    dialog->close(); //QDialog::closeEvent calls reject()
    QVERIFY(!dialog->isVisible());

    uint found = 1, current = 1;
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            document->GetSearchState(found, current);
            return found == 0 && current == 0;
        }));

    //closing the dialog returns the focus to the document
    DocumentWindow* wnd = (DocumentWindow*)window->ui->editor_tabs->currentWidget();
    QVERIFY(wnd);
    QTRY_VERIFY(wnd->document_widget->hasFocus());
}

//Closing the dialog clears the search in every open document, and the typed string must not
//reappear in tabs the user switches to or in documents opened afterwards
void TestFind::testFindCloseAllTabs()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->WaitTask(document->InsertString("ab", true));

    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);
    find_action->trigger();

    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    dialog->findChild<QLineEdit*>("search_edit")->setText("ab");
    auto count = dialog->findChild<QLabel*>("search_count");
    QVERIFY(count);
    QTRY_COMPARE(count->text(), QString("1/1"));

    //the open dialog carries the search into a second tab
    window->AddEditorTab("test", "test");
    QTest::qWait(300);
    auto second_document = window->GetCurrentDocument();
    QVERIFY(second_document && second_document != document);
    second_document->WaitTask(second_document->InsertString("abab", true));
    QTRY_COMPARE(count->text(), QString("1/2"));

    //closing the dialog clears the search in both documents
    dialog->close();
    QVERIFY(!dialog->isVisible());
    uint found = 1, current = 1;
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            document->GetSearchState(found, current);
            return found == 0 && current == 0;
        }));
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            second_document->GetSearchState(found, current);
            return found == 0 && current == 0;
        }));

    //switching back to the first tab must not resurrect the search string
    window->ui->editor_tabs->setCurrentIndex(0);
    QTest::qWait(300);
    document->GetSearchState(found, current);
    QCOMPARE(found, 0u);

    //a document opened after the close starts without the old highlights
    window->AddEditorTab("test2", "test2");
    QTest::qWait(300);
    auto third_document = window->GetCurrentDocument();
    QVERIFY(third_document && third_document != document && third_document != second_document);
    third_document->WaitTask(third_document->InsertString("abab", true));
    third_document->GetSearchState(found, current);
    QCOMPARE(found, 0u);
}

//Replace substitutes the current match, replace all covers the whole document; undo restores it in one step
void TestFind::testReplace()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->WaitTask(document->InsertString("abab", true));

    auto replace_action = window->findChild<QAction*>("replace_action");
    QVERIFY(replace_action);
    replace_action->trigger();

    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    QVERIFY(dialog->IsReplaceMode());
    auto edit = dialog->findChild<QLineEdit*>("search_edit");
    edit->setText("ab");

    auto count = dialog->findChild<QLabel*>("search_count");
    QVERIFY(count);
    QTRY_COMPARE(count->text(), QString("1/2"));

    //replace the first match - the second one is selected next
    auto replace_edit = dialog->findChild<QLineEdit*>("replace_edit");
    QVERIFY(replace_edit);
    QVERIFY(replace_edit->isVisible());
    replace_edit->setText("xy");
    dialog->findChild<QPushButton*>("replace_button")->click();
    QTRY_VERIFY(QString::fromStdU32String(document->ToText()) == "xyab");
    QTRY_COMPARE(count->text(), QString("1/1"));

    //Enter in the replace edit replaces the current match too
    replace_edit->setFocus();
    QTest::keyClick(replace_edit, Qt::Key_Return);
    QTRY_VERIFY(QString::fromStdU32String(document->ToText()) == "xyxy");

    document->Undo();
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            return QString::fromStdU32String(document->ToText()) == "xyab";
        }));

    //replace the remaining match
    dialog->findChild<QPushButton*>("replace_all_button")->click();
    QTRY_VERIFY(QString::fromStdU32String(document->ToText()) == "xyxy");
    QTRY_COMPARE(count->text(), QString("Not found"));

    //each replace operation is one undo step: undo reverts replace all, the second undo the single replace
    document->Undo();
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            return QString::fromStdU32String(document->ToText()) == "xyab";
        }));
    document->Undo();
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            return QString::fromStdU32String(document->ToText()) == "abab";
        }));
}

//A selected string prefills the search field when the dialog is activated
void TestFind::testFindSelectionPrefill()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    //InsertString drops a space in the test app - a single word builds the same case
    document->WaitTask(document->InsertString("helloworld", true));
    QVERIFY(QString::fromStdU32String(document->ToText()) == "helloworld");

    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);

    //without a selection the field starts empty
    find_action->trigger();
    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    auto edit = dialog->findChild<QLineEdit*>("search_edit");
    QVERIFY(edit);
    QVERIFY(edit->text().isEmpty());

    //a selected part of a string prefills the field and runs the search;
    //the string id is the caret path without the position component - the desktop document
    //starts deeper than the library test documents
    yutovo::EditorState caret_state = document->GetEditorState();
    yutovo::ElementId string_id = caret_state.caret_state.id;
    string_id.pop_back();
    yutovo::EditorState state;
    state.caret_state = caret_state.caret_state;
    yutovo::ElementSelectionState selection;
    selection.id = string_id;
    selection.start = 5;
    selection.size = 5;
    state.selection_state.state.push_back(selection);
    document->SetEditorState(state);

    find_action->trigger();
    QCOMPARE(edit->text(), QString("world"));
    auto count = dialog->findChild<QLabel*>("search_count");
    QVERIFY(count);
    QTRY_COMPARE(count->text(), QString("1/1"));

    //activating again without a selection keeps the previous search, selected to retype over
    document->SetEditorState(caret_state);
    find_action->trigger();
    QCOMPARE(edit->text(), QString("world"));
    QCOMPARE(edit->selectedText(), QString("world"));

    //the previous search survives closing the dialog
    dialog->close();
    find_action->trigger();
    QCOMPARE(edit->text(), QString("world"));
    QCOMPARE(edit->selectedText(), QString("world"));

    dialog->close();
}

//A selection crossing the line breaks of a wrapped paragraph prefills the search field with the whole selected text,
//and a phrase crossing them is found and replaced as a whole
void TestFind::testFindSelectionPrefillWrapped()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    //a fresh document starts with a calculator and the caret stands inside it, where spaces are not typed -
    //click into the document text below the block and start a new paragraph there
    DocumentWindow* wnd = (DocumentWindow*)window->ui->editor_tabs->currentWidget();
    QVERIFY(wnd);
    QTest::mouseClick(wnd->document_widget, Qt::LeftButton, Qt::NoModifier, QPoint(300, 350));
    QTest::qWait(200);
    document->WaitTask(document->InsertParagraph(true));

    //a long paragraph wraps into several lines; the phrase repeats between every two triples of the text,
    //so some of its matches cross the line breaks
    std::string text;
    for (int i = 0; i < 60; ++i)
        text += i < 59 ? "alpha beta gamma " : "alpha beta gamma";
    document->WaitTask(document->InsertString(text, true));

    //the caret is at the end of the text now - its paragraph is the one just filled
    yutovo::ElementPtr str = document->GetParent(document->GetEditorState().caret_state.id);
    QVERIFY(str && document->IsString(str->id));
    yutovo::ElementPtr row = document->GetParent(str->id);
    QVERIFY(row);
    yutovo::ElementPtr paragraph = document->GetParent(row->id);
    QVERIFY(paragraph && document->IsParagraph(paragraph->id));
    QVERIFY(QString::fromStdU32String(document->ToText(paragraph->id)) == QString::fromStdString(text));
    QVERIFY(paragraph->elements->Count() > 2);

    //the first two lines of the paragraph are selected together - such a selection is kept as the rows of the paragraph
    yutovo::EditorState state;
    state.caret_state = yutovo::CaretState(paragraph->elements->Get(0)->elements->Get(0)->id, 0);
    document->SetEditorState(state);
    document->WaitTask(document->MoveCaretDown(true));
    document->WaitTask(document->MoveCaretDown(true));
    const QString lines = QString::fromStdU32String(document->ToText(paragraph->elements->Get(0)->id) +
        document->ToText(paragraph->elements->Get(1)->id));
    QVERIFY(lines.length() > 100);

    //the whole selected text prefills the field
    auto find_action = window->findChild<QAction*>("find_action");
    QVERIFY(find_action);
    find_action->trigger();
    auto dialog = window->findChild<FindDialog*>();
    QVERIFY(dialog);
    auto edit = dialog->findChild<QLineEdit*>("search_edit");
    QVERIFY(edit);
    QCOMPARE(edit->text(), lines);

    //every match is found - the ones crossing the line breaks included
    edit->setText("gamma alpha beta");
    auto count = dialog->findChild<QLabel*>("search_count");
    QVERIFY(count);
    QTRY_COMPARE(count->text(), QString("1/59"));

    //replace all substitutes every match as a whole
    window->findChild<QAction*>("replace_action")->trigger();
    auto replace_edit = dialog->findChild<QLineEdit*>("replace_edit");
    QVERIFY(replace_edit && replace_edit->isVisible());
    replace_edit->setText("X");
    QString replaced = "alpha beta ";
    for (int i = 0; i < 59; ++i)
        replaced += "X ";
    replaced += "gamma";
    dialog->findChild<QPushButton*>("replace_all_button")->click();
    QTRY_COMPARE(QString::fromStdU32String(document->ToText(paragraph->id)), replaced);
    QTRY_COMPARE(count->text(), QString("Not found"));

    //one undo returns the whole text
    document->Undo();
    QVERIFY(QTest::qWaitFor(
        [&]() -> bool
        {
            return QString::fromStdU32String(document->ToText(paragraph->id)) == QString::fromStdString(text);
        }));

    dialog->close();
}
