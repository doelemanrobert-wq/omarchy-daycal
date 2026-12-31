import QtQuick
import qs.Commons
import qs.Commons as Commons
import qs.Ui

// A row of the menu with an on/off switch at its end, or a tick when it is one of several choices.
Rectangle {
  id: row
  property string text: ""
  property bool checked: false
  property bool tick: false
  readonly property real wantedWidth: label.implicitWidth + knob.implicitWidth + Style.spacing.controlPaddingX * 3
  signal toggled()

  width: parent ? parent.width : 0
  height: Math.max(Style.spacing.popupRowHeight, knob.implicitHeight + Style.space(8))
  radius: Style.cornerRadius
  color: mouse.containsMouse ? Style.hoverFill : "transparent"

  Text {
    id: label
    anchors.verticalCenter: parent.verticalCenter
    anchors.left: parent.left
    anchors.right: knob.left
    anchors.leftMargin: Style.spacing.controlPaddingX
    anchors.rightMargin: Style.spacing.controlPaddingX
    textFormat: Text.PlainText
    text: row.text
    elide: Text.ElideRight
    color: Commons.Color.popups.text
    font.family: Style.font.family
    font.pixelSize: Style.font.body
  }

  ToggleSwitch {
    id: knob
    anchors.verticalCenter: parent.verticalCenter
    anchors.right: parent.right
    anchors.rightMargin: Style.spacing.controlPaddingX
    checked: row.checked
    interactive: false
    visible: !row.tick
    foreground: Commons.Color.popups.text
  }

  Text {
    visible: row.tick && row.checked
    anchors.verticalCenter: parent.verticalCenter
    anchors.right: parent.right
    anchors.rightMargin: Style.spacing.controlPaddingX
    textFormat: Text.PlainText
    text: "✓"
    color: Commons.Color.popups.text
    font.family: Style.font.family
    font.pixelSize: Style.font.body
  }

  MouseArea {
    id: mouse
    anchors.fill: parent
    hoverEnabled: true
    cursorShape: Qt.PointingHandCursor
    onClicked: row.toggled()
  }
}
