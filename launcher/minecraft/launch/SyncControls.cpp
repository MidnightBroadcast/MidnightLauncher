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

#include "SyncControls.h"

#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>

#include "Application.h"
#include "FileSystem.h"
#include "Version.h"
#include "launch/LaunchTask.h"
#include "minecraft/PackProfile.h"

namespace {

QByteArray readAll(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return file.readAll();
}

}  // namespace

SyncControls::SyncControls(LaunchTask* parent, MinecraftInstance* instance, AuthSessionPtr session, Mode mode)
    : LaunchStep(parent), m_instance(instance), m_session(std::move(session)), m_mode(mode)
{}

std::optional<SyncControls::Target> SyncControls::target()
{
    if (!APPLICATION->settings()->get("SyncControls").toBool()) {
        return std::nullopt;
    }
    // Controls are kept per account. Demo sessions have no real account to keep them for.
    if (!m_session || m_session->launchMode == LaunchMode::Demo) {
        return std::nullopt;
    }
    static const QRegularExpression validId("^[0-9a-fA-F-]{1,64}$");
    if (!validId.match(m_session->uuid).hasMatch()) {
        return std::nullopt;
    }

    Target t;
    t.optionsFile = FS::PathCombine(m_instance->gameRoot(), "options.txt");

    // Work out which way this instance writes its key bindings: from the file if it already has some,
    // otherwise from the Minecraft version (names from 1.13 on, numbers before).
    const auto existing = readAll(t.optionsFile).toStdString();
    if (auto detected = ControlsOptions::detectFormat(existing)) {
        t.format = *detected;
    } else {
        const Version mcVersion(m_instance->getPackProfile()->getComponentVersion("net.minecraft"));
        t.format = mcVersion >= Version("1.13") ? ControlsOptions::Format::Modern : ControlsOptions::Format::Legacy;
    }

    const QString suffix = t.format == ControlsOptions::Format::Modern ? QStringLiteral("modern") : QStringLiteral("legacy");
    t.storeFile = FS::PathCombine(FS::PathCombine(APPLICATION->dataRoot(), "controls"), QString("%1.%2.txt").arg(m_session->uuid, suffix));
    return t;
}

void SyncControls::executeTask()
{
    if (auto t = target()) {
        if (m_mode == Mode::LoadBeforeLaunch) {
            load(*t);
        } else {
            save(*t);
        }
    }
    emitSucceeded();
}

void SyncControls::finalize()
{
    // only the loading step has a game run behind it that may need saving
    if (m_mode != Mode::LoadBeforeLaunch || !m_loaded) {
        return;
    }
    if (auto t = target()) {
        save(*t);
    }
}

void SyncControls::load(const Target& t)
{
    const QByteArray stored = readAll(t.storeFile);
    if (stored.isEmpty()) {
        m_loaded = true;  // nothing saved yet; the first modpack played will provide the controls
        return;
    }

    const auto bindings = ControlsOptions::parseStore(stored.toStdString(), t.format);
    const auto current = readAll(t.optionsFile).toStdString();
    const auto updated = ControlsOptions::apply(current, bindings, t.format);
    m_loaded = true;

    if (updated == current) {
        return;
    }
    if (auto result = FS::write(t.optionsFile, QByteArray::fromStdString(updated)); !result) {
        emit logLine(tr("Could not apply your saved key bindings: %1").arg(result.error()), MessageLevel::Warning);
        return;
    }
    emit logLine(tr("Applied your saved key bindings (%1 bindings).").arg(static_cast<int>(bindings.size())), MessageLevel::Launcher);
}

void SyncControls::save(const Target& t)
{
    const auto fromGame = ControlsOptions::extract(readAll(t.optionsFile).toStdString(), t.format);
    if (fromGame.empty()) {
        return;  // the game did not write an options.txt (for example it never started)
    }

    // keep bindings from other modpacks (for example mod keys) that this one does not have
    auto merged = ControlsOptions::parseStore(readAll(t.storeFile).toStdString(), t.format);
    for (const auto& [name, value] : fromGame) {
        merged[name] = value;
    }
    const auto text = ControlsOptions::serializeStore(merged);
    if (QByteArray::fromStdString(text) == readAll(t.storeFile)) {
        return;
    }

    if (!FS::ensureFolderPathExists(QFileInfo(t.storeFile).absolutePath())) {
        emit logLine(tr("Could not create the folder for your saved key bindings."), MessageLevel::Warning);
        return;
    }
    if (auto result = FS::write(t.storeFile, QByteArray::fromStdString(text)); !result) {
        emit logLine(tr("Could not save your key bindings: %1").arg(result.error()), MessageLevel::Warning);
        return;
    }
    emit logLine(tr("Saved your key bindings for your other modpacks."), MessageLevel::Launcher);
}
