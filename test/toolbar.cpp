#include "toolbar.h"
#include <QDebug>
#include <QTest>
#include <QMouseEvent>
#include <QCheckBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>
#include <QApplication>
#include <QMenu>
#include <atomic>
#include "../src/document_widget.h"
#include "../src/document_window.h"
#include "../src/graph_settings_dialog.h"
#include "../src/matrix_dialog.h"

void TestToolbar::initTestCase()
{
}

void TestToolbar::cleanupTestCase()
{
}

void TestToolbar::init()
{
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    window = new MainWindow();
    window->Start("");
    window->show();
    QVERIFY(QTest::qWaitForWindowExposed(window));
}

void TestToolbar::cleanup()
{
    delete window;
}

void TestToolbar::testCalculusToolbar()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto toolbar = window->findChild<QToolBar*>("calculus_toolbar");
    QVERIFY(toolbar);
    QVERIFY(toolbar->isVisible());

    auto integral_action = window->findChild<QAction*>("actionDefiniteIntegral");
    QVERIFY(integral_action);
    QVERIFY(!integral_action->icon().isNull());
    integral_action->trigger();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"definite_integral(,,,)");
}

void TestToolbar::testIndefiniteIntegral()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionIndefiniteIntegral");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    action->trigger();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"indefinite_integral(,)");
}

void TestToolbar::testLimit()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    //the action is searched through the toolbar actions - a language change recreates the toolbars
    //and leaves stale duplicate actions parented to the window
    auto toolbar = window->findChild<QToolBar*>("calculus_toolbar");
    QVERIFY(toolbar);
    QAction* action = nullptr;
    for (QAction* a : toolbar->actions())
    {
        if (a->objectName() == "actionLimit")
            action = a;
    }
    QVERIFY(action);
    QVERIFY(!action->icon().pixmap(QSize(32, 32)).isNull());
    action->trigger();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"lim[→]");

    //fill the variable, the value and the function after the limit
    document->InsertString(U"x", true);
    document->MoveCaretRight(false); //cross the arrow into the value row
    document->InsertString(U"0", true);
    document->MoveCaretRight(false); //leave the element into the containing row
    document->InsertString(U"x", true);
    document->WaitTask(document->InsertPlus(true));
    document->WaitTask(document->InsertString(U"1", true));
    QCOMPARE(document->ToText(), U"lim[x→0]x+1");

    document->Undo();
    document->WaitUndo();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"lim[x→0]x+");
}

void TestToolbar::testDerivative()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionDerivative");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    action->trigger();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"derivative(,)");
}

void TestToolbar::testSecondDerivative()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionSecondDerivative");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    action->trigger();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"derivative(derivative(,),)");
}

void TestToolbar::testPartialDerivative()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionPartialDerivative");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    action->trigger();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"derivative(,)");
}

void TestToolbar::testEvaluationBar()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionEvaluationBar");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());

    document->InsertCode(false, true);
    document->InsertString("x", true);
    document->InsertPower(true);
    document->InsertString("2", true);
    document->MoveCaretRight(false); //move out of the exponent
    QTest::qWait(200);

    action->trigger();
    QTest::qWait(200);
    document->MoveCaretRight(false);
    document->InsertString("x", true);
    document->MoveCaretRight(false);
    document->MoveCaretRight(false);
    document->InsertString("3", true);
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"pow(x,2)[x=3]");
}

void TestToolbar::testFunctionAtPoint()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionFunctionAtPoint");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());

    document->InsertCode(false, true);
    document->InsertString("f", true);
    document->InsertOpenRoundBracket(true);
    document->InsertString("x", true);
    document->InsertCloseRoundBracket(true);
    document->InsertAssignment(true);
    document->InsertString("x", true);
    document->InsertMultiply(true);
    document->WaitTask(document->InsertString("x", true));
    QTest::qWait(1000);

    document->WaitTask(document->InsertParagraph(true));

    action->trigger();
    QTest::qWait(200);
    document->InsertString("f", true);
    document->MoveCaretRight(false);
    document->MoveCaretRight(false);
    document->WaitTask(document->InsertString("x", true));
    for (int i = 0; i < 4; ++i)
        document->MoveCaretRight(false);
    document->WaitTask(document->InsertString("x", true));
    document->MoveCaretRight(false);
    document->MoveCaretRight(false);
    document->WaitTask(document->InsertString("3", true));
    QTest::qWait(200);
    QCOMPARE(document->ToText(),
        U"f(x)=x*x\n"
        U"f(x)[x=3]");
}

