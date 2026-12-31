#!/bin/bash
# Plays days, theme changes, install and uninstall in a made-up home folder.
# Omarchy's commands are replaced by small stand-ins, so the real desktop is never touched.
# Run build.sh first; DAYCAL_FONT may point to the font if gsfonts is not installed.
# On another system DAYCAL_TOOLS can name a folder with stand-ins for missing Linux tools.
set -uo pipefail
if (($# == 0)); then   # both halves at the same time
  out=$(mktemp); "$0" install >"$out" 2>&1 & "$0" days; a=$?; wait $!; b=$?; cat "$out"; rm -f "$out"; exit $((a | b))
fi
here=$(dirname "$(realpath "$0")")
box=$(realpath "$(mktemp -d)"); trap 'rm -rf "$box"' EXIT
export HOME=$box/home OMARCHY_PATH=$box/omarchy XDG_RUNTIME_DIR=$box/run PATH=$box/bin:${DAYCAL_TOOLS:+$DAYCAL_TOOLS:}/usr/bin:/bin
unset WAYLAND_DISPLAY HYPRLAND_INSTANCE_SIGNATURE DBUS_SESSION_BUS_ADDRESS
o=$HOME/.local/state/omarchy; s=$HOME/.local/state/daycal
mkdir -p "$box"/{bin,run,omarchy/bin} "$o"/{current,theme-backgrounds} "$HOME/.config/omarchy/hooks/theme-set.d" "$HOME/Pictures"

stub() { cat >"$box/bin/$1"; chmod +x "$box/bin/$1"; }
{ echo '#!/bin/bash'; echo 'ln -nsf "$(realpath "$1")" "$HOME/.local/state/omarchy/current/background"'; } | stub omarchy-theme-bg-set
{ echo '#!/bin/bash'; echo 'omarchy-theme-bg-set "$(ls "$HOME"/.local/state/omarchy/current/theme/backgrounds/* | head -1)"'; } | stub omarchy-theme-bg-next
{ echo '#!/bin/bash'; echo 'cat "$HOME/.local/state/omarchy/current/theme/mode"'; } | stub omarchy-theme-color
{ echo '#!/bin/bash'; echo 'cat "$HOME/screens"'; } | stub hyprctl
for c in omarchy-shell systemctl notify-send xdg-open; do { echo '#!/bin/bash'; echo "echo \"$c \$*\" >>\"\$HOME/calls\""; } | stub $c; done
{ echo '#!/bin/bash'; echo 'echo "omarchy $*" >>"$HOME/calls"; [[ "$1 $2" != "plugin remove" ]] || rm -rf "$HOME/.config/omarchy/plugins/$3"'; } | stub omarchy
# a quick stand-in for the drawing program: writes what it was asked to draw
{ echo '#!/bin/bash'; echo '[[ ! -e $HOME/broken ]] || exit 1'; echo 'echo "$1 $2x$3 ${*:5}" | sed "s/--mac 7 //; s/--words quotes //; s/--font Nimbus Sans//; s/  */ /g; s/ $//" >"$4"'; } | stub fakedraw   # what is standard is left out
{ echo '#!/bin/bash'; echo 'echo "curl $*" >>"$HOME/calls"; [[ -f $HOME/online ]] || exit 6; echo "{\"version\": \"$(cat "$HOME/online")\"}"'; } | stub curl
export DAYCAL_DRAW=$box/bin/fakedraw

fails=0
is() { if [[ $2 == "$3" ]]; then echo "ok    $1"; else echo "FAIL  $1: expected '$3', got '$2'"; fails=$((fails + 1)); fi; }
dc() { "$here/daycal" "$@"; }
bg() { readlink "$o/current/background"; }
seen() { if [[ $(bg) == "$s"/drawn/* ]]; then cat "$(bg)"; else bg | sed "s|$HOME/||"; fi; }
val() { jq -r "if .$2 == null then \"\" else .$2 end" "$s/$1.json"; }
screen() { echo "[{\"width\":$1,\"height\":$2,\"transform\":${3:-0},\"disabled\":false}]" >"$HOME/screens"; }
make_theme() { mkdir -p "$box/themes/$1/backgrounds"; echo "$2" >"$box/themes/$1/mode"; echo a >"$box/themes/$1/backgrounds/1-$1.jpg"; echo b >"$box/themes/$1/backgrounds/2-$1.jpg"; }
# what omarchy-theme-set does with backgrounds; the hook comes last
switch() {
  local old was pick=""; old=$(cat "$o/current/theme.name" 2>/dev/null); was=$(readlink -f "$o/current/background")
  [[ -z $old || ! -f $was ]] || echo "$was" >"$o/theme-backgrounds/$old"
  rm -rf "$o/current/theme"; cp -r "$box/themes/$1" "$o/current/theme"; echo "$1" >"$o/current/theme.name"
  [[ $old == "$1" ]] || pick=$(cat "$o/theme-backgrounds/$1" 2>/dev/null)
  [[ -f $pick ]] || pick=$o/current/theme/backgrounds/1-$1.jpg
  ln -nsf "$pick" "$o/current/background"; [[ ${2:-} == nohook ]] || dc theme
}

make_theme day light; make_theme night dark; make_theme third dark
screen 5120 2160; switch day nohook
echo mine >"$HOME/Pictures/my own.jpg"; omarchy-theme-bg-set "$HOME/Pictures/my own.jpg"
before=$(bg)
export DAYCAL_TODAY=2026-12-30
size() { od -An -j16 -N8 -tu1 "$1" | awk 'NR == 1 {print $3*256+$4 "x" $7*256+$8}'; }   # of a png
calls() { touch "$HOME/calls"; grep -c "^$1" "$HOME/calls"; }

if [[ $1 == days ]]; then
echo "--- every day"
dc status >/dev/null; is "opening the menu draws nothing" "$(ls "$s/drawn" | wc -l | tr -d ' ')" 0; mkdir -p "$s"
dc refresh; n=$(cat "$s/number"); is "this computer has a number of its own" "$([[ $n =~ ^[0-9]{5,20}$ ]] && echo yes)" yes
dc refresh; is "and keeps it" "$(cat "$s/number")" "$n"; echo 7 >"$s/number"; rm "$s"/drawn/*; dc refresh
is "on from the start, light theme, wide screen" "$(seen)" "2026-12-30 5120x2160"
is "own wallpaper remembered" "$(cat "$s/mine/day")" "$before"
DAYCAL_TODAY=2026-12-31 dc refresh; is "next day" "$(seen)" "2026-12-31 5120x2160"
DAYCAL_TODAY=2027-01-01 dc refresh; is "new year" "$(seen)" "2027-01-01 5120x2160"
DAYCAL_TODAY=2028-02-29 dc refresh; is "leap day" "$(seen)" "2028-02-29 5120x2160"
is "our image is never remembered as yours" "$(cat "$s/mine/day")" "$before"

echo "--- shuffle"
dc refresh; dc previous; is "nothing to go back to" "$(seen)/$(val status previous)" "2026-12-30 5120x2160/false"
dc shuffle; is "shuffle" "$(seen)/$(val status previous)" "2026-12-30 5120x2160 --again 1/true"
dc shuffle; dc shuffle; is "three times" "$(seen)" "2026-12-30 5120x2160 --again 3"
dc previous; is "one step back" "$(seen)" "2026-12-30 5120x2160 --again 2"
dc refresh; is "stays when the screen wakes the same day" "$(seen)" "2026-12-30 5120x2160 --again 2"
dc set count off; is "a setting keeps the shuffled one" "$(seen)" "2026-12-30 5120x2160 --nocount --again 2"; dc set count on
DAYCAL_TODAY=2026-12-31 dc refresh; is "the next day starts fresh" "$(seen)/$(val status previous)" "2026-12-31 5120x2160/false"
DAYCAL_TODAY=2026-12-31 dc shuffle; is "and counts from one" "$(seen)" "2026-12-31 5120x2160 --again 1"

echo "--- settings"
dc refresh; dc set day off; is "without the day" "$(seen)" "2026-12-30 5120x2160 --noday"; dc set day on
dc set date off; is "without the date" "$(seen)" "2026-12-30 5120x2160 --nodate"; dc set date on
dc set words facts; is "facts" "$(seen)" "2026-12-30 5120x2160 --words facts"
dc show clean; is "clean" "$(seen)" "2026-12-30 5120x2160 --noday --nodate --nocount --words none"
dc show clean; dc show full; is "full brings facts back" "$(seen)" "2026-12-30 5120x2160 --words facts"
dc set words both; dc set words none; dc show full; is "none and then full" "$(seen)" "2026-12-30 5120x2160 --words both"
dc set words quotes; dc set date off; dc show full; is "full keeps the text you have" "$(seen)" "2026-12-30 5120x2160"
dc set font "Poiret One"; is "another font" "$(seen)" "2026-12-30 5120x2160 --font Poiret One"; dc set font "Nimbus Sans"
dc set style dark; is "always dark" "$(seen)" "2026-12-30 5120x2160 --dark"
switch night; is "still dark" "$(seen)" "2026-12-30 5120x2160 --dark"; dc set style light; is "always light on a dark theme" "$(seen)" "2026-12-30 5120x2160"
dc set style follow; is "follows the theme" "$(seen)" "2026-12-30 5120x2160 --dark"
for x in "set style pink" "set font Comic" "set words" "show" "show nothing" "random"; do dc $x 2>/dev/null; is "nonsense is refused: $x" "$?" 2; done
echo '{"quote":false,"count":false}' >"$s/settings.json"; dc refresh; is "settings of version 1 are taken over" "$(seen)/$(jq -c . "$s/settings.json")" '2026-12-30 5120x2160 --dark --nocount --words none/{"count":false,"words":"none"}'
dc show full; is "and full works after that" "$(seen)" "2026-12-30 5120x2160 --dark"

echo "--- new version"
have=$(jq -r .version "$here/manifest.json"); [[ $(calls curl) == 0 ]]; is "nothing above went online" "$?" 0
dc check; is "offline: nothing happens" "$(val status update)/$(calls notify-send)" "/0"
echo "$have" >"$HOME/online"; dc check; is "this is the newest" "$(val status update)/$(calls notify-send)" "/0"
n=$(calls curl); dc check; is "asks once a day" "$(calls curl)" "$n"
echo 4.10 >"$HOME/online"; DAYCAL_TODAY=2026-12-31 dc check; is "a newer one: message and menu" "$(val status update)/$(calls notify-send)" "4.10/1"
DAYCAL_TODAY=2027-01-01 dc check; is "one message for each version" "$(val status update)/$(calls notify-send)" "4.10/1"
echo 3.9.9 >"$HOME/online"; DAYCAL_TODAY=2027-01-02 dc check; is "an older one is no news" "$(val status update)" ""
echo '9; rm -rf x' >"$HOME/online"; DAYCAL_TODAY=2027-01-03 dc check; is "nonsense is no news" "$(val status update)/$(calls notify-send)" "/1"
echo 5.0 >"$HOME/online"; dc set updates off; n=$(calls curl); DAYCAL_TODAY=2027-01-04 dc check; is "switched off: never online" "$(calls curl)/$(val status update)" "$n/"
dc set updates on; dc page; is "the page opens" "$(calls 'xdg-open https://github.com/doelemanrobert-wq/omarchy-daycal')" 1

echo "--- themes"
switch day; is "light theme" "$(seen)" "2026-12-30 5120x2160"
is "Omarchy has your choice for the light theme" "$(cat "$s/mine/day")" "$before"
switch third; is "saved background of the light theme is yours again" "$(cat "$o/theme-backgrounds/day")" "$before"
grep -rlF "$s/drawn" "$o/theme-backgrounds" >/dev/null; is "none of ours left with any theme" "$?" 1
switch third; is "same theme again keeps DayCal" "$(seen)" "2026-12-30 5120x2160 --dark"
switch night nohook; switch day; is "two quick switches" "$(seen)" "2026-12-30 5120x2160"; is "your choice survives them" "$(cat "$s/mine/day")" "$before"

echo "--- on and off"
dc toggle; is "off" "$(val settings enabled)" false; DAYCAL_TODAY=2026-12-31 dc refresh; is "nothing changes while off" "$(seen)" "2026-12-30 5120x2160"
dc set count off; is "nor with a setting" "$(seen)" "2026-12-30 5120x2160"; dc set count on
dc shuffle; is "shuffle turns it on" "$(val settings enabled)" true
dc restore; is "restore: your own wallpaper" "$(bg)" "$before"; is "restore turns it off" "$(val settings enabled)" false
is "nothing left to restore" "$(val status restorable)" false
omarchy-theme-bg-set "$HOME/Pictures/my own.jpg"; echo new >"$HOME/Pictures/newer.jpg"; omarchy-theme-bg-set "$HOME/Pictures/newer.jpg"
dc toggle; dc restore; is "a newer choice of yours counts" "$(bg)" "$HOME/Pictures/newer.jpg"
dc toggle; rm "$HOME/Pictures/newer.jpg"; dc restore; is "your file is gone: the theme's first one" "$(seen)" ".local/state/omarchy/current/theme/backgrounds/1-day.jpg"

echo "--- screens and trouble"
dc toggle; dc previous; screen 2560 1440; dc refresh; is "16:9" "$(seen)" "2026-12-30 3840x2160"
screen 5120 1440; dc refresh; is "32:9" "$(seen)" "2026-12-30 5120x1440"
screen 2560 1440 1; dc refresh; is "turned on its side" "$(seen)" "2026-12-30 3840x3072"
echo '[{"width":1920,"height":1200,"transform":0},{"width":5120,"height":2160,"transform":0}]' >"$HOME/screens"; dc refresh; is "the largest screen decides" "$(seen)" "2026-12-30 5120x2160"
rm "$HOME/screens"; DAYCAL_TODAY=2026-12-31 dc refresh; is "screens unknown: the last shape" "$(seen)" "2026-12-31 5120x2160"
screen 5120 2160; touch "$HOME/broken"; DAYCAL_TODAY=2029-03-03 dc refresh; is "drawing fails: the wallpaper stays" "$(seen)" "2026-12-31 5120x2160"; is "and the menu says so" "$(val status problem)" draw
rm "$HOME/broken"; DAYCAL_TODAY=2029-03-03 dc refresh; is "works again" "$(val status problem)" ""
touch "$s/drawn/old.jpg"; touch -t 202001010000 "$s"/drawn/*; DAYCAL_TODAY=2029-03-04 dc refresh; is "old drawings are cleaned up" "$(ls "$s/drawn" | wc -l | tr -d ' ')" 2
echo '{broken' >"$s/settings.json"; dc set style light; is "a damaged settings file is replaced" "$(val settings style)" light
for i in 1 2 3 4 5 6; do dc toggle & done; wait; is "six clicks at once" "$(jq -e . "$s/settings.json" >/dev/null && val settings enabled)" true
else
echo "--- install, update and uninstall"
unset DAYCAL_DRAW
t=$HOME/.config/omarchy/plugins/daycal.wallpaper
switch day nohook; echo again >"$HOME/Pictures/my own.jpg"; omarchy-theme-bg-set "$HOME/Pictures/my own.jpg"
list() { (cd "$HOME" && find . -type f ! -name calls -o -type l | sort | while read -r f; do echo "$f $(readlink "$f" || cksum <"$f")"; done); }
list >"$box/1"
"$here/install.sh" >"$box/log" 2>&1; is "setup outside the plugin folder is refused" "$?" 1
list >"$box/2"; is "and changes nothing" "$(diff "$box/1" "$box/2")" ""
mkdir -p "$t"; (cd "$here" && cp -rp BarWidget.qml Mark.qml Menu.qml SwitchRow.qml manifest.json i18n daycal engine texts fonts system ./*.sh "$t/")   # what `omarchy plugin add` does
"$t/daycal" status >/dev/null; is "before setup: the menu says so" "$(val status problem)" setup
"$t/daycal" shuffle; is "before setup: a click does nothing" "$?/$(bg)" "1/$before"
cp -p "$here/draw" "$t/draw"   # saves building it twice
"$t/install.sh" >"$box/log" 2>&1; is "setup runs" "$?" 0
is "the message is gone" "$(val status problem)" ""
is "a real drawing is on screen" "$(size "$(bg)")" 5120x2160
rm "$(bg)"; "$t/daycal" theme; "$t/install.sh" >"$box/log" 2>&1; is "setup again" "$?" 0; is "keeps your own wallpaper" "$(cat "$s/mine/day")" "$before"
bash "$HOME/.config/omarchy/hooks/theme-set.d/20-daycal" day; is "theme hook runs" "$?" 0
# an update that cannot be built: the old drawing program keeps working
echo 'broken on purpose' >"$t/engine/main.cpp"; DAYCAL_TODAY=2027-01-02 "$t/daycal" refresh; is "a failed build keeps the old version" "$?/$(size "$(bg)")" "0/5120x2160"
"$t/uninstall.sh" >"$box/log" 2>&1; is "uninstall runs" "$?" 0
list >"$box/2"; is "every file is as it was before" "$(diff "$box/1" "$box/2")" ""
is "Omarchy removed the plugin" "$(grep -cx 'omarchy plugin remove daycal.wallpaper --yes' "$HOME/calls")" 1
fi
if ((fails)); then echo "$1: $fails failed"; cat "$box/log" 2>/dev/null; exit 1; fi; echo "$1: all good"
