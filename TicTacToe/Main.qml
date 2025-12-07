import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Logger2 1.0

ApplicationWindow {
    id: root

    property string winner
    property bool isGameOver

    width: 640
    height: 800
    visible: true
    title: qsTr("TicTacToe")

    background: Rectangle {
        color: "gray"
    }

    Game {
        id: game
        currentPlayer: "X";
    }
    Connections {
        target: game

        function onGameOver(winner: string): void {
            root.winner = winner;
            root.isGameOver = winner !== "";
        }
    }

    component GridCell: Rectangle {
        anchors.margins: 10
        implicitWidth: 200
        implicitHeight: 200
    }

    GridLayout {
        id: grid

        anchors.top: parent.top
        anchors.topMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter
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

        TapHandler {
            onTapped: {
                logArea.clear();
                game.handleResetGameClick();
            }
            gesturePolicy: TapHandler.ReleaseWithinBounds // prevent tap-through
        }
    }

    Rectangle {
        height: 50
        width: parent.width
        anchors.bottomMargin: 10
        anchors.bottom: consoleRectangle.top
        anchors.horizontalCenter: parent.horizontalCenter
        color: "gray"
        Label {
            anchors.fill: parent
            text: `Turn: ${game.currentPlayer}`
            font.pixelSize: 50
            font.family: "Arial"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }

    Rectangle {
        id: consoleRectangle
        height: 100
        width: parent.width
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        color: "black"
        ScrollView {
            anchors.fill: parent
            TextArea {
                id: logArea
                color: "lightgray"
                font.family: "Consolas"
                readOnly: true
                textFormat: Text.PlainText
                wrapMode: TextEdit.WrapAtWordBoundaryOrAnywhere
                onTextChanged: {
                    logArea.cursorPosition = logArea.text.length
                }
            }
        }
    }
    Connections{
        target: LoggerItem

        function onMessageLogged(message: string): void {
            logArea.append(message);
        }
    }
}
