/*
 * Yutovo Desktop
 * Copyright (C) 2022-2026 Yutovo developers. All rights reserved.
 * This file is a part of the Yutovo project
 * SPDX-License-Identifier: GPL-3.0-only
 */

#include "result_settings_form.h"
#include "ui_result_settings_form.h"

//ResultSettingsForm

ResultSettingsForm::ResultSettingsForm(yutovo::Config& _config, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ResultSettingsForm),
    config(_config)
{
    ui->setupUi(this);

    ui->result_auto_advance->setChecked(config.auto_result.result_auto_advance);

    FillResultsOrder();

    ui->real_precision->setValue(config.real_result.precision);
    ui->real_exp->setValue(config.real_result.exp);
    ui->real_default_angle_measure->setCurrentIndex((int)config.real_result.default_angle_measure);
    ui->real_result_angle_measure->setCurrentIndex((int)config.real_result.result_angle_measure);
    ui->real_show_angle_measure->setChecked(config.real_result.show_angle_measure);

    ui->integer_default_notation->setCurrentIndex((int)config.integer_result.default_notation);
    ui->integer_result_notation->setCurrentIndex((int)config.integer_result.result_notation);
    ui->integer_show_notation->setChecked(config.integer_result.show_notation);

    ui->rational_fraction_form->setCurrentIndex((int)config.rational_result.fraction_form);

    ui->complex_precision->setValue((int)config.complex_result.precision);
    ui->complex_exp->setValue(config.complex_result.exp);
    ui->complex_form->setCurrentIndex((int)config.complex_result.form);
    ui->complex_results_count->setValue(config.complex_result.max_count);
    ui->complex_default_angle_measure->setCurrentIndex((int)config.complex_result.default_angle_measure);
    ui->complex_result_angle_measure->setCurrentIndex((int)config.complex_result.result_angle_measure);
    ui->complex_show_angle_measure->setChecked(config.complex_result.show_angle_measure);

    connect(ui->up_result_order, &QAbstractButton::clicked, this, &ResultSettingsForm::OnUpResultOrderClicked);
    connect(ui->down_result_order, &QAbstractButton::clicked, this, &ResultSettingsForm::OnDownResultOrderClicked);
    connect(ui->auto_result_order, &QListWidget::itemChanged, this, &ResultSettingsForm::OnResultOrderItemChanged);
}

ResultSettingsForm::~ResultSettingsForm()
{
    config.real_result.precision = ui->real_precision->value();
    config.real_result.exp = ui->real_exp->value();
    config.real_result.default_angle_measure = (AngleMeasure)ui->real_default_angle_measure->currentIndex();
    config.real_result.result_angle_measure = (AngleMeasure)ui->real_result_angle_measure->currentIndex();
    config.real_result.show_angle_measure = ui->real_show_angle_measure->isChecked();

    config.integer_result.default_notation = (Notation)ui->integer_default_notation->currentIndex();
    config.integer_result.result_notation = (Notation)ui->integer_result_notation->currentIndex();
    config.integer_result.show_notation = ui->integer_show_notation->isChecked();

    config.rational_result.fraction_form = (ui->rational_fraction_form->currentIndex() == 0 ? FractionForm::Proper : FractionForm::Improper);

    config.complex_result.precision = ui->complex_precision->value();
    config.complex_result.exp = ui->complex_exp->value();
    config.complex_result.form = (ComplexForm)ui->complex_form->currentIndex();
    config.complex_result.max_count = ui->complex_results_count->value();
    config.complex_result.default_angle_measure = (AngleMeasure)ui->complex_default_angle_measure->currentIndex();
    config.complex_result.result_angle_measure = (AngleMeasure)ui->complex_result_angle_measure->currentIndex();
    config.complex_result.show_angle_measure = ui->complex_show_angle_measure->isChecked();

    config.auto_result.result_auto_advance = ui->result_auto_advance->isChecked();
    config.auto_result.real_result = config.real_result;
    config.auto_result.integer_result = config.integer_result;
    config.auto_result.rational_result = config.rational_result;
    config.auto_result.complex_result = config.complex_result;
    config.auto_result.symbolic_real_result = config.real_result;
    config.auto_result.symbolic_rational_result = config.rational_result;
    config.auto_result.symbolic_complex_result = config.complex_result;

    delete ui;
}

