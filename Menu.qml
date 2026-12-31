import QtQuick
import qs.Commons
import qs.Commons as Commons
import qs.Ui

// What the DayCal card shows. It only reads `settings` and `status`; every click goes out as `run`.
Column {
  id: root

  property var settings: ({})
  property var status: ({})
  property date today: new Date()
  signal run(var command)

  readonly property bool on: settings.enabled !== false
  readonly property string style: settings.style || "follow"
  // the wallpapers are in English, so the date here is written the same way
  readonly property var english: Qt.locale("en_GB")

  // the same names as in `daycal` and engine/type.cpp; the first is the standard one
  readonly property var fonts: ["Nimbus Sans", "Questrial", "Plus Jakarta Sans", "Montserrat", "Ubuntu", "Lora", "Merriweather", "Poiret One"]
  readonly property string font: settings.font || fonts[0]
  readonly property string words: settings.words || "quotes"
  readonly property bool day: settings.day !== false
  readonly property bool date: settings.date !== false
  readonly property bool count: settings.count !== false
  readonly property bool full: day && date && count && words !== "none"
  readonly property bool clean: !day && !date && !count && words === "none"
  readonly property string newer: String(status.update || "")
  property bool choosingFont: false   // the card then shows the list of fonts instead of the menu

  readonly property string note: {
    var problem = String(status.problem || "")
    if (problem === "setup" || problem === "draw" || problem === "set" || problem === "restore") return strings.t("problem." + problem)
    return on ? "" : strings.t("off")
  }

  // The width its widest line needs, so nothing is cut off with a larger font or a longer translation.
  readonly property real wantedWidth: Math.max(
    title.implicitWidth + Style.spacing.controlPaddingX, styles.implicitWidth + Style.spacing.controlPaddingX * 2, texts.implicitWidth + Style.spacing.controlPaddingX * 2,
    daily.wantedWidth, dayCount.wantedWidth, updates.wantedWidth, fullRow.wantedWidth, cleanRow.wantedWidth,
    shuffle.contentWidth, previous.contentWidth, fontRow.contentWidth, restore.contentWidth, newVersion.contentWidth)

  spacing: Style.space(4)

  Commons.Translations { id: strings; directory: Qt.resolvedUrl("i18n") }

  component Heading: PanelSectionHeader {
    foreground: Commons.Color.popups.text
    leftPadding: Style.spacing.controlPaddingX
    topPadding: Style.space(6)
    bottomPadding: Style.space(2)
  }
  component Line: Item {
    width: root.width
    height: Style.space(9)
    PanelSeparator { anchors.verticalCenter: parent.verticalCenter; foreground: Commons.Color.popups.text }
  }

  Text {
    id: title
    leftPadding: Style.spacing.controlPaddingX
    width: root.width
    textFormat: Text.PlainText
    text: root.today.toLocaleDateString(root.english, "dddd d MMMM yyyy")
    elide: Text.ElideRight
    color: Commons.Color.popups.text
    font.family: Style.font.family
    font.pixelSize: Style.font.subtitle
    font.bold: true
  }
  Text {
    visible: text !== ""
    leftPadding: Style.spacing.controlPaddingX
    width: root.width
    textFormat: Text.PlainText
    text: root.note
    wrapMode: Text.WordWrap
    color: Commons.Color.popups.text
    opacity: 0.7
    font.family: Style.font.family
    font.pixelSize: Style.font.caption
  }

  Line {}

  Column {
    width: root.width
    spacing: root.spacing
    visible: !root.choosingFont

    PopupMenuRow { id: newVersion; visible: root.newer !== ""; text: strings.t("update").arg(root.newer); onTriggered: root.run(["page"]) }
    SwitchRow { id: daily; text: strings.t("daily"); checked: root.on; onToggled: root.run(["toggle"]) }
    PopupMenuRow { id: shuffle; text: strings.t("shuffle"); onTriggered: root.run(["shuffle"]) }
    PopupMenuRow {
      id: previous
      text: strings.t("previous")
      enabled: root.status.previous === true
      opacity: enabled ? 1 : 0.4
      onTriggered: root.run(["previous"])
    }

    Heading { text: strings.t("show") }
    SwitchRow { id: fullRow; tick: true; text: strings.t("show.full"); checked: root.full; onToggled: root.run(["show", "full"]) }
    SwitchRow { id: cleanRow; tick: true; text: strings.t("show.clean"); checked: root.clean; onToggled: root.run(["show", "clean"]) }
    SwitchRow { text: strings.t("show.day"); checked: root.day; onToggled: root.run(["set", "day", checked ? "off" : "on"]) }
    SwitchRow { text: strings.t("show.date"); checked: root.date; onToggled: root.run(["set", "date", checked ? "off" : "on"]) }
    SwitchRow { id: dayCount; text: strings.t("show.count"); checked: root.count; onToggled: root.run(["set", "count", checked ? "off" : "on"]) }

    Heading { text: strings.t("words") }
    ButtonGroup {
      id: texts
      x: Style.spacing.controlPaddingX
      focusable: false
      foreground: Commons.Color.popups.text
      value: root.words
      options: [
        { value: "quotes", label: strings.t("words.quotes") },
        { value: "facts", label: strings.t("words.facts") },
        { value: "both", label: strings.t("words.both") },
        { value: "none", label: strings.t("words.none") }
      ]
      onChanged: function(value) { root.run(["set", "words", value]) }
    }

    Heading { text: strings.t("style") }
    ButtonGroup {
      id: styles
      x: Style.spacing.controlPaddingX
      focusable: false
      foreground: Commons.Color.popups.text
      value: root.style
      options: [
        { value: "follow", label: strings.t("style.follow") },
        { value: "light", label: strings.t("style.light") },
        { value: "dark", label: strings.t("style.dark") }
      ]
      onChanged: function(value) { root.run(["set", "style", value]) }
    }

    Line {}
    PopupMenuRow { id: fontRow; text: strings.t("font").arg(root.font) + "  ›"; onTriggered: root.choosingFont = true }
    SwitchRow {
      id: updates
      text: strings.t("updates")
      checked: root.settings.updates !== false
      onToggled: root.run(["set", "updates", checked ? "off" : "on"])
    }
    PopupMenuRow {
      id: restore
      text: strings.t("restore")
      enabled: root.status.restorable === true
      opacity: enabled ? 1 : 0.4
      onTriggered: root.run(["restore"])
    }
  }

  Column {
    width: root.width
    spacing: root.spacing
    visible: root.choosingFont

    PopupMenuRow { text: "‹  " + strings.t("font.back"); onTriggered: root.choosingFont = false }
    Repeater {
      model: root.fonts
      SwitchRow {
        required property string modelData
        tick: true
        text: modelData
        checked: root.font === modelData
        onToggled: root.run(["set", "font", modelData])
      }
    }
  }
}
