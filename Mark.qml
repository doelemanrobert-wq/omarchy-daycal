import QtQuick
import QtQuick.Shapes

// The DayCal mark, "Dot and wave", exactly as in app/Mark.swift: today's wallpaper with a dot and
// a wave, and the next one under its turned corner. Drawn in an 18 x 18 box, in one color.
Item {
  id: root
  property color color: "white"
  readonly property real unit: width / 18

  Shape {
    width: 18
    height: 18
    scale: root.unit
    transformOrigin: Item.TopLeft
    preferredRendererType: Shape.CurveRenderer

    ShapePath {
      fillColor: root.color
      strokeWidth: -1
      fillRule: ShapePath.OddEvenFill
      // the sheet above the wave, with the dot cut out
      PathSvg { path: "M1 2H17V6.598C9.688 11.384 5.423 7.129 1 9.216Z M3 5A2 2 0 1 0 7 5A2 2 0 1 0 3 5Z" }
    }
    ShapePath {
      fillColor: root.color
      strokeWidth: -1
      // the sheet below the wave, and the next one under the corner
      PathSvg { path: "M1 10.916C5.423 8.829 9.688 13.084 17 8.298V10.9L12.9 15H1Z M17 12.6V15H14.6Z" }
    }
  }
}
