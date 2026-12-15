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

#include <QTest>

#include <minecraft/ControlsOptions.h>

using namespace ControlsOptions;

class ControlsOptionsTest : public QObject {
    Q_OBJECT

    static QString q(const std::string& s) { return QString::fromStdString(s); }

   private slots:
    void detectsTheFormat()
    {
        QVERIFY(detectFormat("key_key.attack:key.mouse.left\nkey_key.jump:key.keyboard.space\n") == Format::Modern);
        QVERIFY(detectFormat("key_key.attack:-100\nkey_key.jump:57\n") == Format::Legacy);
        QVERIFY(!detectFormat("fov:0.5\nlang:en_us\n").has_value());
    }

    void extractsOnlyKeyBindings()
    {
        const auto found = extract("fov:0.5\nkey_key.forward:key.keyboard.w\nautoJump:false\n", Format::Modern);
        QCOMPARE(found.size(), size_t(1));
        QCOMPARE(q(found.at("key_key.forward")), QString("key.keyboard.w"));
    }

    void updatesInPlaceAndAppendsMissing()
    {
        const std::string options = "fov:0.5\nkey_key.forward:key.keyboard.w\nlang:en_us\n";
        const Bindings wanted{ { "key_key.forward", "key.keyboard.up" }, { "key_key.sprint", "key.keyboard.left.control" } };
        QCOMPARE(q(apply(options, wanted, Format::Modern)),
                 QString("fov:0.5\nkey_key.forward:key.keyboard.up\nlang:en_us\nkey_key.sprint:key.keyboard.left.control\n"));
    }

    void leavesFileAloneWhenNothingChanges()
    {
        const std::string options = "key_key.jump:key.keyboard.space\n";
        QCOMPARE(q(apply(options, { { "key_key.jump", "key.keyboard.space" } }, Format::Modern)), q(options));
    }

    void neverMixesFormats()
    {
        const std::string modern = "key_key.jump:key.keyboard.space\n";
        QCOMPARE(q(apply(modern, { { "key_key.jump", "57" } }, Format::Legacy)), q(modern));
        QCOMPARE(q(apply(modern, { { "key_key.jump", "57" } }, Format::Modern)), q(modern));
    }

    void keepsWindowsLineEndings()
    {
        QCOMPARE(q(apply("fov:0.5\r\nkey_key.jump:key.keyboard.space\r\n", { { "key_key.jump", "key.keyboard.x" } }, Format::Modern)),
                 QString("fov:0.5\r\nkey_key.jump:key.keyboard.x\r\n"));
    }

    void createsTheFileForANewInstance()
    {
        QCOMPARE(q(apply("", { { "key_key.jump", "key.keyboard.space" } }, Format::Modern)), QString("key_key.jump:key.keyboard.space\n"));
    }

    void refusesLinesThatAreNotBindings()
    {
        const std::string options = "fov:0.5\n";
        QCOMPARE(q(apply(options, { { "key_evil\nfov", "key.keyboard.a" } }, Format::Modern)), q(options));
        QCOMPARE(q(apply(options, { { "key_ok", "key.keyboard.a\nfov:9" } }, Format::Modern)), q(options));
        QCOMPARE(q(apply(options, { { "fov", "key.keyboard.a" } }, Format::Modern)), q(options));
    }

    void storeRoundTrips()
    {
        const Bindings bindings{ { "key_key.a", "key.keyboard.a" }, { "key_key.b", "key.mouse.left" } };
        QVERIFY(parseStore(serializeStore(bindings), Format::Modern) == bindings);
        QCOMPARE(parseStore("fov:1\nkey_key.a:key.keyboard.a\ngarbage\n", Format::Modern).size(), size_t(1));
    }
};

QTEST_GUILESS_MAIN(ControlsOptionsTest)

#include "ControlsOptions_test.moc"
