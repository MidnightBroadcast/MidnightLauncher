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

/**
 * Where the list of offered modpacks is downloaded from each time the modpack page is opened.
 * This is the modpacks.json file at the root of the repository, so editing that file on GitHub
 * changes what the launcher offers without releasing a new version of the launcher.
 */
inline const QString& listUrl()
{
    static const QString url = QStringLiteral("https://raw.githubusercontent.com/MidnightBroadcast/MidnightLauncher/develop/modpacks.json");
    return url;
}

struct Modpack {
    QString name;         // shown in the list and used as the default instance name
    QString description;  // shown under the list when the pack is selected
    QString url;          // https download link to the modpack .zip (CurseForge format)
};

}  // namespace CuratedModpacks
