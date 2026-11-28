import QtQuick

Column {
    id: root
    property var game: null
    spacing: 12

    Text {
        width: 1000
        text: root.game ? root.game.title : ""
        elide: Text.ElideRight
        color: Theme.text
        font.pixelSize: 46
        font.bold: true
        font.family: Theme.fontFamily
    }
    Row {
        spacing: 24
        Repeater {
            model: root.game ? [root.game.platformName,
                                qsTr("Played: ") + root.game.playtimeText,
                                qsTr("Last played: ") + root.game.lastPlayedText] : []
            delegate: Text {
                required property string modelData
                text: modelData
                color: Theme.textDim
                font.pixelSize: 20
                font.family: Theme.fontFamily
            }
        }
    }
}
