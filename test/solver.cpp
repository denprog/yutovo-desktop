/*
 * Yutovo Desktop
 * Copyright (C) 2022-2026 Yutovo developers. All rights reserved.
 * This file is a part of the Yutovo project
 * SPDX-License-Identifier: GPL-3.0-only
 */

#include "solver.h"
#include <yutovo-editor/document.h>
#include "../src/qt_window.h"

using namespace yutovo;
using namespace yutovo_solver;

//The angle between vectors shows its radian measure and converts to degrees through the same document call the context menu uses
void TestSolver::testVectorAngleMeasure()
{
    Config config;
    QtWindow window(600, 400, config);
    Document document(&window, config);
    document.config.solve_delay = 0;
    document.Start();

    document.InsertCode(false, true);
    document.InsertString("angle", true);
    document.InsertOpenRoundBracket(true);
    document.InsertOpenRoundBracket(true);
    document.InsertString("1", true);
    document.InsertComma(true);
    document.InsertString("0", true);
    document.InsertCloseRoundBracket(true);
    document.InsertComma(true);
    document.InsertOpenRoundBracket(true);
    document.InsertString("0", true);
    document.InsertComma(true);
    document.InsertString("1", true);
    document.InsertCloseRoundBracket(true);
    document.InsertCloseRoundBracket(true);
    document.WaitTask(document.InsertEquation(ResultType::AUTO, true));
    document.WaitSolver();
    QTest::qWait(2000);
    QCOMPARE(ToBasicString(document.ToText()), std::string("angle((1,0),(0,1))=1.571(rad)"));

    //"Result angle measure -> Degree" of the result context menu goes through SetAngleMeasure
    document.WaitTask(document.SetAngleMeasure(ElementId{0, 0, 0, 0, 0, 0, 0, 2, 0, 0}, AngleMeasure::Radian, AngleMeasure::Degree, true));
    document.WaitSolver();
    QTest::qWait(2000);
    QCOMPARE(ToBasicString(document.ToText()), std::string("angle((1,0),(0,1))=90.(deg)"));

    document.StopSolver();
    document.Stop();
}
