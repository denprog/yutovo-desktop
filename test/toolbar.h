#include <QtTest/QtTest>
#include <QApplication>
#include <QAction>
#include <QToolBar>
#include "../src/mainwindow.h"

class TestToolbar : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void init();
    void cleanup();

    void testCalculusToolbar();
    void testIndefiniteIntegral();
    void testLimit();
    void testDerivative();
    void testSecondDerivative();
    void testPartialDerivative();
    void testEvaluationBar();
    void testFunctionAtPoint();
    void testFunctionX();
    void testFunctionXY();
    void testGraphSurface();
    void testGraphHistogram();
    void testGraphFormatAxes();

    void testComparison();
    void testSystem();
    void testMatrix();
    void testVector();
    void testVectorElement();
    void testModuleBrackets();
    void testDeterminant();
    void testMatrixResize();
    void testMatrixToolbar();
    void testHideResultUndo();

    void testUnorderedList();
    void testNumberedList();

    void testTextBlock();
    void testTextBlockNoCodeBlock();
    void testTextBlockInText();

    void testTextSubscript();

private:
    MainWindow* window;
};
