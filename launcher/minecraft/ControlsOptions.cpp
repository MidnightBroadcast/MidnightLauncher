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

#include "ControlsOptions.h"

#include <algorithm>
#include <vector>

namespace ControlsOptions {

namespace {

constexpr const char* kPrefix = "key_";

bool isPlainText(const std::string& s)
{
    return std::all_of(s.begin(), s.end(), [](unsigned char c) { return c >= 0x20 && c != 0x7f; });
}

// Splits a "name:value" line into its parts. Only well-formed `key_*` bindings are accepted.
bool parseBinding(const std::string& line, std::string& name, std::string& value)
{
    if (line.compare(0, 4, kPrefix) != 0) {
        return false;
    }
    const auto colon = line.find(':');
    if (colon == std::string::npos || colon <= 4 || colon + 1 >= line.size()) {
        return false;
    }
    name = line.substr(0, colon);
    value = line.substr(colon + 1);
    return isPlainText(name) && isPlainText(value);
}

// Splits text into lines without their line endings.
std::vector<std::string> splitLines(const std::string& text)
{
    std::vector<std::string> lines;
    size_t start = 0;
    while (start <= text.size()) {
        auto end = text.find('\n', start);
        if (end == std::string::npos) {
            if (start < text.size()) {
                lines.push_back(text.substr(start));
            }
            break;
        }
        auto line = text.substr(start, end - start);
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(std::move(line));
        start = end + 1;
    }
    return lines;
}

}  // namespace

Format formatOfValue(const std::string& value)
{
    size_t i = (!value.empty() && value[0] == '-') ? 1 : 0;
    if (i >= value.size()) {
        return Format::Modern;
    }
    for (; i < value.size(); i++) {
        if (value[i] < '0' || value[i] > '9') {
            return Format::Modern;
        }
    }
    return Format::Legacy;
}

std::optional<Format> detectFormat(const std::string& optionsText)
{
    int legacy = 0;
    int modern = 0;
    for (const auto& line : splitLines(optionsText)) {
        std::string name, value;
        if (!parseBinding(line, name, value)) {
            continue;
        }
        (formatOfValue(value) == Format::Legacy ? legacy : modern)++;
    }
    if (legacy == 0 && modern == 0) {
        return std::nullopt;
    }
    return legacy > modern ? Format::Legacy : Format::Modern;
}

Bindings extract(const std::string& optionsText, Format format)
{
    Bindings result;
    for (const auto& line : splitLines(optionsText)) {
        std::string name, value;
        if (parseBinding(line, name, value) && formatOfValue(value) == format) {
            result[name] = value;
        }
    }
    return result;
}

std::string apply(const std::string& optionsText, const Bindings& bindings, Format format)
{
    if (bindings.empty()) {
        return optionsText;
    }

    const bool crlf = optionsText.find("\r\n") != std::string::npos;
    const std::string eol = crlf ? "\r\n" : "\n";

    auto lines = splitLines(optionsText);
    Bindings pending;
    for (const auto& [name, value] : bindings) {
        // Never write anything that is not a clean binding of the requested format.
        if (name.compare(0, 4, kPrefix) == 0 && name.size() > 4 && name.find(':') == std::string::npos && isPlainText(name) &&
            isPlainText(value) && !value.empty() && formatOfValue(value) == format) {
            pending[name] = value;
        }
    }

    bool changed = false;
    for (auto& line : lines) {
        std::string name, value;
        if (!parseBinding(line, name, value)) {
            continue;
        }
        auto it = pending.find(name);
        if (it == pending.end()) {
            continue;
        }
        const bool sameFormat = formatOfValue(value) == format;
        if (sameFormat && value != it->second) {
            line = name + ":" + it->second;
            changed = true;
        }
        pending.erase(it);  // handled (or deliberately left alone because the file uses the other format)
    }

    for (const auto& [name, value] : pending) {
        lines.push_back(name + ":" + value);
        changed = true;
    }

    if (!changed) {
        return optionsText;
    }

    std::string out;
    for (const auto& line : lines) {
        out += line;
        out += eol;
    }
    return out;
}

Bindings parseStore(const std::string& text, Format format)
{
    return extract(text, format);
}

std::string serializeStore(const Bindings& bindings)
{
    std::string out;
    for (const auto& [name, value] : bindings) {
        out += name + ":" + value + "\n";
    }
    return out;
}

}  // namespace ControlsOptions
