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

#include "launch/LaunchStep.h"
#include "minecraft/ControlsOptions.h"
#include "minecraft/MinecraftInstance.h"
#include "minecraft/auth/AuthSession.h"

/**
 * Shares the player's key bindings between all modpacks they play with the same account.
 *
 * LoadBeforeLaunch writes the account's saved bindings into the instance's options.txt.
 * SaveAfterExit reads them back after the game closes so the next modpack gets any changes.
 */
class SyncControls : public LaunchStep {
    Q_OBJECT

   public:
    enum class Mode { LoadBeforeLaunch, SaveAfterExit };

    SyncControls(LaunchTask* parent, MinecraftInstance* instance, AuthSessionPtr session, Mode mode);
    ~SyncControls() override = default;

    void executeTask() override;
    bool canAbort() const override { return false; }
    // safety net: also saves when the launch ends early (for example when the game crashes)
    void finalize() override;

   private:
    struct Target {
        QString optionsFile;
        QString storeFile;
        ControlsOptions::Format format;
    };
    // empty when syncing is switched off or not possible for this launch
    std::optional<Target> target();

    void load(const Target& t);
    void save(const Target& t);

    MinecraftInstance* m_instance;
    AuthSessionPtr m_session;
    Mode m_mode;
    bool m_loaded = false;
};
