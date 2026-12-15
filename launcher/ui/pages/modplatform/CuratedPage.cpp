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

#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QListWidget>
#include <QMap>
#include <QUrl>
#include <QVBoxLayout>

#include "Application.h"
#include "InstanceImportTask.h"
#include "QObjectPtr.h"
#include "net/Request.h"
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

    connect(m_list, &QListWidget::currentRowChanged, this, &CuratedPage::updateSelection);
}

void CuratedPage::openedImpl()
{
    if (!m_loaded) {
        loadList();
    }
    updateSelection();
}

void CuratedPage::loadList()
{
    if (m_job) {
        return;  // already loading
    }

    m_description->setText(tr("Loading modpacks..."));

    auto job = makeShared<NetJob>("Modpack list", APPLICATION->network());
    auto [action, response] = Net::Request::makeByteArray(QUrl(CuratedModpacks::listUrl()));
    job->addNetAction(action);
    job->setAskRetry(false);

    connect(job.get(), &NetJob::succeeded, this, [this, response] {
        // Copy the data out before the job (which owns it) is released.
        const QByteArray data = *response;
        m_job.reset();
        listLoaded(data);
    });
    connect(job.get(), &NetJob::failed, this, [this](const QString& reason) {
        m_job.reset();
        listFailed(reason);
    });

    m_job = job;
    m_job->start();
}

void CuratedPage::listLoaded(const QByteArray& data)
{
    QJsonParseError error;
    const auto doc = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError || !doc.isObject()) {
        listFailed(tr("The modpack list is not valid."));
        return;
    }

    m_packs.clear();
    m_list->clear();

    const auto entries = doc.object().value("modpacks").toArray();
    for (const auto& value : entries) {
        const auto obj = value.toObject();
        CuratedModpacks::Modpack pack;
        pack.name = obj.value("name").toString().trimmed();
        pack.description = obj.value("description").toString();
        pack.url = obj.value("url").toString().trimmed();

        // Only named packs with a plain https download link are accepted.
        const QUrl url(pack.url);
        if (pack.name.isEmpty() || !url.isValid() || url.scheme() != "https") {
            qWarning() << "Ignoring invalid modpack entry:" << pack.name << pack.url;
            continue;
        }
        m_packs.append(pack);
        m_list->addItem(pack.name);
    }

    m_loaded = true;
    m_description->setText(m_packs.isEmpty() ? tr("No modpacks are available yet.") : QString());
    updateSelection();
}

void CuratedPage::listFailed(const QString& reason)
{
    qWarning() << "Failed to load the modpack list:" << reason;
    m_loaded = false;  // try again next time the page is opened
    m_description->setText(tr("Could not load the modpack list. Check your internet connection and reopen this window.\n%1").arg(reason));
    m_dialog->setSuggestedPack();
}

void CuratedPage::updateSelection()
{
    if (!isOpened) {
        return;
    }

    const int row = m_list->currentRow();
    if (row < 0 || row >= m_packs.size()) {
        m_dialog->setSuggestedPack();
        return;
    }

    const auto& pack = m_packs.at(row);
    m_description->setText(pack.description);
    m_dialog->setSuggestedPack(pack.name, new InstanceImportTask(QUrl(pack.url), false, this, QMap<QString, QString>{}));
    m_dialog->setSuggestedIcon("default");
}