void ResultSettingsForm::OnUpResultOrderClicked()
{
    int p = ui->auto_result_order->currentRow();
    if (p <= 0)
        return;
    auto& results_order = config.auto_result.results_order;
    auto r = results_order[p - 1];
    results_order[p - 1] = results_order[p];
    results_order[p] = r;
    auto& results_enabled = config.auto_result.results_enabled;
    auto e = results_enabled[p - 1];
    results_enabled[p - 1] = results_enabled[p];
    results_enabled[p] = e;
    FillResultsOrder();
    ui->auto_result_order->setCurrentRow(p - 1);
}

void ResultSettingsForm::OnDownResultOrderClicked()
{
    int p = ui->auto_result_order->currentRow();
    if (p < 0 || p >= (int)(sizeof(Config::AutoResultConfig::results_order) / sizeof(Config::AutoResultConfig::results_order[0])) - 1)
        return;
    auto& results_order = config.auto_result.results_order;
    auto r = results_order[p + 1];
    results_order[p + 1] = results_order[p];
    results_order[p] = r;
    auto& results_enabled = config.auto_result.results_enabled;
    auto e = results_enabled[p + 1];
    results_enabled[p + 1] = results_enabled[p];
    results_enabled[p] = e;
    FillResultsOrder();
    ui->auto_result_order->setCurrentRow(p + 1);
}

void ResultSettingsForm::OnResultOrderItemChanged(QListWidgetItem *item)
{
    int p = ui->auto_result_order->row(item);
    if (p < 0)
        return;
    if (item->checkState() == Qt::Checked)
    {
        config.auto_result.results_enabled[p] = true;
        return;
    }
    //at least one result type must stay enabled
    bool any_enabled = false;
    for (size_t i = 0; i < sizeof(Config::AutoResultConfig::results_enabled) / sizeof(Config::AutoResultConfig::results_enabled[0]); ++i)
        any_enabled = any_enabled || (i != (size_t)p && config.auto_result.results_enabled[i]);
    if (any_enabled)
        config.auto_result.results_enabled[p] = false;
    else
    {
        QSignalBlocker blocker(ui->auto_result_order);
        item->setCheckState(Qt::Checked);
    }
}

void ResultSettingsForm::FillResultsOrder()
{
    QSignalBlocker blocker(ui->auto_result_order);
    ui->auto_result_order->clear();

    for (size_t i = 0; i < sizeof(Config::AutoResultConfig::results_order) / sizeof(Config::AutoResultConfig::results_order[0]); ++i)
    {
        QString label;
        switch (config.auto_result.results_order[i])
        {
        case ResultType::REAL:
            label = tr("Real");
            break;
        case ResultType::INTEGER:
            label = tr("Integer");
            break;
        case ResultType::RATIONAL:
            label = tr("Rational");
            break;
        case ResultType::COMPLEX:
            label = tr("Complex");
            break;
        case ResultType::ARRAY_REAL:
            label = tr("Array of real");
            break;
        case ResultType::SYMBOLIC_REAL:
            label = tr("Symbolic real");
            break;
        case ResultType::SYMBOLIC_RATIONAL:
            label = tr("Symbolic rational");
            break;
        case ResultType::SYMBOLIC_COMPLEX:
            label = tr("Symbolic complex");
            break;
        case ResultType::VECTOR_REAL:
            label = tr("Vector of real");
            break;
        case ResultType::VECTOR_RATIONAL:
            label = tr("Vector of rational");
            break;
        case ResultType::VECTOR_COMPLEX:
            label = tr("Vector of complex");
            break;
        default:
            continue;
        }

        QListWidgetItem *item = new QListWidgetItem(label, ui->auto_result_order);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(config.auto_result.results_enabled[i] ? Qt::Checked : Qt::Unchecked);
    }
}
