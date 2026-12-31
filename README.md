# DayCal for Omarchy

**A new calendar wallpaper every day.** DayCal is a plugin for the [Omarchy](https://omarchy.org) bar. Every day it draws the date, a quote or a fact, and a flat, playful design inspired by Bauhaus and Swiss posters. Your computer makes its own year, so hardly anyone has the same wallpaper as you.

![Nine of the wallpapers](docs/preview-light.jpg)
![The same days in dark mode](docs/preview-dark.jpg)

## What it does

- **Your own year:** DayCal combines scenes, patterns, colors and layouts at random on your computer. Special days, such as Easter, King's Day and the first day of spring, stay on the right date
- **Not your taste today?** Choose **Shuffle today's wallpaper**, as often as you like. **Previous wallpaper** takes you one step back
- **Eight fonts:** Nimbus Sans, Questrial, Plus Jakarta Sans, Montserrat, Ubuntu, Lora, Merriweather and Poiret One
- **Quotes, facts, both or none.** Every fact was [checked against a source](texts/facts-sources.md)
- **Show or hide** the day, the date and the day count. Choose **Clean** to hide all text at once, so the drawing fills the whole screen, or **Full** to show everything
- Has a light and a dark version of every day, and follows your Omarchy theme
- Shows the new wallpaper just after midnight, or when your computer wakes up or you log in
- Fits the shape of your screen, from 16:10 to 32:9 ultrawide
- Remembers your own wallpaper for each theme and can put it back

Everything is in the menu behind the DayCal icon in the bar.

**Private by design.** DayCal works on your computer. No tracking, no account. It only goes online to check once a day if there is a new version, and you can switch that off. It never downloads or installs a new version itself.

## Install

1. Install the font (Nimbus Sans) and what is needed to build the drawing program:

   ```bash
   omarchy pkg add gsfonts gcc pkgconf cairo harfbuzz jq curl libnotify
   ```

2. Add DayCal to Omarchy:

   ```bash
   omarchy plugin add https://github.com/doelemanrobert-wq/omarchy-daycal.git --enable
   ```

3. Set it up. This shows today's wallpaper:

   ```bash
   ~/.config/omarchy/plugins/daycal.wallpaper/install.sh
   ```

**What step 3 does:** it builds the drawing program from the source in this repository, and adds a daily timer, a service that runs when you log in, and a small script that runs when you change themes. All of it is in your home folder and runs as you. DayCal remembers your current wallpaper before it changes it.

Version 4 is new. Version 1 was tested on Omarchy 4.6.3. If something goes wrong, please [open an issue](https://github.com/doelemanrobert-wq/omarchy-daycal/issues) with your Omarchy version and screen resolution.

## Update

When the DayCal menu says there is a new version, run:

```bash
omarchy plugin update daycal.wallpaper && ~/.config/omarchy/plugins/daycal.wallpaper/install.sh
```

## Remove

Use DayCal's own script. It puts your wallpaper back, removes everything that setup added, and then removes the plugin from Omarchy. The packages from step 1 stay.

```bash
~/.config/omarchy/plugins/daycal.wallpaper/uninstall.sh
```

## Good to know

- **More than one screen:** Omarchy shows the same wallpaper on every screen. DayCal draws it for the largest one, so a screen with another shape shows part of it.
- **Changing themes:** Omarchy first shows the theme's own background for a moment, then DayCal takes over.

## How it is organized

| File or folder | What is in it |
| --- | --- |
| `BarWidget.qml`, `Menu.qml`, `Mark.qml`, `SwitchRow.qml` | The bar icon and the menu |
| `daycal` | The helper that sets, remembers and restores wallpapers |
| `engine/` | The program that draws the wallpapers |
| `fonts/` | Seven of the fonts, with their licenses. Nimbus Sans comes from Omarchy's packages |
| `texts/quotes.txt`, `texts/facts.txt` | The quotes and facts, grouped by scene |
| `texts/specials.txt` | Special days, with their own scene, colors, quote and fact |
| `system/` | The daily timer, the login service and the theme script |

The drawing program uses the same random numbers as DayCal for Mac, so both draw the same designs. Raise `version` in `daycal` when you change a design, so older drawings are not reused.

## Test it

This tests the plugin in a temporary home folder, without changing your desktop:

```bash
./build.sh && ./test.sh
```

This draws a whole random year in every screen shape and checks the letters in every font:

```bash
./draw --check 1
```

## On a Mac?

DayCal started as a macOS menu bar app: [DayCal for Mac](https://github.com/doelemanrobert-wq/daycal).

## License

Free for everyone, but **don't turn it into a business**:

- **Code:** [PolyForm Noncommercial 1.0.0](LICENSE.md). Use, change and share it for any noncommercial purpose.
- **Quotes, designs and images, including the wallpapers it draws:** [CC BY-NC-SA 4.0](LICENSE-ARTWORK.txt). Share and adapt them noncommercially, give credit, and share your version under the same license.
- **Fonts:** the files in `fonts/` keep their own licenses, which are next to them: the SIL Open Font License, and the Ubuntu Font Licence for Ubuntu.

The source is open for everyone to read and improve. Because commercial use is not allowed, this is formally called "source available" and not "open source" as the Open Source Initiative defines it.
