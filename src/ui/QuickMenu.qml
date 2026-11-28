import QtQuick

Item {
    id: root
    property string page: "library"
    property bool opened: false
    property int sel: 0
    signal chosen(string choice)

    visible: opened

    readonly property var items: [
        { key: "resume", label: qsTr("Resume") },
        { key: "rescan", label: qsTr("Rescan library") },
        page === "library" ? { key: "settings", label: qsTr("Settings") }
                           : { key: "library", label: qsTr("Back to library") },
        { key: "exit", label: qsTr("Exit Orbit") }
    ]

    function open() { sel = 0; opened = true }
    function close() { opened = false }

    function handle(action) {
        if (action === "up") sel = Math.max(0, sel - 1)
        else if (action === "down") sel = Math.min(items.length - 1, sel + 1)
        else if (action === "accept") { const k = items[sel].key; close(); chosen(k) }
        else if (action === "back" || action === "menu") close()
    }

    Rectangle {
        anchors.fill: parent
        color: "#cc000000"
        MouseArea { anchors.fill: parent; onClicked: root.close() }
    }

    Rectangle {
        anchors.centerIn: parent
        width: 440
        height: col.implicitHeight + 48
        radius: 18
        color: Theme.surface

        Column {
            id: col
            anchors { left: parent.left; right: parent.right; top: parent.top; margins: 24 }
            spacing: 10
            Repeater {
                model: root.items
                delegate: Rectangle {
                    required property var modelData
                    required property int index
                    width: col.width
                    height: 56
                    radius: 12
                    color: index === root.sel ? Theme.accent : Theme.surfaceHigh
                    Text {
                        anchors.centerIn: parent
                        text: modelData.label
                        color: "white"
                        font.pixelSize: 22
                        font.family: Theme.fontFamily
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: { root.sel = index; root.handle("accept") }
                    }
                }
            }
        }
    }
}