void TestToolbar::testFunctionX()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionFunctionX");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());

    //fresh document: the caret is in a plain text paragraph, the whole template must land in one code block
    action->trigger();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"f(x)=");

    //one undo removes the whole template
    document->Undo();
    document->WaitUndo();
    QCOMPARE(document->ToText(), U"");

    //redo restores the template with the caret after the assignment
    document->Redo();
    document->WaitRedo();
    QCOMPARE(document->ToText(), U"f(x)=");

    //typing continues with the function body
    document->WaitTask(document->InsertString("x", true));
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"f(x)=x");
}

void TestToolbar::testFunctionXY()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionFunctionXY");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());

    //fresh document: the caret is in a plain text paragraph, the whole template must land in one code block
    action->trigger();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"f(x,y)=");

    //one undo removes the whole template
    document->Undo();
    document->WaitUndo();
    QCOMPARE(document->ToText(), U"");

    //redo restores the template with the caret after the assignment
    document->Redo();
    document->WaitRedo();
    QCOMPARE(document->ToText(), U"f(x,y)=");

    //typing continues with the function body
    document->InsertString("x", true);
    document->InsertPlus(true);
    document->WaitTask(document->InsertString("y", true));
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"f(x,y)=x+y");
}

void TestToolbar::testGraphSurface()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("graph_surface_action");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    QVERIFY(!action->icon().pixmap(QSize(32, 32)).isNull());

    document->InsertCode(false, true);

    action->trigger();
    QTest::qWait(200);
    //fields: y top, expression, y bottom, x left, x variable, x right, y variable
    document->InsertString("2", true);
    document->MoveCaretRight(false);
    document->InsertString("x", true);
    document->InsertPlus(true);
    document->WaitTask(document->InsertString("y", true));
    //the variable rows are prefilled with "x"/"y": entering a row stops before the string,
    //so passing through it takes three MoveCaretRight calls (enter, cross the string, exit)
    document->MoveCaretRight(false);
    document->MoveCaretRight(false);
    document->MoveCaretRight(false);
    document->InsertMinus(true);
    document->WaitTask(document->InsertString("2", true));
    document->MoveCaretRight(false);
    document->InsertMinus(true);
    document->WaitTask(document->InsertString("4", true));
    document->MoveCaretRight(false);
    document->MoveCaretRight(false);
    document->MoveCaretRight(false);
    document->WaitTask(document->InsertString("4", true));
    document->WaitTask(document->MoveCaretRight(false));
    QTest::qWait(3000);
    QCOMPARE(document->ToText(), U"graph_surface(2,x+y,-2,-4,x,4,y)");
}

void TestToolbar::testGraphHistogram()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("graph_histogram_action");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    QVERIFY(!action->icon().pixmap(QSize(32, 32)).isNull());

    document->InsertCode(false, true);

    action->trigger();
    QTest::qWait(200);
    //one field: the expressions block, one paragraph is one array of bars
    document->InsertOpenSquareBracket(true);
    document->InsertString("1", true);
    document->InsertComma(true);
    document->WaitTask(document->InsertString("5", true));
    document->WaitTask(document->InsertCloseSquareBracket(true));
    QTest::qWait(3000);
    QCOMPARE(document->ToText(), U"graph_bar([1,5])");
}

void TestToolbar::testGraphFormatAxes()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("graph_histogram_action");
    QVERIFY(action);
    document->InsertCode(false, true);
    action->trigger();
    QTest::qWait(200);
    document->InsertOpenSquareBracket(true);
    document->InsertString("1", true);
    document->InsertComma(true);
    document->WaitTask(document->InsertString("5", true));
    document->WaitTask(document->InsertCloseSquareBracket(true));
    QTest::qWait(3000);

    auto el = document->FindByType(yutovo::ElementId{0}, yutovo::ElementType::GRAPH_HISTOGRAM);
    QVERIFY(el);

    //fill the axis fields in the graph format dialog
    yutovo::GraphFormat format;
    QVERIFY(document->GetGraphFormat(el->id, format));
    GraphSettingsDialog dialog(format);
    auto axis_color = dialog.findChild<QPushButton*>("axis_color");
    auto width = dialog.findChild<QSpinBox*>("axis_width");
    auto ticks = dialog.findChild<QCheckBox*>("axis_ticks");
    QVERIFY(axis_color && width && ticks);
    //defaults: tick marks on, thickness 1; thickness 0 hides the axis lines
    QVERIFY(ticks->isChecked());
    QVERIFY(width->value() == 1 && width->minimum() == 0);
    width->setValue(3);
    ticks->setChecked(false);
    dialog.accept();
    QVERIFY(format.axis.width == 3 && !format.axis.ticks);

    //push the format through the document and undo it
    document->WaitTask(document->SetGraphFormat(el->id, format, true));
    QTest::qWait(500);
    yutovo::GraphFormat current;
    QVERIFY(document->GetGraphFormat(el->id, current));
    QVERIFY(current.axis.width == 3 && !current.axis.ticks);

    document->Undo();
    QTest::qWait(500);
    QVERIFY(document->GetGraphFormat(el->id, current));
    QVERIFY(current.axis.width == 1 && current.axis.ticks);
}

