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

#include <QList>
#include <QWidget>

#include "modplatform/CuratedModpacks.h"
#include "net/NetJob.h"
#include "ui/pages/BasePage.h"

class NewInstanceDialog;
class QLabel;
class QListWidget;

/** Downloads the modpack list (modpacks.json) and installs the selected modpack. */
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
    void loadList();
    void listLoaded(const QByteArray& data);
    void listFailed(const QString& reason);

    NewInstanceDialog* m_dialog = nullptr;
    QListWidget* m_list = nullptr;
    QLabel* m_description = nullptr;
    QList<CuratedModpacks::Modpack> m_packs;
    NetJob::Ptr m_job;
    bool m_loaded = false;
};
