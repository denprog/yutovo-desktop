/*
 * Yutovo Desktop
 * Copyright (C) 2022-2026 Yutovo developers. All rights reserved.
 * This file is a part of the Yutovo project
 * SPDX-License-Identifier: GPL-3.0-only
 */

#ifndef __FIND_DIALOG_H__
#define __FIND_DIALOG_H__

#include <QDialog>
#include <QPointer>
#include "document_window.h"

namespace Ui
{
class FindDialog;
}

//Non-modal find dialog: searches the current document, Enter/Shift+Enter navigate the matches
class FindDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FindDialog(QWidget *parent = nullptr);
    ~FindDialog();

    void SetDocumentWindow(DocumentWindow* wnd);
    void Activate();

    //the find dialog contains no replace row; the replace mode adds it
    void SetReplaceMode(bool replace);
    bool IsReplaceMode() const { return replace_mode; }

protected:
    virtual void reject();
    virtual bool eventFilter(QObject* obj, QEvent* event);

private slots:
    void OnSearchTextChanged();
    void OnMatchCaseChanged(int state);
    void OnMatchWholeWordChanged(int state);
    void OnFindNext();
    void OnFindPrevious();
    void OnSearchState(uint count, uint current);
    void OnReplace();
    void OnReplaceAll();

private:
    Ui::FindDialog *ui;
    QPointer<DocumentWindow> document_window;
    bool replace_mode = false;
};

#endif