//The undo of the reveal click returns the collapsed box - the full context menu and mouse path
void TestToolbar::testHideResultUndo()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    document->InsertCode(false, true);
    document->InsertString("234", true);
    document->WaitTask(document->InsertEquation(yutovo_solver::ResultType::AUTO, true));
    //wait for the solve: clicking the still-unsolved '~' places the caret differently
    QTRY_VERIFY(QString::fromStdU32String(document->ToText()).contains("234=234."));

    auto widget = window->findChild<DocumentWidget*>();
    QVERIFY(widget);
    auto document_window = window->findChild<DocumentWindow*>();
    QVERIFY(document_window);

    //place the caret into the result content the way a real click does (a click lands in a string;
    //an arrow-key stop on the result row resolves differently and hides the whole result menu)
    yutovo::Rect result_rect;
    QVERIFY(document->GetElementRect(yutovo::ElementId{0, 0, 0, 0, 0, 0, 0, 2, 0}, result_rect));
    document->WaitTask(document->MoveCaret(result_rect.left + result_rect.width / 2, result_rect.top + result_rect.height / 2, false));
    QTest::qWait(200);
    QVERIFY(!document->FindCurrentParentByType(yutovo::ElementType::AUTO_RESULT).empty());

    //the context menu event opens the modal menu, a timer triggers the Hide item of the popup
    std::atomic<bool> triggered(false);
    QTimer::singleShot(300,
        [&triggered, this]()
        {
            QMenu* menu = qobject_cast<QMenu*>(QApplication::activePopupWidget());
            if (!menu)
                return;
            for (auto* a : menu->actions())
            {
                if (a->text() == "Hide result")
                {
                    a->trigger();
                    menu->close();
                    triggered = true;
                    break;
                }
            }

        });
    QPoint menu_pos = document_window->mapFromGlobal(widget->mapToGlobal(QPoint(100, 40)));
    QContextMenuEvent event(QContextMenuEvent::Mouse, menu_pos, widget->mapToGlobal(QPoint(100, 40)));
    QApplication::sendEvent(document_window, &event);
    QTest::qWait(500);
    QVERIFY(triggered.load());
    QVERIFY(QString::fromStdString(document->ToHtml()).contains("Show result"));

    //the click on the collapsed box reveals the content
    yutovo::Rect rect;
    QVERIFY(document->GetElementRect(yutovo::ElementId{0, 0, 0, 0, 0, 0, 0, 2, 0}, rect));
    QPoint doc_point = document_window->GetDocumentPoint();
    QTest::mouseClick(widget, Qt::LeftButton, Qt::NoModifier,
        QPoint(rect.left + rect.width / 2 - doc_point.x(), rect.top + rect.height / 2 - doc_point.y()));
    QTest::qWait(500);
    QVERIFY(!QString::fromStdString(document->ToHtml()).contains("Show result"));

    //the undo of the reveal returns the collapsed box
    document->Undo();
    QTest::qWait(1500);
    QVERIFY(QString::fromStdString(document->ToHtml()).contains("Show result"));
}

