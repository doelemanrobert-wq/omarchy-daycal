# DayCal for Omarchy

**A new calendar wallpaper every day.** DayCal is a plugin for the [Omarchy](https://omarchy.org) bar. Each day has its own wallpaper with the date, a quote and a paper cut-out scene, somewhere between Swiss posters and Bauhaus.

![Eight of the wallpapers](docs/preview-light.jpg)
![The same days in dark mode](docs/preview-dark.jpg)

## What it does

- Shows a new wallpaper just after midnight, or when your computer wakes up or you log in
- Has a light and a dark version of every day, and follows your Omarchy theme
- Keeps going every year: each year is shuffled differently, and Easter, the seasons, King's Day and leap days land on the right date
- Draws each wallpaper on your computer, so it works offline
- Fits the shape of your screen, from 16:10 to 32:9 ultrawide
- Remembers your own wallpaper for each theme and can put it back

## The menu

Click the DayCal icon in the bar to turn the daily change on or off, choose light or dark, hide the day count or the quote, preview a random day, or go back to your own wallpaper.

![The DayCal menu in the Omarchy bar](docs/menu.jpg)

## Install

1. Install the font (Nimbus Sans) and what is needed to build the drawing program:

   ```bash
   omarchy pkg add gsfonts gcc pkgconf cairo freetype2 harfbuzz libjpeg-turbo jq
   ```

2. Add DayCal to Omarchy:

   ```bash
   omarchy plugin add https://github.com/doelemanrobert-wq/omarchy-daycal.git --enable
   ```

3. Set it up. This shows today's wallpaper:

   ```bash
   ~/.config/omarchy/plugins/daycal.wallpaper/install.sh
   ```

**What step 3 does:** it builds the drawing program from the source in this repository, and adds a daily timer, a service that runs when you log in, and a small script that runs when you change themes. All of it is in your home folder and runs as you. DayCal remembers your current wallpaper before it changes it. It never uses the internet.

DayCal is new and has only been tested on Omarchy 4.6.3. If something goes wrong, please [open an issue](https://github.com/doelemanrobert-wq/omarchy-daycal/issues) with your Omarchy version and screen resolution.

## Update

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
| `texts/quotes.txt` | The quotes, grouped by scene |
| `texts/specials.txt` | Special days, with their own scene, colors and quote |
| `system/` | The daily timer, the login service and the theme script |

Raise `version` in `daycal` when you change a design, so older drawings are not reused.

## Test it

This tests the plugin in a temporary home folder, without changing your desktop:

```bash
./build.sh && ./test.sh
```

## On a Mac?

DayCal started as a macOS menu bar app: [DayCal for Mac](https://github.com/doelemanrobert-wq/daycal).

## License

Free for everyone, but **don't turn it into a business**:

- **Code:** [PolyForm Noncommercial 1.0.0](LICENSE.md). Use, change and share it for any noncommercial purpose.
- **Quotes, designs and images, including the wallpapers it draws:** [CC BY-NC-SA 4.0](LICENSE-ARTWORK.txt). Share and adapt them noncommercially, give credit, and share your version under the same license.

The source is open for everyone to read and improve. Because commercial use is not allowed, this is formally called "source available" and not "open source" as the Open Source Initiative defines it.
