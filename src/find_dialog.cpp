/*
 * Yutovo Desktop
 * Copyright (C) 2022-2026 Yutovo developers. All rights reserved.
 * This file is a part of the Yutovo project
 * SPDX-License-Identifier: GPL-3.0-only
 */

#include "find_dialog.h"
#include "ui_find_dialog.h"
#include <QKeyEvent>

//FindDialog

FindDialog::FindDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FindDialog)
{
    ui->setupUi(this);

    connect(ui->search_edit, &QLineEdit::textChanged, this, &FindDialog::OnSearchTextChanged);
    connect(ui->match_case, &QCheckBox::stateChanged, this, &FindDialog::OnMatchCaseChanged);
    connect(ui->match_whole_word, &QCheckBox::stateChanged, this, &FindDialog::OnMatchWholeWordChanged);
    connect(ui->search_edit, &QLineEdit::returnPressed, this, &FindDialog::OnFindNext);
    connect(ui->find_next_button, &QPushButton::clicked, this, &FindDialog::OnFindNext);
    connect(ui->find_prev_button, &QPushButton::clicked, this, &FindDialog::OnFindPrevious);
    connect(ui->close_button, &QPushButton::clicked, this, &FindDialog::reject);
    connect(ui->replace_edit, &QLineEdit::returnPressed, this, &FindDialog::OnReplace);
    connect(ui->replace_button, &QPushButton::clicked, this, &FindDialog::OnReplace);
    connect(ui->replace_all_button, &QPushButton::clicked, this, &FindDialog::OnReplaceAll);

    //Shift+Enter searches backwards while the edit has focus (an event filter - a QShortcut on
    //Qt::SHIFT + Qt::Key_Return also matches the plain Return and runs both handlers)
    ui->search_edit->installEventFilter(this);

    //a compact window of the minimal height: not resizable, no minimize/maximize buttons
    //(SetFixedSize tracks the layout sizeHint, so hiding the replace row shrinks the dialog)
    ui->verticalLayout->setSizeConstraint(QLayout::SetFixedSize);
    setSizeGripEnabled(false);
    //remove the minimize button
    Qt::WindowFlags hints = windowFlags() | Qt::WindowTitleHint | Qt::WindowSystemMenuHint | Qt::WindowCloseButtonHint;
    setWindowFlags((hints & ~Qt::Dialog) | Qt::Tool);
    setWindowFlag(Qt::WindowMaximizeButtonHint, false);
    setWindowFlag(Qt::WindowMinimizeButtonHint, false);
    setWindowFlag(Qt::MSWindowsFixedSizeDialogHint, true);

    //buttons in a dialog are auto-default: Enter in the search edit would also click
    //the last focused button and run a second handler
    ui->find_prev_button->setAutoDefault(false);
    ui->find_next_button->setAutoDefault(false);
    ui->replace_button->setAutoDefault(false);
    ui->replace_all_button->setAutoDefault(false);
    ui->close_button->setAutoDefault(false);

    SetReplaceMode(false);
}

FindDialog::~FindDialog()
{
    delete ui;
}

void FindDialog::SetDocumentWindow(DocumentWindow* wnd)
{
    if (document_window != wnd)
    {
        if (document_window)
            disconnect(document_window, &DocumentWindow::SearchState, this, &FindDialog::OnSearchState);
        document_window = wnd;
        if (document_window)
            connect(document_window, &DocumentWindow::SearchState, this, &FindDialog::OnSearchState);
    }
    //the search must run in the current document - the counter and highlights belong to its tab;
    //an empty field deactivates the search and would clear the selection Activate prefills from
    if (document_window && !ui->search_edit->text().isEmpty())
        OnSearchTextChanged();
}

void FindDialog::SetReplaceMode(bool replace)
{
    replace_mode = replace;
    ui->replace_row->setVisible(replace);
    setWindowTitle(replace ? tr("Replace") : tr("Find"));
}

void FindDialog::Activate()
{
    //a selected string prefills the search - like the browsers do;
    //without a selection the field starts empty
    std::u32string selected;
    if (document_window && document_window->GetDocument() && document_window->GetDocument()->GetSelectedText(selected))
        ui->search_edit->setText(QString::fromStdU32String(selected));
    else
        ui->search_edit->clear();
    show();
    raise();
    activateWindow();
    ui->search_edit->setFocus();
    ui->search_edit->selectAll();
}

bool FindDialog::eventFilter(QObject* obj, QEvent* event)
{
    if (obj == ui->search_edit && event->type() == QEvent::KeyPress)
    {
        QKeyEvent* key = (QKeyEvent*)event;
        if (key->key() == Qt::Key_Return && (key->modifiers() & Qt::ShiftModifier))
        {
            OnFindPrevious();
            return true;
        }
    }
    return QDialog::eventFilter(obj, event);
}

void FindDialog::reject()
{
    //closing the dialog deactivates the search
    if (document_window && document_window->GetDocument())
        document_window->GetDocument()->Search(std::u32string(), false);
    QDialog::reject();
}

void FindDialog::OnSearchTextChanged()
{
    if (document_window && document_window->GetDocument())
        document_window->GetDocument()->Search(ui->search_edit->text().toStdU32String(), ui->match_case->isChecked(),
            ui->match_whole_word->isChecked());
}

void FindDialog::OnMatchCaseChanged(int state)
{
    OnSearchTextChanged();
}

void FindDialog::OnMatchWholeWordChanged(int state)
{
    OnSearchTextChanged();
}

void FindDialog::OnFindNext()
{
    if (document_window && document_window->GetDocument())
        document_window->GetDocument()->FindNext(false);
}

void FindDialog::OnFindPrevious()
{
    if (document_window && document_window->GetDocument())
        document_window->GetDocument()->FindNext(true);
}

void FindDialog::OnSearchState(uint count, uint current)
{
    if (ui->search_edit->text().isEmpty())
        ui->search_count->clear();
    else if (count == 0)
        ui->search_count->setText(tr("Not found"));
    else
        ui->search_count->setText(QString("%1/%2").arg(current + 1).arg(count));
}

void FindDialog::OnReplace()
{
    if (document_window && document_window->GetDocument())
        document_window->GetDocument()->Replace(ui->replace_edit->text().toStdU32String(), true);
}

void FindDialog::OnReplaceAll()
{
    if (document_window && document_window->GetDocument())
        document_window->GetDocument()->ReplaceAll(ui->replace_edit->text().toStdU32String(), true);
}