void TestToolbar::testUnorderedList()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    //the dropdown button offers all the four list markers
    auto button = window->findChild<QPushButton*>("unordered_list_button");
    QVERIFY(button);
    QVERIFY(!button->icon().isNull());
    QVERIFY(button->menu());
    QCOMPARE(button->menu()->actions().size(), 4);

    auto small_circle = window->findChild<QAction*>("unordered_list_small_circle_action");
    auto large_circle = window->findChild<QAction*>("unordered_list_large_circle_action");
    auto diamond = window->findChild<QAction*>("unordered_list_diamond_action");
    auto square = window->findChild<QAction*>("unordered_list_square_action");
    QVERIFY(small_circle);
    QVERIFY(large_circle);
    QVERIFY(diamond);
    QVERIFY(square);
    QVERIFY(!small_circle->icon().isNull());
    QVERIFY(!large_circle->icon().isNull());
    QVERIFY(!diamond->icon().isNull());
    QVERIFY(!square->icon().isNull());
    QCOMPARE(small_circle->text(), "Small circle");
    QCOMPARE(large_circle->text(), "Large circle");
    QCOMPARE(diamond->text(), "Diamond");
    QCOMPARE(square->text(), "Square");

    //the button is disabled while the caret sits inside the code block of a new document - typing there moves the caret and syncs the toolbar
    auto widget = window->findChild<DocumentWidget*>();
    QVERIFY(widget);
    QTest::keyClicks(widget, "1");
    QTest::qWait(200);
    QVERIFY(!button->isEnabled());

    //click into the document text below the code block - the button enables and a list item can be typed
    QTest::mouseClick(widget, Qt::LeftButton, Qt::NoModifier, QPoint(300, 350));
    QTest::qWait(200);
    QVERIFY(button->isEnabled());
    document->WaitTask(document->InsertString("Item", true));

    auto count_list_items =
        [document]() -> int
        {
            std::string html = document->ToHtml();
            int count = 0;
            for (size_t pos = html.find("<li>"); pos != std::string::npos; pos = html.find("<li>", pos + 4))
                ++count;
            return count;
        };

    small_circle->trigger();
    QTest::qWait(200);
    QCOMPARE(count_list_items(), 1);

    //Enter continues the list
    document->WaitTask(document->InsertParagraph(true));
    QCOMPARE(count_list_items(), 2);

    //another marker replaces the current one - the caret sits in the new (second) item
    square->trigger();
    QTest::qWait(200);
    QCOMPARE(count_list_items(), 2);

    //applying the same marker again toggles it off
    square->trigger();
    QTest::qWait(200);
    QCOMPARE(count_list_items(), 1);

    //the remaining marker variants apply as well - the caret stays in the second item
    large_circle->trigger();
    QTest::qWait(200);
    QCOMPARE(count_list_items(), 2);

    diamond->trigger();
    QTest::qWait(200);
    QCOMPARE(count_list_items(), 2);
}

void TestToolbar::testNumberedList()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    //the dropdown button offers both numbered list variants
    auto button = window->findChild<QPushButton*>("numbered_list_button");
    QVERIFY(button);
    QVERIFY(!button->icon().isNull());
    QVERIFY(button->menu());
    QCOMPARE(button->menu()->actions().size(), 2);

    auto dot = window->findChild<QAction*>("numbered_list_dot_action");
    auto paren = window->findChild<QAction*>("numbered_list_paren_action");
    QVERIFY(dot);
    QVERIFY(paren);
    QVERIFY(!dot->icon().isNull());
    QVERIFY(!paren->icon().isNull());
    //the variant labels are literal number samples
    QCOMPARE(dot->text(), "1. 2. 3.");
    QCOMPARE(paren->text(), "1) 2) 3.");

    //the button is disabled while the caret sits inside the code block of a new document - typing there moves the caret and syncs the toolbar
    auto widget = window->findChild<DocumentWidget*>();
    QVERIFY(widget);
    QTest::keyClicks(widget, "1");
    QTest::qWait(200);
    QVERIFY(!button->isEnabled());

    //click into the document text below the code block - the button enables and a list item can be typed
    QTest::mouseClick(widget, Qt::LeftButton, Qt::NoModifier, QPoint(300, 350));
    QTest::qWait(200);
    QVERIFY(button->isEnabled());
    document->WaitTask(document->InsertString("Item", true));

    auto count_list_items =
        [document]() -> int
        {
            std::string html = document->ToHtml();
            int count = 0;
            for (size_t pos = html.find("<li>"); pos != std::string::npos; pos = html.find("<li>", pos + 4))
                ++count;
            return count;
        };

    //the numbered items group into an ordered list
    dot->trigger();
    QTest::qWait(200);
    QVERIFY(QString::fromStdString(document->ToHtml()).contains("<ol>"));
    QCOMPARE(count_list_items(), 1);

    //Enter continues the list
    document->WaitTask(document->InsertParagraph(true));
    QCOMPARE(count_list_items(), 2);

    //the other variant replaces the current one - the caret sits in the second item, the numbering restarts in a new list
    paren->trigger();
    QTest::qWait(200);
    QCOMPARE(count_list_items(), 2);
    QVERIFY2(QString::fromStdString(document->ToHtml()).contains("</ol><ol>"), QString::fromStdString(document->ToHtml()).toUtf8());

    //applying the same variant again toggles it off
    paren->trigger();
    QTest::qWait(200);
    QCOMPARE(count_list_items(), 1);

    //the dot variant applies again
    dot->trigger();
    QTest::qWait(200);
    QCOMPARE(count_list_items(), 2);
}

