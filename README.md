<p align="center">
  <b>Midnight Launcher</b>
</p>

<p align="center">
  Midnight Launcher is a Minecraft launcher for installing and playing a curated selection of modpacks.<br />
  <br />It is a <b>fork</b> of <a href="https://github.com/PrismLauncher/PrismLauncher">Prism Launcher</a> (itself a fork of MultiMC) and is <b>not</b> endorsed by either project.
</p>

## Selecting which modpacks are offered

Midnight Launcher only installs modpacks from a fixed list, which it downloads from
[`modpacks.json`](modpacks.json) in this repository each time the modpack window is opened.
Editing that file changes what everyone sees, without releasing a new version of the launcher:

```json
{
  "modpacks": [
    {
      "name": "Midnight SMP",
      "description": "The modpack for our survival server.",
      "url": "https://github.com/MidnightBroadcast/MidnightLauncher/releases/download/packs/MidnightSMP-1.0.zip"
    }
  ]
}
```

Each `url` must be an `https` link to a CurseForge-format modpack `.zip`. Creating custom instances and
importing other modpacks or files is disabled.

## Shared key bindings

By default, Midnight Launcher keeps the player's Minecraft key bindings the same in every modpack they play with
the same account on that computer. The bindings are copied into a modpack's `options.txt` when it starts and saved
back when the game closes, so a change made in one modpack shows up in the others the next time they are started.
Only the `key_*` bindings are shared (not video, sound or other options). It can be switched off in
**Settings → Minecraft → Game Window**.

## Building

Midnight Launcher is built like Prism Launcher; see the
[Prism Launcher build instructions](https://prismlauncher.org/wiki/development/build-instructions).

## License

Midnight Launcher is licensed under the GNU General Public License, version 3 (see [LICENSE](LICENSE) and [COPYING.md](COPYING.md)).
It includes work by the Prism Launcher, PolyMC and MultiMC contributors; their copyright and license notices must stay in place.
