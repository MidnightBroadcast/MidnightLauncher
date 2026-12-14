// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Midnight Launcher - Minecraft Launcher
 *  Copyright (C) 2026 Midnight Launcher Contributors
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#pragma once

#include <QWidget>

#include "ui/pages/BasePage.h"

class NewInstanceDialog;
class QLabel;
class QListWidget;

/** Lists the modpacks from modplatform/CuratedModpacks.h and installs the selected one. */
class CuratedPage : public QWidget, public BasePage {
    Q_OBJECT

   public:
    explicit CuratedPage(NewInstanceDialog* dialog, QWidget* parent = nullptr);
    ~CuratedPage() override = default;

    QString displayName() const override { return tr("Modpacks"); }
    QIcon icon() const override { return QIcon::fromTheme("new"); }
    QString id() const override { return "curated"; }
    QString helpPage() const override { return "Zip-import"; }
    bool shouldDisplay() const override { return true; }
    void retranslate() override {}
    void openedImpl() override;

   private slots:
    void updateSelection();

   private:
    NewInstanceDialog* m_dialog = nullptr;
    QListWidget* m_list = nullptr;
    QLabel* m_description = nullptr;
};