void TestToolbar::testTextBlock()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("text_block_action");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    QCOMPARE(action->text(), "Text block");

    action->trigger();
    QTest::qWait(200);

    std::vector<yutovo::ElementId> els;
    document->GetElement({0})->GetElements(yutovo::ElementType::TEXT_BLOCK, els);
    QVERIFY(els.size() == 1);

    //typing inside the text block is not computed - the text equation keeps the entered right part
    document->WaitTask(document->InsertString("2", true));
    document->WaitTask(document->InsertPlus(true));
    document->WaitTask(document->InsertString("2", true));
    document->WaitTask(document->InsertEquation(yutovo_solver::ResultType::AUTO, true));
    document->WaitTask(document->InsertString("4", true));
    QTest::qWait(1000);
    QCOMPARE(document->ToText(), U"2+2=4");
}

void TestToolbar::testTextBlockNoCodeBlock()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("text_block_action");
    QVERIFY(action);
    action->trigger();
    QTest::qWait(200);

    //inserting a code block inside the text block is rejected
    document->WaitTask(document->InsertCode(false, true));
    QTest::qWait(200);

    std::vector<yutovo::ElementId> code_blocks, text_blocks;
    document->GetElement({0})->GetElements(yutovo::ElementType::CODE_BLOCK, code_blocks);
    document->GetElement({0})->GetElements(yutovo::ElementType::TEXT_BLOCK, text_blocks);
    QVERIFY(code_blocks.size() == 1); //only the code block seeded for a new document
    QVERIFY(text_blocks.size() == 1);
    QCOMPARE(document->ToText(), U"");
}

void TestToolbar::testTextBlockInText()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    //click into the document text below the code block and insert a text block there
    auto widget = window->findChild<DocumentWidget*>();
    QVERIFY(widget);
    QTest::mouseClick(widget, Qt::LeftButton, Qt::NoModifier, QPoint(300, 350));
    QTest::qWait(200);

    auto action = window->findChild<QAction*>("text_block_action");
    QVERIFY(action);
    action->trigger();
    QTest::qWait(300);

    //typing = inside a text block placed in the text creates a text equation
    for (auto c : std::u32string(U"2x=9"))
        QTest::keyClicks(widget, QString(c));
    QTest::qWait(500);

    std::vector<yutovo::ElementId> equations;
    document->GetElement({0})->GetElements(yutovo::ElementType::TEXT_EQUATION, equations);
    QVERIFY(equations.size() == 1);
    QCOMPARE(document->ToText(), U"2x=9");

    //the formula toolbar commands work inside a text block placed in the text
    QTest::keyClicks(widget, "+");
    QTest::qWait(200);
    std::vector<yutovo::ElementId> pluses;
    document->GetElement({0})->GetElements(yutovo::ElementType::PLUS, pluses);
    QVERIFY(pluses.size() == 1);
}


//The matrix toolbar button: the action exists, the dialog prefills the sizes, the insert fills the grid
void TestToolbar::testMatrix()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionMatrix");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    QVERIFY(!action->icon().pixmap(QSize(32, 32)).isNull());

    //the dialog is checked directly - triggering the action opens a modal dialog
    MatrixDialog dialog("Insert matrix", 3, 2);
    auto rows = dialog.findChild<QSpinBox*>("rows");
    auto columns = dialog.findChild<QSpinBox*>("columns");
    QVERIFY(rows && columns);
    QVERIFY(rows->value() == 3 && columns->value() == 2);
    QVERIFY(rows->minimum() == 1 && rows->maximum() == 100 && columns->maximum() == 100);
    rows->setValue(2);
    columns->setValue(2);
    dialog.accept();
    QVERIFY(dialog.rows == 2 && dialog.columns == 2);

    //insert a 2x2 matrix through the document api and fill it
    document->InsertCode(false, true);
    document->WaitTask(document->InsertMatrix(true, 2, 2));
    document->InsertString("1", true);
    document->MoveCaretRight(false);
    document->InsertString("2", true);
    document->MoveCaretRight(false);
    document->InsertString("3", true);
    document->MoveCaretRight(false);
    document->WaitTask(document->InsertString("4", true));
    QTest::qWait(500);
    QCOMPARE(document->ToText(), U"[[1,2],[3,4]]");
}

//The vector toolbar button
void TestToolbar::testVector()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionVector");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    QVERIFY(!action->icon().pixmap(QSize(32, 32)).isNull());

    //the vector mode of the dialog hides the columns field and fixes it at 1
    MatrixDialog dialog("Insert vector", 3, 1, true);
    auto rows = dialog.findChild<QSpinBox*>("rows");
    auto columns = dialog.findChild<QSpinBox*>("columns");
    QVERIFY(rows && columns);
    QVERIFY(rows->value() == 3 && columns->value() == 1);
    QVERIFY(columns->isHidden());
    auto columns_label = dialog.findChild<QLabel*>("columns_label");
    QVERIFY(columns_label && columns_label->isHidden());
    rows->setValue(2);
    dialog.accept();
    QVERIFY(dialog.rows == 2 && dialog.columns == 1);

    //insert a 2-element vector through the document api and fill it
    document->InsertCode(false, true);
    document->WaitTask(document->InsertVectorColumn(true, 2));
    document->InsertString("1", true);
    document->MoveCaretRight(false);
    document->WaitTask(document->InsertString("2", true));
    QTest::qWait(500);
    QCOMPARE(document->ToText(), U"((1),(2))");
}

