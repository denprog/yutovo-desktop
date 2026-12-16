/*
 * Yutovo Desktop
 * Copyright (C) 2022-2026 Yutovo developers. All rights reserved.
 * This file is a part of the Yutovo project
 * SPDX-License-Identifier: GPL-3.0-only
 */

#ifndef __COMMAND_MAP_H__
#define __COMMAND_MAP_H__

#include <QKeySequence>
#include <QWidget>
#include <functional>
#include <map>
#include <variant>
#include <yutovo-editor/document.h>

namespace yutovo
{

enum CommandContext
{
    Everywhere = 1,
    Text,
    Formula
};

struct CommandMap
{
    QKeySequence shortcut;
    QChar symbol;
    std::string command;
    CommandContext context = CommandContext::Everywhere;
};

struct CommandMapVoid : CommandMap
{
    void operator()()
    {
        func();
    }

    std::function<void ()> func;
};

struct CommandMapString : CommandMap
{
    void operator()(const std::string& param)
    {
        func(param);
    }

    std::function<void (const std::string&)> func;
};

typedef std::variant<CommandMapVoid, CommandMapString> CommandMapVariant;

class ShortcutsMap
{
public:
    ShortcutsMap() = default;

    void Init(DocumentPtr _document, QWidget* document_widget);

    bool Call(const QKeySequence& shortcut, QChar symbol, const EditorState& editor_state);

    static QKeySequence GetShortcut(const std::string& command);

private:
    static void RegisterShortcut(const QKeySequence& shortcut, const std::string& command);

    void Add(QKeySequence shortcut, std::string command, std::function<void (void)> func, CommandContext context = CommandContext::Everywhere);
    void Add(QKeySequence shortcut, QChar symbol, std::string command, std::function<void (void)> func, 
        CommandContext context = CommandContext::Everywhere);
    
    void Add(QKeySequence shortcut, std::string command, std::function<void (const std::string&)> func, 
        CommandContext context = CommandContext::Everywhere);
    void Add(QKeySequence shortcut, QChar symbol, std::string command, std::function<void (const std::string&)> func, 
        CommandContext context = CommandContext::Everywhere);

    void Add(QKeySequence shortcut, std::function<void ()> func);

private:
    DocumentPtr document;
    std::vector<CommandMapVariant> command_maps;

    static std::map<std::string, QKeySequence> command_shortcuts;
};

}

#endif
