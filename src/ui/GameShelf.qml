import QtQuick

ListView {
    id: shelf
    signal activated(int index)

    orientation: ListView.Horizontal
    spacing: 28
    model: App.gamesModel
    cacheBuffer: 600
    boundsBehavior: Flickable.StopAtBounds
    highlightRangeMode: ListView.StrictlyEnforceRange
    preferredHighlightBegin: (width - 230) / 2
    preferredHighlightEnd: (width + 230) / 2
    highlightMoveDuration: Theme.ms(200)
    keyNavigationEnabled: false

    function move(delta) {
        const n = currentIndex + delta
        if (n >= 0 && n < count) currentIndex = n
    }

    delegate: Item {
        id: card
        required property int index
        required property string title
        required property string coverUrl
        required property bool favorite
        readonly property bool current: ListView.isCurrentItem

        width: 230
        height: 340

        Rectangle {
            anchors.centerIn: parent
            width: 210
            height: 300
            radius: 14
            clip: true
            color: Theme.surfaceHigh
            border.width: card.current ? 3 : 0
            border.color: Theme.accent
            scale: card.current ? 1.08 : 0.95
            Behavior on scale { NumberAnimation { duration: Theme.ms(150) } }

            Image {
                anchors.fill: parent
                source: card.coverUrl
                asynchronous: true
                fillMode: Image.PreserveAspectCrop
                sourceSize: Qt.size(260, 360)   // decode small: saves RAM on weak PCs
                visible: card.coverUrl !== ""
            }
            Text {
                anchors.fill: parent
                anchors.margins: 16
                visible: card.coverUrl === ""
                text: card.title
                color: Theme.text
                wrapMode: Text.Wrap
                elide: Text.ElideRight
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 24
                font.bold: true
                font.family: Theme.fontFamily
            }
            Text {
                visible: card.favorite
                anchors.top: parent.top
                anchors.right: parent.right
                anchors.margins: 10
                text: "\u2605"
                color: "#ffd24a"
                font.pixelSize: 28
            }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: shelf.currentIndex = card.index
            onDoubleClicked: shelf.activated(card.index)
        }
    }
}