//The vector with arrow toolbar button
void TestToolbar::testVectorElement()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    //the action is searched through the toolbar actions - a language change recreates the toolbars
    //and leaves stale duplicate actions parented to the window
    auto toolbar = window->findChild<QToolBar*>("matrix_toolbar");
    QVERIFY(toolbar);
    QAction* action = nullptr;
    for (QAction* a : toolbar->actions())
    {
        if (a->objectName() == "actionVectorElement")
            action = a;
    }
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    QVERIFY(!action->icon().pixmap(QSize(32, 32)).isNull());

    document->InsertCode(false, true);
    action->trigger();
    QTest::qWait(200);
    document->InsertString("a", true);
    document->WaitTask(document->InsertPlus(true));
    document->WaitTask(document->InsertString("b", true));
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"a+b");

    document->Undo();
    document->WaitUndo();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"a+");

    document->Redo();
    document->WaitRedo();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"a+b");
}

//The module brackets toolbar button
void TestToolbar::testModuleBrackets()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    //the action is searched through the toolbar actions - a language change recreates the toolbars
    //and leaves stale duplicate actions parented to the window
    auto toolbar = window->findChild<QToolBar*>("algebra_toolbar");
    QVERIFY(toolbar);
    QAction* action = nullptr;
    for (QAction* a : toolbar->actions())
    {
        if (a->objectName() == "actionModuleBrackets")
            action = a;
    }
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    QVERIFY(!action->icon().pixmap(QSize(32, 32)).isNull());

    //the button is placed right after the square brackets button
    QAction* square = nullptr;
    const QList<QAction*>& acts = toolbar->actions();
    int square_pos = -1;
    int module_pos = -1;
    for (int i = 0; i < acts.size(); ++i)
    {
        if (acts[i]->objectName() == "actionModuleBrackets")
            module_pos = i;
        //the square brackets action has no objectName, it is found by its text
        if (acts[i]->text() == "Square brackets")
            square_pos = i;
    }
    QVERIFY(square_pos >= 0);
    QCOMPARE(module_pos, square_pos + 1);

    document->InsertCode(false, true);
    action->trigger();
    QTest::qWait(200);
    document->InsertString("5", true);
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"|5|");

    document->Undo();
    document->WaitUndo();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"||");

    document->Redo();
    document->WaitRedo();
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"|5|");
}

//The determinant toolbar button
void TestToolbar::testDeterminant()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    auto action = window->findChild<QAction*>("actionDeterminant");
    QVERIFY(action);
    QVERIFY(!action->icon().isNull());
    QVERIFY(!action->icon().pixmap(QSize(32, 32)).isNull());

    document->InsertCode(false, true);
    document->WaitTask(document->InsertDeterminant(true, 2, 2));
    document->InsertString("1", true);
    document->MoveCaretRight(false);
    document->InsertString("2", true);
    document->MoveCaretRight(false);
    document->InsertString("3", true);
    document->MoveCaretRight(false);
    document->WaitTask(document->InsertString("4", true));
    QTest::qWait(500);
    QCOMPARE(document->ToText(), U"det([[1,2],[3,4]])");
}

//The matrix size dialog of the context menu grows and shrinks the grid
void TestToolbar::testMatrixResize()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    document->InsertCode(false, true);
    document->WaitTask(document->InsertMatrix(true, 2, 2));

    auto el = document->FindByType(yutovo::ElementId{0}, yutovo::ElementType::MATRIX);
    QVERIFY(el);

    //the context menu dialog prefills the current size
    uint rows = 0, columns = 0;
    QVERIFY(document->GetMatrixSize(el->id, rows, columns));
    QVERIFY(rows == 2 && columns == 2);
    MatrixDialog dialog("Matrix size", rows, columns);
    dialog.findChild<QSpinBox*>("rows")->setValue(3);
    dialog.findChild<QSpinBox*>("columns")->setValue(3);
    dialog.accept();
    QVERIFY(dialog.rows == 3 && dialog.columns == 3);

    document->WaitTask(document->SetMatrixSize(el->id, dialog.rows, dialog.columns, true));
    QTest::qWait(500);
    QVERIFY(document->GetMatrixSize(el->id, rows, columns));
    QVERIFY(rows == 3 && columns == 3);
    QCOMPARE(document->ToText(), U"[[,,],[,,],[,,]]");

    //shrinking removes the cells from the right and bottom
    document->WaitTask(document->SetMatrixSize(el->id, 2, 2, true));
    QTest::qWait(500);
    QVERIFY(document->GetMatrixSize(el->id, rows, columns));
    QVERIFY(rows == 2 && columns == 2);
    QCOMPARE(document->ToText(), U"[[,],[,]]");
}

