import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

ApplicationWindow {
    id: root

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

    component GridCell: Rectangle {
        id: cell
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
                property bool canClick: text.text === ""
                property string cellText: text.text

                color: "black"
                border.color: hoverHandler.hovered && canClick ? "red" : "transparent"
                border.width: 5
                Layout.alignment: Qt.AlignCenter

                Text {
                    id: text
                    anchors.fill: parent
                    text: ""
                    font.pixelSize: 120
                    font.family: "Arial Black"
                    font.bold: true
                    color: "white"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                HoverHandler {
                    id: hoverHandler
                }

                TapHandler {
                    id: tapHandler

                    onTapped: {
                        game.handleCellClick(index)
                    }
                }

                Connections {
                    target: game
                    function onSetCell(cellText: string, cellIndex: int): void {
                        if(cellIndex === index) {
                            text.text = cellText
                        }
                    }
                }

            }
        }
    }
}
