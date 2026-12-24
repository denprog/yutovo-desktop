/*
 * Yutovo Desktop
 * Copyright (C) 2022-2026 Yutovo developers. All rights reserved.
 * This file is a part of the Yutovo project
 * SPDX-License-Identifier: GPL-3.0-only
 */

#include <QtTest/QtTest>
#include <QApplication>
#include "../src/mainwindow.h"

class TestFind : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void init();
    void cleanup();

    void testFindDialog();
    void testFindToolbarButtons();
    void testFindReplaceMode();
    void testFindWholeWord();
    void testFindSelectionPrefill();
    void testFindSelectionPrefillWrapped();
    void testFindNavigation();
    void testFindTabSwitch();
    void testFindMatchCase();
    void testFindClose();
    void testFindCloseAllTabs();
    void testReplace();

private:
    MainWindow* window;
};
