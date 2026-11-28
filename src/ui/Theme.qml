pragma Singleton
import QtQuick

QtObject {
    readonly property color background: "#0b0f17"
    readonly property color surface: "#151b27"
    readonly property color surfaceHigh: "#1f2937"
    readonly property color accent: "#4f8cff"
    readonly property color text: "#f2f5fa"
    readonly property color textDim: "#8f9bb0"
    readonly property color danger: "#ff6b7a"
    readonly property string fontFamily: "Segoe UI"

    // Turned off automatically on low-end machines (see Main.qml).
    property bool animations: true
    function ms(value) { return animations ? value : 0 }
}