//The comparison operators in the algebra toolbar
void TestToolbar::testComparison()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    auto toolbar = window->findChild<QToolBar*>("algebra_toolbar");
    QVERIFY(toolbar);
    QVERIFY(toolbar->isVisible());

    //the actions are searched through the toolbar actions - a language change recreates the toolbars
    //and leaves stale duplicate actions parented to the window
    auto find_action = 
        [toolbar](const QString& name) -> QAction*
        {
            for (QAction* a : toolbar->actions())
                if (a->objectName() == name)
                    return a;
            return nullptr;
        };
    QAction* equal = find_action("actionEqual");
    QAction* greater = find_action("actionGreater");
    QAction* less = find_action("actionLess");
    QAction* greater_equal = find_action("actionGreaterEqual");
    QAction* less_equal = find_action("actionLessEqual");
    QAction* not_equal = find_action("actionNotEqual");
    QVERIFY(equal);
    QVERIFY(greater);
    QVERIFY(less);
    QVERIFY(greater_equal);
    QVERIFY(less_equal);
    QVERIFY(not_equal);
    QVERIFY(!equal->icon().pixmap(QSize(32, 32)).isNull());
    QVERIFY(!greater->icon().pixmap(QSize(32, 32)).isNull());
    QVERIFY(!less->icon().pixmap(QSize(32, 32)).isNull());
    QVERIFY(!greater_equal->icon().pixmap(QSize(32, 32)).isNull());
    QVERIFY(!less_equal->icon().pixmap(QSize(32, 32)).isNull());
    QVERIFY(!not_equal->icon().pixmap(QSize(32, 32)).isNull());

    document->InsertCode(false, true);
    QTest::qWait(200);

    document->InsertString(U"x", true);
    equal->trigger();
    QTest::qWait(200);
    document->InsertString(U"5", true);
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"x=5");

    document->MoveCaretRight(false); //leave the comparison
    document->InsertString(U"a", true);
    greater->trigger();
    QTest::qWait(200);
    document->InsertString(U"b", true);
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"x=5a>b");

    document->MoveCaretRight(false); //leave the comparison
    document->InsertString(U"c", true);
    less->trigger();
    QTest::qWait(200);
    document->InsertString(U"d", true);
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"x=5a>bc<d");

    document->MoveCaretRight(false); //leave the comparison
    document->InsertString(U"e", true);
    greater_equal->trigger();
    QTest::qWait(200);
    document->InsertString(U"f", true);
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"x=5a>bc<de⩾f");

    document->MoveCaretRight(false); //leave the comparison
    document->InsertString(U"g", true);
    less_equal->trigger();
    QTest::qWait(200);
    document->InsertString(U"h", true);
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"x=5a>bc<de⩾fg⩽h");

    document->MoveCaretRight(false); //leave the comparison
    document->InsertString(U"i", true);
    not_equal->trigger();
    QTest::qWait(200);
    document->InsertString(U"j", true);
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"x=5a>bc<de⩾fg⩽hi≠j");
}

//The system of equations toolbar button
void TestToolbar::testSystem()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);
    auto toolbar = window->findChild<QToolBar*>("algebra_toolbar");
    QVERIFY(toolbar);

    //the actions are searched through the toolbar actions - a language change recreates the toolbars
    //and leaves stale duplicate actions parented to the window
    QAction* action = nullptr;
    for (QAction* a : toolbar->actions())
    {
        if (a->objectName() == "actionSystem")
            action = a;
    }
    QVERIFY(action);
    QVERIFY(!action->icon().pixmap(QSize(32, 32)).isNull());

    //the button inserts the brace without any dialog, the system starts with one empty row
    document->InsertCode(false, true);
    QTest::qWait(200);
    action->trigger();
    QTest::qWait(200);
    document->InsertString(U"x", true);
    document->InsertPlus(true);
    document->InsertString(U"y", true);
    QTest::qWait(200);
    QCOMPARE(document->ToText(), U"{x+y}");
}

