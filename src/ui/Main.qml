import QtQuick
import QtQuick.Window

Window {
    id: win
    width: 1280
    height: 720
    visible: true
    title: "Orbit"
    color: Theme.background
    visibility: App.windowed ? Window.Windowed : Window.FullScreen

    property string page: "library"   // "library" | "settings"
    property string toastText: ""

    readonly property var keyMap: ({
        [Qt.Key_Up]: "up", [Qt.Key_Down]: "down", [Qt.Key_Left]: "left", [Qt.Key_Right]: "right",
        [Qt.Key_Return]: "accept", [Qt.Key_Enter]: "accept", [Qt.Key_Space]: "accept",
        [Qt.Key_Escape]: "back", [Qt.Key_Backspace]: "back",
        [Qt.Key_X]: "secondary", [Qt.Key_F]: "favorite",
        [Qt.Key_Q]: "tabPrev", [Qt.Key_E]: "tabNext",
        [Qt.Key_Tab]: "menu", [Qt.Key_M]: "menu"
    })

    Component.onCompleted: Theme.animations = !App.lowEnd

    function dispatch(action) {
        if (menu.opened) { menu.handle(action); return }
        if (action === "menu") { menu.open(); return }
        if (page === "settings") settings.handle(action)
        else library.handle(action)
    }

    // Hide the whole frontend while a game runs: zero GPU/CPU use for the UI.
    Connections {
        target: App
        function onRunningChanged() {
            if (App.running) {
                win.hide()
            } else {
                if (App.windowed) win.showNormal(); else win.showFullScreen()
                win.raise()
                win.requestActivate()
                input.forceActiveFocus()
            }
        }
        function onNotify(message) {
            win.toastText = message
            toastTimer.restart()
        }
    }

    // Gamepad -> same actions as the keyboard.
    Connections {
        target: App.gamepad
        function onNavigate(direction) { win.dispatch(["", "up", "down", "left", "right"][direction]) }
        function onAccept() { win.dispatch("accept") }
        function onBack() { win.dispatch("back") }
        function onSecondary() { win.dispatch("secondary") }
        function onFavorite() { win.dispatch("favorite") }
        function onTabPrevious() { win.dispatch("tabPrev") }
        function onTabNext() { win.dispatch("tabNext") }
        function onMenu() { win.dispatch("menu") }
    }

    Item {
        id: input
        anchors.fill: parent
        focus: true
        Keys.onPressed: function(event) {
            const action = win.keyMap[event.key]
            if (action) { win.dispatch(action); event.accepted = true }
        }

        LibraryPage {
            id: library
            anchors.fill: parent
            visible: win.page === "library"
        }

        SettingsPage {
            id: settings
            anchors.fill: parent
            visible: win.page === "settings"
            onCloseRequested: win.page = "library"
            onDialogClosed: input.forceActiveFocus()
        }

        QuickMenu {
            id: menu
            anchors.fill: parent
            page: win.page
            onChosen: function(choice) {
                if (choice === "rescan") App.rescan()
                else if (choice === "settings") win.page = "settings"
                else if (choice === "library") win.page = "library"
                else if (choice === "exit") App.quit()
            }
        }

        Rectangle {
            id: toast
            visible: win.toastText !== ""
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: 24
            radius: 10
            color: Theme.surfaceHigh
            border.color: Theme.danger
            width: Math.min(parent.width - 80, toastLabel.implicitWidth + 40)
            height: toastLabel.implicitHeight + 24
            Text {
                id: toastLabel
                anchors.centerIn: parent
                width: parent.width - 40
                text: win.toastText
                color: Theme.text
                wrapMode: Text.Wrap
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 18
                font.family: Theme.fontFamily
            }
        }
        Timer { id: toastTimer; interval: 4500; onTriggered: win.toastText = "" }
    }
}
