#include <QtTest/QtTest>
#include <QApplication>
#include <QSettings>
#include <QDir>
#include <QLocale>
#include <yutovo-calculator/math_helper.h>
#include "files.h"
#include "toolbar.h"
#include "result_settings.h"
#include "settings.h"
#include "find.h"
#include "icons.h"
#include "solver.h"

int main(int argc, char** argv)
{
    qunsetenv("LANGUAGE");
    qputenv("LANG", "en_US.UTF-8");
    QLocale::setDefault(QLocale(QLocale::English));

    QApplication app(argc, argv);
    app.setOrganizationName("Yutovo");
    app.setApplicationName("Yutovo Desktop");
    app.setAttribute(Qt::AA_Use96Dpi, true);

    //the tests use the production organization/application name: keep them away from the developer's real configuration
    QSettings::setPath(QSettings::NativeFormat, QSettings::UserScope, QDir::tempPath() + "/yutovo-desktop-test-settings");

    //force English UI for all tests so action text comparisons are stable
    QSettings settings;
    settings.clear();
    settings.setValue("MainWindow/language", (int)yutovo_calculator::Language::English);
    //calculus toolbar must be visible for TestToolbar::testCalculusToolbar
    settings.setValue("MainWindow/calculus_toolbar", true);
    //matrices toolbar must be visible for TestToolbar::testMatrixToolbar
    settings.setValue("MainWindow/matrix_toolbar", true);
    settings.sync();

    int result = 0;

    //run a single test class with TEST_CLASS=TestToolbar (optionally with a function name argument);
    //without it QtTest aborts the binary on a function name unknown to the first class
    const QByteArray test_class = qgetenv("TEST_CLASS");

    {
        if (test_class.isEmpty() || test_class == "TestSolver")
        {
            TestSolver test_solver_angle;
            result |= QTest::qExec(&test_solver_angle, argc, argv);
        }
    }

    {
        if (test_class.isEmpty() || test_class == "TestFiles")
        {
            TestFiles test_files;
            result |= QTest::qExec(&test_files, argc, argv);
        }
    }

    {
        if (test_class.isEmpty() || test_class == "TestToolbar")
        {
            TestToolbar test_toolbar;
            result |= QTest::qExec(&test_toolbar, argc, argv);
        }
    }

    {
        if (test_class.isEmpty() || test_class == "TestResultSettings")
        {
            TestResultSettings test_result_settings;
            result |= QTest::qExec(&test_result_settings, argc, argv);
        }
    }

    {
        if (test_class.isEmpty() || test_class == "TestSettings")
        {
            TestSettings test_settings;
            result |= QTest::qExec(&test_settings, argc, argv);
        }
    }

    {
        if (test_class.isEmpty() || test_class == "TestFind")
        {
            TestFind test_find;
            result |= QTest::qExec(&test_find, argc, argv);
        }
    }

    {
        if (test_class.isEmpty() || test_class == "TestIcons")
        {
            TestIcons test_icons;
            result |= QTest::qExec(&test_icons, argc, argv);
        }
    }

    return result;
}
