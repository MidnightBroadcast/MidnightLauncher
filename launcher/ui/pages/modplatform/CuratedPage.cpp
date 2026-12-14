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

#include "CuratedPage.h"

#include <QLabel>
#include <QListWidget>
#include <QMap>
#include <QUrl>
#include <QVBoxLayout>

#include "InstanceImportTask.h"
#include "modplatform/CuratedModpacks.h"
#include "ui/dialogs/NewInstanceDialog.h"

CuratedPage::CuratedPage(NewInstanceDialog* dialog, QWidget* parent) : QWidget(parent), m_dialog(dialog)
{
    auto* layout = new QVBoxLayout(this);

    m_list = new QListWidget(this);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    layout->addWidget(m_list, 1);

    m_description = new QLabel(this);
    m_description->setWordWrap(true);
    layout->addWidget(m_description);

    const auto& packs = CuratedModpacks::all();
    for (const auto& pack : packs) {
        m_list->addItem(pack.name);
    }
    if (packs.isEmpty()) {
        m_description->setText(tr("No modpacks are available yet."));
    }

    connect(m_list, &QListWidget::currentRowChanged, this, &CuratedPage::updateSelection);
}

void CuratedPage::openedImpl()
{
    updateSelection();
}

void CuratedPage::updateSelection()
{
    if (!isOpened) {
        return;
    }

    const auto& packs = CuratedModpacks::all();
    const int row = m_list->currentRow();
    if (row < 0 || row >= packs.size()) {
        m_dialog->setSuggestedPack();
        return;
    }

    const auto& pack = packs.at(row);
    m_description->setText(pack.description);
    m_dialog->setSuggestedPack(pack.name, new InstanceImportTask(QUrl(pack.url), false, this, QMap<QString, QString>{}));
    m_dialog->setSuggestedIcon("default");
}
