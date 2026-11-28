import QtQuick

Item {
    id: root

    property int rev: 0   // bumped when the model changes so `current` re-evaluates
    readonly property var current: {
        const r = rev
        const i = shelf.currentIndex
        return (i >= 0 && i < App.gamesModel.count) ? App.gamesModel.get(i) : null
    }

    function handle(action) {
        switch (action) {
        case "left": shelf.move(-1); break
        case "right": shelf.move(1); break
        case "tabPrev": tabs.step(-1); break
        case "tabNext": tabs.step(1); break
        case "accept": App.launch(shelf.currentIndex); break
        case "favorite": App.toggleFavorite(shelf.currentIndex); break
        }
    }

    Connections {
        target: App.gamesModel
        function onModelReset() {
            shelf.currentIndex = 0
            shelf.positionViewAtBeginning()
            root.rev++
        }
        function onDataChanged() { root.rev++ }
        function onRowsRemoved() { root.rev++ }
    }

    Image {
        anchors.fill: parent
        source: root.current ? root.current.coverUrl : ""
        asynchronous: true
        fillMode: Image.PreserveAspectCrop
        sourceSize: Qt.size(640, 640)
        opacity: 0.22
    }
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#00000000" }
            GradientStop { position: 1.0; color: Theme.background }
        }
    }

    PlatformTabs {
        id: tabs
        anchors { top: parent.top; left: parent.left; right: parent.right; margins: 40 }
        height: 56
    }

    Text {
        anchors { right: parent.right; top: parent.top; margins: 40 }
        text: App.scanning ? qsTr("Scanning...") : (App.gamepad.connected ? qsTr("Controller connected") : "")
        color: Theme.textDim
        font.pixelSize: 16
        font.family: Theme.fontFamily
    }

    GameDetails {
        anchors { left: parent.left; top: tabs.bottom; margins: 40; topMargin: 50 }
        game: root.current
        visible: root.current !== null
    }

    Text {
        anchors.centerIn: parent
        visible: App.gamesModel.count === 0
        horizontalAlignment: Text.AlignHCenter
        text: qsTr("No games here yet.\nPress Menu (Start / Tab) > Settings and choose your ROM folders and emulators.")
        color: Theme.textDim
        font.pixelSize: 24
        font.family: Theme.fontFamily
    }

    GameShelf {
        id: shelf
        anchors { left: parent.left; right: parent.right; bottom: hints.top; bottomMargin: 24 }
        height: 340
        visible: count > 0
        onActivated: function(i) { App.launch(i) }
    }

    Text {
        id: hints
        anchors { bottom: parent.bottom; horizontalCenter: parent.horizontalCenter; bottomMargin: 24 }
        text: qsTr("A  Play      Y  Favorite      LB / RB  Switch tab      Start  Menu")
        color: Theme.textDim
        font.pixelSize: 18
        font.family: Theme.fontFamily
    }
}
