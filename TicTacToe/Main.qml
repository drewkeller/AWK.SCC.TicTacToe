import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

ApplicationWindow {
    id: root

    property string winner
    property bool isGameOver

    width: 640
    height: 640
    visible: true
    title: qsTr("TicTacToe")

    background: Rectangle {
        color: "gray"
    }

    Game {
        id: game
    }
    Connections {
        target: game

        function onGameOver(winner: string): void {
            root.winner = winner
            root.isGameOver = true
        }
    }

    component GridCell: Rectangle {
        anchors.margins: 10
        implicitWidth: 200
        implicitHeight: 200
    }

    GridLayout {
        id: grid
        anchors.fill: parent
        columns: 3

        Repeater {
            id: cells
            model: 9

            GridCell {
                id: cell

                property bool canClick: cell.cellText === "" && !root.isGameOver
                property string cellText: ""

                color: "black"
                border.color: hoverHandler.hovered && canClick ? "red" : "transparent"
                border.width: 5
                Layout.alignment: Qt.AlignCenter

                Text {
                    id: text
                    anchors.fill: parent
                    text: cell.cellText
                    font.pixelSize: 120
                    font.family: "Arial Black"
                    font.bold: true
                    color: "lightgray"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    scale: cell.cellText === "" ? 0 : 1.0
                    Behavior on scale {
                        NumberAnimation {
                            target: text
                            property: "scale"
                            duration: 500
                            easing.type: Easing.OutBounce
                            easing.amplitude: 0.5
                        }
                    }
                }

                HoverHandler {
                    id: hoverHandler
                }

                TapHandler {
                    id: tapHandler

                    onTapped: {
                        if(canClick) {
                            game.handleCellClick(index)
                        }
                    }
                }

            }
        }
    }

    Connections {
        target: game
        function onSetCell(cellText: string, cellIndex: int): void {
            var cell = cells.itemAt(cellIndex);
            if(cell) {
                cell.cellText = cellText;
            }
        }
    }

    Rectangle {
        id: gameOverRect

        anchors.centerIn: parent
        height: 200
        width: parent.width
        scale: root.isGameOver ? 1.0 : 0
        Behavior on scale {
            NumberAnimation {
                target: gameOverRect
                property: "scale"
                duration: 500
                easing.type: Easing.OutBounce
                easing.amplitude: 0.5
            }
        }

        visible: root.winner != ""

        Label {
            anchors.centerIn: parent
            font.pixelSize: 120
            font.family: "Arial"
            scale: gameOverRect.scale
            text: (root.winner == "X" || root.winner == "O")
                  ? `${root.winner} wins!`
                  : root.winner
        }
    }
}
