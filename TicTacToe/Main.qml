import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

ApplicationWindow {
    id: root

    width: 640
    height: 640
    visible: true
    title: qsTr("TicTacToe")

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

        Connections {
            target: board
            onSetCell: (player, cellIndex) => {
                let cell = grid.cells[cellIndex]
                cell.text = player
            }
        }

        Repeater {
            id: cells
            model: 9

            GridCell {
                property bool canClick: text.text === ""

                color: "gray"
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
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                HoverHandler {
                    id: hoverHandler
                }

                TapHandler {
                    id: tapHandler

                    onTapped: text.text = `${index}`
                }

            }
        }
    }
}
