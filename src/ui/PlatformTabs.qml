import QtQuick

Item {
    id: root

    function step(delta) {
        const t = App.tabs
        if (!t || t.length === 0) return
        let cur = 0
        for (let i = 0; i < t.length; ++i)
            if (t[i].id === App.currentTab) cur = i
        App.selectTab(t[(cur + delta + t.length) % t.length].id)
    }

    Row {
        spacing: 12
        anchors.verticalCenter: parent.verticalCenter

        Repeater {
            model: App.tabs
            delegate: Rectangle {
                required property var modelData
                readonly property bool selected: modelData.id === App.currentTab
                height: 44
                width: label.implicitWidth + 40
                radius: 22
                color: selected ? Theme.accent : Theme.surface
                Behavior on color { ColorAnimation { duration: Theme.ms(150) } }

                Text {
                    id: label
                    anchors.centerIn: parent
                    text: modelData.name
                    color: selected ? "white" : Theme.textDim
                    font.pixelSize: 20
                    font.bold: selected
                    font.family: Theme.fontFamily
                }
                MouseArea { anchors.fill: parent; onClicked: App.selectTab(modelData.id) }
            }
        }
    }
}