//The matrices toolbar holds the matrix and determinant buttons, the View menu toggles it
void TestToolbar::testMatrixToolbar()
{
    auto toolbar = window->findChild<QToolBar*>("matrix_toolbar");
    QVERIFY(toolbar);
    QVERIFY(toolbar->isVisible());

    //both buttons live in the matrices toolbar, not in the algebra toolbar; the lookup goes through the toolbar actions - 
    //window-wide findChild can return an action of a previous toolbar generation recreated by a language change
    QAction* matrix = nullptr;
    QAction* determinant = nullptr;
    QAction* vector = nullptr;
    for (QAction* a : toolbar->actions())
    {
        if (a->objectName() == "actionMatrix")
            matrix = a;
        else if (a->objectName() == "actionDeterminant")
            determinant = a;
        else if (a->objectName() == "actionVector")
            vector = a;
    }
    QVERIFY(matrix && determinant && vector);

    auto algebra_toolbar = window->findChild<QToolBar*>("algebra_toolbar");
    QVERIFY(algebra_toolbar);
    for (QAction* a : algebra_toolbar->actions())
        QVERIFY(a->objectName() != "actionMatrix" && a->objectName() != "actionDeterminant");

    //the View menu entry hides and shows the toolbar
    QVERIFY(window->matrix_toolbar_action);
    QVERIFY(window->matrix_toolbar_action->isChecked());
    window->matrix_toolbar_action->toggle();
    QVERIFY(!toolbar->isVisible());
    window->matrix_toolbar_action->toggle();
    QVERIFY(toolbar->isVisible());

    //the buttons are enabled with a document open - triggering them opens the modal MatrixDialog,
    //the insertion itself is covered by testMatrix/testDeterminant through the dialog and the document api
    QVERIFY(matrix->isEnabled());
    QVERIFY(determinant->isEnabled());
    QVERIFY(vector->isEnabled());
}

//The subscript/superscript toggles follow the whole selection: the state is merged over the selected strings like the other toggles,
//so the button stays pressed after decorating a selection and the second press turns the decoration off
void TestToolbar::testTextSubscript()
{
    auto document = window->GetCurrentDocument();
    QVERIFY(document);

    QAction* subscript = window->subscript_action;
    QAction* superscript = window->superscript_action;
    QVERIFY(subscript && subscript->isCheckable());
    QVERIFY(superscript && superscript->isCheckable());

    //click into the document text below the code block and type a line
    auto widget = window->findChild<DocumentWidget*>();
    QVERIFY(widget);
    QTest::mouseClick(widget, Qt::LeftButton, Qt::NoModifier, QPoint(300, 350));
    QTest::qWait(200);
    document->WaitTask(document->InsertString("H2O", true));
    QTest::qWait(200);

    auto html_contains = 
        [document](const char* part) -> bool
        {
            return QString::fromStdString(document->ToHtml()).contains(part);
        };

    //select the "2" forward - both toggles are off for a plain selection
    //(Home would go to the paragraph start, the code block of a new document shares the paragraph with the typed text)
    document->WaitTask(document->MoveCaretLeft(false));
    document->WaitTask(document->MoveCaretLeft(false));
    document->WaitTask(document->MoveCaretRight(true));
    QTest::qWait(200);
    QVERIFY(subscript->isEnabled());
    QVERIFY(!subscript->isChecked());
    QVERIFY(!superscript->isChecked());

    //the first press decorates the selection and the toggle stays pressed
    subscript->trigger();
    QTest::qWait(300);
    QVERIFY2(html_contains("<sub>2</sub>"), QString::fromStdString(document->ToHtml()).toUtf8());
    QVERIFY(subscript->isChecked());
    QVERIFY(!superscript->isChecked());

    //the second press turns the decoration off
    subscript->trigger();
    QTest::qWait(300);
    QVERIFY(!html_contains("<sub>"));
    QVERIFY(!subscript->isChecked());

    //superscript replaces the subscript of the selection
    subscript->trigger();
    QTest::qWait(300);
    QVERIFY(subscript->isChecked());
    superscript->trigger();
    QTest::qWait(300);
    QVERIFY2(html_contains("<sup>2</sup>"), QString::fromStdString(document->ToHtml()).toUtf8());
    QVERIFY(!html_contains("<sub>"));
    QVERIFY(superscript->isChecked());
    QVERIFY(!subscript->isChecked());

    //and subscript replaces the superscript of the selection
    subscript->trigger();
    QTest::qWait(300);
    QVERIFY2(html_contains("<sub>2</sub>"), QString::fromStdString(document->ToHtml()).toUtf8());
    QVERIFY(!html_contains("<sup>"));
    QVERIFY(subscript->isChecked());
    QVERIFY(!superscript->isChecked());

    //without a selection the toggles follow the string under the caret
    document->WaitTask(document->MoveCaretRight(false));
    QTest::qWait(200);
    QVERIFY(!subscript->isChecked());
    document->WaitTask(document->MoveCaretLeft(false));
    QTest::qWait(200);
    QVERIFY(subscript->isChecked());
}
