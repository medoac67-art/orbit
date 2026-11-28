import QtQuick
import QtQuick.Dialogs

Item {
    id: root
    signal closeRequested()
    signal dialogClosed()

    property int sel: -1   // -1 = autostart row, 0.. = platform rows

    function pickFolder(platformId) { folderDialog.platformId = platformId; folderDialog.open() }
    function pickEmulator(platformId) { fileDialog.platformId = platformId; fileDialog.open() }

    function handle(action) {
        const n = App.platformsInfo.length
        if (action === "up") sel = Math.max(-1, sel - 1)
        else if (action === "down") sel = Math.min(n - 1, sel + 1)
        else if (action === "accept") {
            if (sel === -1) App.setAutostart(!App.autostart)
            else pickFolder(App.platformsInfo[sel].id)
        } else if (action === "secondary") {
            if (sel >= 0) pickEmulator(App.platformsInfo[sel].id)
        } else if (action === "back") closeRequested()
    }

    FolderDialog {
        id: folderDialog
        property string platformId
        onAccepted: { App.setRomDir(platformId, selectedFolder.toString()); root.dialogClosed() }
        onRejected: root.dialogClosed()
    }
    FileDialog {
        id: fileDialog
        property string platformId
        nameFilters: [qsTr("Executables (*.exe)"), qsTr("All files (*)")]
        onAccepted: { App.setEmulatorPath(platformId, selectedFile.toString()); root.dialogClosed() }
        onRejected: root.dialogClosed()
    }

    Text {
        id: title
        anchors { left: parent.left; top: parent.top; margins: 40 }
        text: qsTr("Settings")
        color: Theme.text
        font.pixelSize: 40
        font.bold: true
        font.family: Theme.fontFamily
    }
    Text {
        id: hw
        anchors { left: parent.left; right: parent.right; top: title.bottom; margins: 40; topMargin: 8 }
        text: App.hardwareSummary
        color: Theme.textDim
        elide: Text.ElideRight
        font.pixelSize: 16
        font.family: Theme.fontFamily
    }

    Rectangle {
        id: autostartRow
        anchors { left: parent.left; right: parent.right; top: hw.bottom; margins: 40; topMargin: 24 }
        height: 56
        radius: 12
        color: root.sel === -1 ? Theme.accent : Theme.surface
        Text {
            anchors { verticalCenter: parent.verticalCenter; left: parent.left; leftMargin: 20 }
            text: qsTr("Start Orbit when Windows starts: ") + (App.autostart ? qsTr("ON") : qsTr("OFF"))
            color: "white"
            font.pixelSize: 20
            font.family: Theme.fontFamily
        }
        MouseArea { anchors.fill: parent; onClicked: { root.sel = -1; App.setAutostart(!App.autostart) } }
    }

    ListView {
        id: list
        anchors { left: parent.left; right: parent.right; top: autostartRow.bottom; bottom: hints.top
                  margins: 40; topMargin: 16; bottomMargin: 16 }
        spacing: 10
        clip: true
        model: App.platformsInfo
        currentIndex: root.sel

        delegate: Rectangle {
            id: rowItem
            required property var modelData
            required property int index
            readonly property bool picked: index === root.sel
            width: list.width
            height: 96
            radius: 12
            color: picked ? Theme.accent : Theme.surface

            Column {
                anchors { left: parent.left; right: buttons.left; verticalCenter: parent.verticalCenter; margins: 20 }
                spacing: 6
                Text {
                    text: modelData.name
                    color: "white"
                    font.pixelSize: 22
                    font.bold: true
                    font.family: Theme.fontFamily
                }
                Text {
                    width: parent.width
                    elide: Text.ElideMiddle
                    text: qsTr("ROM folder: ") + (modelData.romDir !== "" ? modelData.romDir : qsTr("not set"))
                    color: modelData.romDir !== "" ? "white" : Theme.danger
                    font.pixelSize: 15
                    font.family: Theme.fontFamily
                }
                Text {
                    width: parent.width
                    elide: Text.ElideMiddle
                    text: qsTr("Emulator: ") + (modelData.emulatorPath !== "" ? modelData.emulatorPath : qsTr("not set"))
                    color: modelData.emulatorPath !== "" ? "white" : Theme.danger
                    font.pixelSize: 15
                    font.family: Theme.fontFamily
                }
            }
            Row {
                id: buttons
                anchors { right: parent.right; verticalCenter: parent.verticalCenter; rightMargin: 16 }
                spacing: 10
                Repeater {
                    model: [qsTr("Folder... (A)"), qsTr("Emulator... (X)")]
                    delegate: Rectangle {
                        required property string modelData
                        required property int index
                        width: 150
                        height: 40
                        radius: 8
                        color: Theme.surfaceHigh
                        Text {
                            anchors.centerIn: parent
                            text: modelData
                            color: Theme.text
                            font.pixelSize: 15
                            font.family: Theme.fontFamily
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                const rowId = rowItem.modelData.id
                                if (index === 0) root.pickFolder(rowId); else root.pickEmulator(rowId)
                            }
                        }
                    }
                }
            }
            MouseArea { anchors.fill: parent; z: -1; onClicked: root.sel = index }
        }
    }

    Text {
        id: hints
        anchors { bottom: parent.bottom; horizontalCenter: parent.horizontalCenter; bottomMargin: 24 }
        text: qsTr("A  ROM folder      X  Emulator      B  Back")
        color: Theme.textDim
        font.pixelSize: 18
        font.family: Theme.fontFamily
    }
}
