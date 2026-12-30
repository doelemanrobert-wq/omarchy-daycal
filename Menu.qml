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

  function dateOf(key) {
    var p = /^(\d{4})-(\d\d)-(\d\d)$/.exec(String(key || ""))
    return p ? new Date(Number(p[1]), Number(p[2]) - 1, Number(p[3])).toLocaleDateString(english, "d MMMM yyyy") : ""
  }
  readonly property string note: {
    var problem = String(status.problem || "")
    if (problem === "setup" || problem === "draw" || problem === "set" || problem === "restore") return strings.t("problem." + problem)
    var preview = dateOf(status.preview)
    if (preview) return strings.t("preview").arg(preview)
    return on ? "" : strings.t("off")
  }

  // The width its widest line needs, so nothing is cut off with a larger font or a longer translation.
  readonly property real wantedWidth: Math.max(
    title.implicitWidth + Style.spacing.controlPaddingX, styles.implicitWidth + Style.spacing.controlPaddingX * 2,
    daily.wantedWidth, count.wantedWidth, quote.wantedWidth, random.contentWidth, showToday.contentWidth, restore.contentWidth)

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
  SwitchRow { id: daily; text: strings.t("daily"); checked: root.on; onToggled: root.run(["toggle"]) }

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

  Heading { text: strings.t("show") }
  SwitchRow {
    id: count
    text: strings.t("show.count")
    checked: root.settings.count !== false
    onToggled: root.run(["set", "count", checked ? "off" : "on"])
  }
  SwitchRow {
    id: quote
    text: strings.t("show.quote")
    checked: root.settings.quote !== false
    onToggled: root.run(["set", "quote", checked ? "off" : "on"])
  }

  Line {}
  PopupMenuRow { id: random; text: strings.t("random"); onTriggered: root.run(["random"]) }
  PopupMenuRow { id: showToday; text: strings.t(root.on ? "today" : "today.on"); onTriggered: root.run(["today"]) }
  PopupMenuRow {
    id: restore
    text: strings.t("restore")
    enabled: root.status.restorable === true
    opacity: enabled ? 1 : 0.4
    onTriggered: root.run(["restore"])
  }
}
