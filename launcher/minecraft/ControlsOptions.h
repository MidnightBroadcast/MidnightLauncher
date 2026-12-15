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

#include <map>
#include <optional>
#include <string>

/**
 * Helpers for sharing Minecraft key bindings (the `key_*` lines of options.txt) between instances.
 *
 * Deliberately free of Qt so it can be tested on its own.
 *
 * Minecraft stores bindings in two incompatible ways: before 1.13 as numbers (`key_key.attack:-100`)
 * and from 1.13 on as names (`key_key.attack:key.mouse.left`). The two are never mixed up here.
 */
namespace ControlsOptions {

enum class Format {
    Legacy,  // numeric key codes, Minecraft before 1.13
    Modern,  // named keys, Minecraft 1.13 and later
};

// binding name including the "key_" prefix -> value
using Bindings = std::map<std::string, std::string>;

/** Which format a single binding value is written in. */
Format formatOfValue(const std::string& value);

/** The format used by the `key_*` lines of an options.txt, or nothing if it has none. */
std::optional<Format> detectFormat(const std::string& optionsText);

/** All valid key bindings of the given format found in an options.txt. */
Bindings extract(const std::string& optionsText, Format format);

/**
 * Returns the options.txt text with the given bindings written into it: existing lines are updated in
 * place, missing ones are appended. Every other line is left untouched. Bindings of the other format
 * are ignored. Returns the text unchanged if nothing needs to change.
 */
std::string apply(const std::string& optionsText, const Bindings& bindings, Format format);

/** Reads / writes the small files in which the bindings are kept for each account. */
Bindings parseStore(const std::string& text, Format format);
std::string serializeStore(const Bindings& bindings);

}  // namespace ControlsOptions
