/*
 * Yutovo Desktop
 * Copyright (C) 2022-2026 Yutovo developers. All rights reserved.
 * This file is a part of the Yutovo project
 * SPDX-License-Identifier: GPL-3.0-only
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include <QLabel>
#include <QFrame>
#include <QFontComboBox>
#include <QSettings>
#include <QTranslator>
#include <QProcess>
#include <QPointer>
#include <QPrinter>
#include <QSortFilterProxyModel>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTimer>
#include <QColor>
#include <yutovo-editor/document.h>
#include <yutovo-logger/logger.h>
#include "ui_mainwindow.h"
#include "qt_pdf_window.h"
#include <cstring>
#include <sstream>
#include <filesystem>

class QMenu;
class QPushButton;
class DocumentWindow;
class FindDialog;

QT_BEGIN_NAMESPACE
namespace Ui
{
class MainWindow;
}
QT_END_NAMESPACE

using namespace yutovo;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void Start(QString filename = "");

    void OpenFile(QString file_name);

    QString GetCurrentDocumentPath() const;

protected:
    void changeEvent(QEvent* event) override;
    void closeEvent(QCloseEvent *event) override;
    bool focusNextPrevChild(bool next) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    
#ifdef TEST_APP
public:
#else
private:
#endif
    void SetupGuiActions();

    void AddEditorTab(const QString name, const QString tooltip);

    DocumentPtr GetCurrentDocument();

    void CreateActions();
    void CreateAlgebraToolbar();
    void CreateTrigonometryToolbar();
    void CreateHyperbolicToolbar();
    void CreateFunctionsToolbar();
    void CreateGreekToolbar();
    void CreateCurrenciesToolbar();
    void CreateGraphsToolbar();
    void CreateMatrixToolbar();
    void CreateLogicalToolbar();
    void CreateCalculusToolbar();
    void CreateStatusBar();

    void UpdateActionToolTips();

    void SetFocus();

    void New();
    void Open();
    void OpenRecentFile();
    void OpenLibraryFile();
    void Save();
    void SaveFile(int index);
    void SaveFileAsName();
    void SaveFileAs(int index);
    void SaveAll();
    void Close();
    void CloseAll();
    void CloseOthers();
    void ExportToHtml();
    void ExportToPdf();
    void Print();
    void Settings();
    void Exit();

    void Copy();
    void Paste();
    void Cut();
    void SelectAll();

    void Link();

    void OnGraphFormat();

    void Properties();

    void Recalculate();

    void Undo();
    void Redo();

    void TermsOfUse();
    void PrivacyPolicy();
    void About();
    void WhatsNew();
    void Feedback();

    void StandardToolbar();
    void FormatToolbar();
    void AlgebraToolbar();
    void TrigonometryToolbar();
    void HyperbolicToolbar();
    void FunctionsToolbar();
    void GreekToolbar();
    void CurrencyToolbar();
    void GraphToolbar();
    void MatrixToolbar();
    void LogicalToolbar();
    void CalculusToolbar();

    void StatusBar();

private slots:
    void InitializeEditor();
    void CheckVersionAndShowWhatsNew();
    void CheckForUpdates();
    void OnUpdateReplyFinished(QNetworkReply* reply);
    void OnNextEditorTab();
    void OnPrevEditorTab();
    void OnScaleChanged(const float scale);
    bool OnCloseEditorTab(int index);
    void OnEditorChanged(int index);

    void OnLinkClicked(const std::u32string& url);

    void OnInsertCode();

    void OnInsertTextBlock();

    void OnFind();
    void OnFindReplace();
    void OnFindDialogRejected();

    void OnUnorderedList(QAction* marker_action);
    void OnNumberedList(QAction* variant_action);

    void OnCurrentScaleChanged(int index);
    void OnCurrentScaleEditingFinished();
    void OnCurrentParagraphFormatChanged(const QString& format);
    void OnCurrentFontChanged(const QFont& font);
    void OnCurrentSizeEditingFinished();
    void OnCurrentSizeChanged(int index);

    void OnAlignLeft();
    void OnAlignRight();
    void OnAlignCenter();
    void OnAlignJustify();

    void OnBold();
    void OnItalic();
    void OnUnderline();
    void OnStrikethrough();
    void OnTextSubscript();
    void OnTextSuperscript();
    void OnTextColor();
    void OnBgTextColor();
    void OnLink();

    void OnPlus();
    void OnMinus();
    void OnMultiply();
    void OnDivision();
    void OnSquareRoot();
    void OnNthRoot();
    void OnPower();
    void OnSubscript();
    void OnSum();
    void OnProduct();
    void OnRoundBrackets();
    void OnSquareBrackets();
    void OnModuleBrackets();
    void OnRadian();
    void OnDegree();
    void OnMinute();
    void OnSecond();
    void OnGrad();
    void OnAssignment();
    void OnUnit();
    void OnEquation();
    void OnSystem();
    void OnEqual();
    void OnGreater();
    void OnLess();
    void OnGreaterEqual();
    void OnLessEqual();
    void OnNotEqual();
    void OnInfinity();

    void OnSin();
    void OnCos();
    void OnTg();
    void OnCtg();
    void OnSec();
    void OnCsc();
    void OnArcsin();
    void OnArccos();
    void OnArctg();
    void OnArcctg();
    void OnArcsec();
    void OnArccsc();

    void OnSinh();
    void OnCosh();
    void OnTgh();
    void OnCtgh();
    void OnSech();
    void OnCsch();
    void OnArsinh();
    void OnArcosh();
    void OnArtgh();
    void OnArctgh();
    void OnArsech();
    void OnArcsch();

    void OnExp();
    void OnLn();
    void OnLg();
    void OnLog();
    void OnInt();
    void OnFract();
    void OnRound();

    void OnGreekLetter();

    void OnCurrency();

    void GraphLine();
    void GraphSurface();
    void GraphHistogram();

    void OnAnd();
    void OnOr();
    void OnXor();
    void OnNot();
    
    void OnDefiniteIntegral();
    void OnIndefiniteIntegral();
    void OnLimit();
    void OnDerivative();
    void OnSecondDerivative();
    void OnPartialDerivative();
    void OnDerivativeAtPoint();
    void OnFunctionAtPoint();
    void OnEvaluationBar();
    void OnMatrix();
    void OnDeterminant();
    void OnVector();
    void OnVectorElement();
    void OnFunctionX();
    void OnFunctionXY();

    void OnCaretMoved(const EditorState editor_state);
    void OnDocumentChanged(const bool changed);
    void OnSaveResult(const uint task_id, IOResult result);
    void OnLoadResult(const uint task_id, IOResult result);
    void OnLoadInclude(const uint task_id, const QString& file_name);
    void OnClipboardCopyResult(CopyResult result);
    void OnClipboardPasteResult(PasteResult result);
    void OnPdfExportResult(const std::vector<uint8_t>& pdf, const yutovo::PdfResult result);

#ifdef REMOTE_SOLVER
    void OnServiceStatus(IOResult result);
#endif

#ifdef TEST_APP
public:
#else
private:
#endif
    void FillScales();
    void FillParagraphFormats();
    void FillSizes(const QFont& font);

    void WriteSettings();
    void ReadSettings();

    void UpdateFontSize();
    void UpdateCopyPaste();
    void UpdateRecentFiles(const QString add_file_name = "");
    void UpdateLibraryMenu(QMenu* library_menu, const QString start_topic, const QString except_topic);

    struct PrintRenderResult
    {
        std::vector<uint8_t> pdf;
        PdfResult result = PdfResult::Error;
        int caret_page = 0; //1-based page containing the caret (when requested)
        bool timed_out = false;
    };

    PrintRenderResult RenderPrintPdf(DocumentWindow* w, Config& print_config, TextFormat& f, const Size& pdf_page_size, const QMarginsF& margins, int first_page, int last_page, bool need_caret_page);

    static bool IsSupportedFile(const QUrl& url);

    static QString PathToQString(const std::filesystem::path& p);

    static void ClearMenuActions(QMenu* menu);

    void InstallTranslation(const yutovo_calculator::Language language);

    void UpdateCaption(int tab = -1, bool update_title = true);

    void UpdateLocaleMessage();
    void UpdateDocumentOnlineLink();

    void EnableButtons(bool enable);

    QString LanguageToString(yutovo_calculator::Language lang);

    QString GetUpdateSystemString();

    static QIcon LoadIcon(const QString& path);

#ifdef REMOTE_SOLVER
    void RestartService();
#endif

public:
    static QString GetLibraryDir();
    static QString GetTranslationDir(QString filename);

#ifdef TEST_APP
public:
#else
private:
#endif
    friend class DocumentWindow;
    friend class PromptForm;

    Ui::MainWindow *ui;

    yutovo::Config config;
    QSettings settings;

    std::unique_ptr<QtPdfWindow> pdf_window;

    QPointer<FindDialog> find_dialog;

    std::unique_ptr<QProcess> service;

    QTranslator desktop_translator, editor_translator, qt_translator;

    QString dialog_file_name; //file name to be loaded/saved
    QString startup_filename;
    bool startup_first_run = false;
    bool startup_initialized = false;
    std::map<uint, int> loading_files; //files being loaded by tabs
    std::map<uint, QString> loading_includes; //include files being loaded, associated with the task id

    std::u32string clipboard_json;
    std::u32string clipboard_text;
    std::vector<unsigned char> clipboard_image;

    QMenu* recent_files_menu = nullptr;
    int recent_files_count = 10;
    QList<QString> recent_files;

    QColor last_icon_color; //window text color the toolbar icons were tinted with
    bool icon_refresh_pending = false; //a deferred gui rebuild for new icon colors was queued

    bool block_scale_slots = false;
    QComboBox* scale_combo = nullptr;

    bool block_format_slots = false;
    QComboBox* paragraph_format_combo = nullptr;
    QPushButton* unordered_list_button = nullptr;
    QPushButton* numbered_list_button = nullptr;
    
    QFontComboBox* family_combo = nullptr;
    QComboBox* size_combo = nullptr;

    int last_font_size = 0;

    bool exit_after_save = false;
    DocumentWindow* close_tab_after_save = nullptr; //tab to close after the pending save finishes; nullptr = no pending close

    std::map<uint, int> save_tasks;

    StringFormat string_format;

    QAction* save_action = nullptr;
    QAction* save_all_action = nullptr;
    QAction* save_as_action = nullptr;
    QAction* close_action = nullptr;
    QAction* close_all_action = nullptr;
    QAction* close_others_action = nullptr;

    QAction* export_html_action = nullptr;
    QAction* export_pdf_action = nullptr;
    QAction* print_action = nullptr;

    QAction* find_action = nullptr;
    QAction* replace_action = nullptr;
    QAction* undo_action = nullptr;
    QAction* redo_action = nullptr;

    QAction* copy_action = nullptr;
    QAction* paste_action = nullptr;
    QAction* cut_action = nullptr;
    QAction* select_all_action = nullptr;

    QAction* properties_action = nullptr;

    QAction* calculator_action = nullptr;

    QAction* text_block_action = nullptr;

    QAction* recalculate_action = nullptr;

    QAction* align_left_action = nullptr;
    QAction* align_right_action = nullptr;
    QAction* align_center_action = nullptr;
    QAction* align_justify_action = nullptr;

    QAction* bold_action = nullptr;
    QAction* italic_action = nullptr;
    QAction* underline_action = nullptr;
    QAction* strikethrough_action = nullptr;
    QAction* subscript_action = nullptr;
    QAction* superscript_action = nullptr;

    QAction* text_color_action = nullptr;
    QAction* bg_text_color_action = nullptr;
    QAction* link_action = nullptr;

    QAction* standard_toolbar_action = nullptr;
    QAction* format_toolbar_action = nullptr;
    QAction* algebra_toolbar_action = nullptr;
    QAction* trigonometry_toolbar_action = nullptr;
    QAction* hyperbolic_toolbar_action = nullptr;
    QAction* functions_toolbar_action = nullptr;
    QAction* greek_toolbar_action = nullptr;
    QAction* currency_toolbar_action = nullptr;
    QAction* status_bar_action = nullptr;
    QAction* graph_toolbar_action = nullptr;
    QAction* matrix_toolbar_action = nullptr;
    QAction* logical_toolbar_action = nullptr;
    QAction* calculus_toolbar_action = nullptr;

    QToolBar* standard_toolbar = nullptr;
    QToolBar* format_toolbar = nullptr;
    QToolBar* algebra_toolbar = nullptr;
    QToolBar* trigonometry_toolbar = nullptr;
    QToolBar* hyperbolic_toolbar = nullptr;
    QToolBar* functions_toolbar = nullptr;
    QToolBar* greek_toolbar = nullptr;
    QToolBar* currency_toolbar = nullptr;
    QToolBar* graph_toolbar = nullptr;
    QToolBar* matrix_toolbar = nullptr;
    QToolBar* logical_toolbar = nullptr;
    QToolBar* calculus_toolbar = nullptr;

    QList<QString> last_documents;

    QLabel* locale_status = nullptr;

    QLabel* link_label = nullptr;
    QFrame* status_separator = nullptr;
    QLabel* document_online_label = nullptr;

    QNetworkAccessManager* update_network_manager = nullptr;
    QTimer* update_timer = nullptr;

    Logger* logger = nullptr;
};

#endif
