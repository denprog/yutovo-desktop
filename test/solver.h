/*
 * Yutovo Desktop
 * Copyright (C) 2022-2026 Yutovo developers. All rights reserved.
 * This file is a part of the Yutovo project
 * SPDX-License-Identifier: GPL-3.0-only
 */

#ifndef __SOLVER_ANGLE_H__
#define __SOLVER_ANGLE_H__

#include <QtTest/QtTest>

//Solving through the editor library the desktop binary is linked with
class TestSolver : public QObject
{
    Q_OBJECT

private slots:
    void testVectorAngleMeasure();
};

#endif
