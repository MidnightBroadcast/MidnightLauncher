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
#include <QString>

namespace CuratedModpacks {

struct Modpack {
    QString name;         // shown in the list and used as the default instance name
    QString description;  // shown under the list when the pack is selected
    QString url;          // direct download link to the modpack .zip (CurseForge format)
};

/**
 * The only modpacks this launcher offers for installation.
 *
 * Add one entry per modpack, for example:
 *
 *     { QStringLiteral("Midnight SMP"),
 *       QStringLiteral("The modpack for our survival server."),
 *       QStringLiteral("https://github.com/MidnightBroadcast/MidnightLauncher/releases/download/packs/MidnightSMP-1.0.zip") },
 *
 * While this list is empty the launcher offers no modpacks at all.
 */
inline const QList<Modpack>& all()
{
    static const QList<Modpack> packs = {};
    return packs;
}

}  // namespace CuratedModpacks
