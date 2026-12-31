import QtQuick
import Quickshell
import qs.Commons
import qs.Commons as Commons
import qs.Ui

// DayCal in the bar: the mark, dimmed while the daily change is off, and a card with the menu.
// The work is done by the `daycal` helper beside this file; this only shows its two small state files.
BarWidget {
  id: root
  moduleName: "daycal.wallpaper"
  implicitWidth: button.implicitWidth
  implicitHeight: button.implicitHeight

  readonly property string folder: Quickshell.env("HOME") + "/.local/state/daycal/"
  readonly property string helper: decodeURIComponent(String(Qt.resolvedUrl("daycal")).replace(/^file:\/\//, ""))
  readonly property var saved: parse(settingsFile.text)
  readonly property var status: parse(statusFile.text)
  readonly property bool on: saved.enabled !== false

  property bool popupOpen: false
  function close() { popupOpen = false }

  function parse(text) {
    try {
      var value = JSON.parse(text)
      return value && typeof value === "object" && !Array.isArray(value) ? value : ({})
    } catch (e) { return ({}) }
  }
  function run(command) { Quickshell.execDetached([helper].concat(command)) }

  Commons.Translations { id: strings; directory: Qt.resolvedUrl("i18n") }
  Commons.WatchedFile { id: settingsFile; path: root.folder + "settings.json" }
  Commons.WatchedFile { id: statusFile; path: root.folder + "status.json" }

  // A screen that was connected or turned: draw for the new shape.
  Connections {
    target: Quickshell
    function onScreensChanged() { screens.restart() }
  }
  Timer { id: screens; interval: 2000; onTriggered: root.run(["refresh"]) }

  BarIconButton {
    id: button
    anchors.fill: parent
    bar: root.bar
    dimmed: !root.on
    tooltipText: strings.t(root.on ? "tooltip.on" : "tooltip.off")
    iconComponent: Component { Mark { color: button.foreground } }
    onPressed: function(mouseButton) {
      if (!root.popupOpen) { menu.today = new Date(); menu.choosingFont = false; root.run(["status"]) }
      root.popupOpen = !root.popupOpen
    }
  }

  PopupCard {
    id: popup
    anchorItem: root
    bar: root.bar
    owner: root
    open: root.popupOpen
    contentWidth: popup.fittedContentWidth(Math.max(Style.space(330), menu.wantedWidth + popup.verticalContentInset))
    contentHeight: popup.fittedContentHeight(menu.implicitHeight)

    Menu {
      id: menu
      width: parent.width
      settings: root.saved
      status: root.status
      onRun: function(command) { root.run(command) }
    }
  }
}
