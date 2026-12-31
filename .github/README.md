# Notepad++ for Linux

This is an actively developed fork of [Alexander-r's Qt 6 port of Notepad++](https://github.com/Alexander-r/notepad-plus-plus),
which brings the whole editor to Linux without Wine. We use it all day, and our newest work lands here first. We report what
we find to the port, so that it can end up there too.

**[Install](#install)** · [Problems](#problems) · [Latest changes](https://github.com/onehalf/notepad-plus-plus/commits/local-fixes) · [README of the port](../README.md)

[![Go to Alexandrite. Notepad++ with its tabs: even widths in shades of the editor background, the active one open to the text, an unsaved file in orange, a red strip on another](tabs.png)](https://github.com/onehalf/alexandrite)

The picture shows it with **[Alexandrite](https://github.com/onehalf/alexandrite)**, our style for this editor. The tabs take
their colours from your theme, and you try themes and fonts just by pointing at them. It is a separate plugin, and the
editor also works without it.

## Install

**With Alexandrite.** You need git, CMake, a C++ compiler and Qt 6. Alexandrite's README lists the
[packages for Arch, Fedora and Ubuntu](https://github.com/onehalf/alexandrite#install). This builds the version of the
editor that Alexandrite was tested with, adds the style, and puts both into `~/.local`, without root:

```sh
git clone https://github.com/onehalf/alexandrite.git
cd alexandrite
./install.sh
```

It takes a few minutes. Then start **Notepad++ (Alexandrite)** from your applications menu, or run
`~/.local/bin/npp-alexandrite`. To remove it, run `./install.sh --uninstall`; your settings stay.

**The editor alone**, from the newest source and with the plugins that come with it. You need git, CMake 3.21 or later, a C++20 compiler, and Qt 6 with Core5Compat:

```sh
git clone -b local-fixes https://github.com/onehalf/notepad-plus-plus.git
cd notepad-plus-plus
cmake -S . -B build
cmake --build build -j$(nproc)
build/bin/notepad++
```

Both keep their settings in `~/.config/notepad++`, the same folder that the port uses. To keep them apart, start either
one with `-settingsDir=/path/to/folder`. The [README of the port](../README.md)
explains what is adapted for Linux, and how plugins and tests work.

## Problems

Please report problems in [Alexandrite's issue tracker](https://github.com/onehalf/alexandrite/issues), even if you use
the editor alone. If it also happens in the unmodified port, report it
[to the port](https://github.com/Alexander-r/notepad-plus-plus/issues) instead. Please don't report it to the Notepad++ project.

This is an unofficial hobby project. Our changes are written with the help of an AI, Claude Code. There is no warranty, so
keep backups.

## Credits and licence

[Notepad++](https://github.com/notepad-plus-plus/notepad-plus-plus) is by Don Ho and contributors, and
[the Qt port](https://github.com/Alexander-r/notepad-plus-plus) by Alexander-r, who did the heavy lifting.
[GPL version 3](../LICENSE), same as Notepad++.
