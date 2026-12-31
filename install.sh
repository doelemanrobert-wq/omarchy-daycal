#!/bin/bash
# Sets DayCal up after `omarchy plugin add`: builds the drawing program and starts the daily change.
# Everything stays in your home folder. Undo with uninstall.sh.
set -euo pipefail
here=$(dirname "$(realpath "$0")")
id=daycal.wallpaper
units=$HOME/.config/systemd/user
hooks=$HOME/.config/omarchy/hooks/theme-set.d
stop() { echo "$*" >&2; exit 1; }

command -v omarchy >/dev/null || stop "DayCal needs Omarchy."
[[ $here == "$(realpath -m "$HOME/.config/omarchy/plugins/$id")" ]] ||
  stop "Add DayCal to Omarchy first: omarchy plugin add https://github.com/doelemanrobert-wq/omarchy-daycal.git --enable"
[[ -f ${DAYCAL_FONT:-/usr/share/fonts/gsfonts/NimbusSans-Regular.otf} ]] ||
  stop "DayCal needs the font Nimbus Sans. Install it first with: omarchy pkg add gsfonts"

for c in jq curl g++ pkgconf; do command -v $c >/dev/null || stop "DayCal needs $c. The README lists what to install first."; done
"$here/build.sh"
mkdir -p "$units" "$hooks"
install -m 644 "$here/system/daycal.service" "$here/system/daycal.timer" "$units/"
install -m 755 "$here/system/20-daycal" "$hooks/20-daycal"
systemctl --user daemon-reload
systemctl --user enable daycal.service
systemctl --user enable --now daycal.timer
"$here/daycal" refresh
echo "DayCal is ready. Its menu is behind the DayCal icon in the bar."
