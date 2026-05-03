import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Item {
  id: filasharer
  anchors.fill: parent
  property int colorstate: 0
  signal dialogSuccess
  signal settingsSuccess

  property bool isExiting: true


  Rectangle {
    anchors.fill: parent
    color: "white"
    z: -1
  }


  Rectangle {
    id: leftPanel
    width: 290
    anchors.left: parent.left
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    color: "transparent"


    Text {
      text: "File sharer"
      x: 10
      y: 10
      font.pointSize: 18
    }

    Rectangle {
      y: 50
      width: 290
      height: 1
      color: "dimgray"
    }


    Rectangle {
      id: leftSpacer
      anchors.top: parent.top
      anchors.topMargin: 51
      anchors.bottom: chatButton.top
      color: "transparent"
    }


    Button {
      id: chatButton
      width: 290
      height: 80
      anchors.bottom: settingsButton.top
      anchors.bottomMargin: 0

      MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: {
          isExiting = false
          dialogSuccess()
          isExiting = true
        }
      }

      Image {
        source: "file:../../images/gradient_1440_1024.png"
        anchors.fill: parent
      }

      Rectangle {
        x: 0
        y: 0
        width: 290
        height: 1
        color: "dimgray"
      }
      Rectangle {
        x: 0
        y: 79
        width: 290
        height: 1
        color: "dimgray"
      }

      Text {
        text: "Чат"
        font.pixelSize: 20
        x: 50
        y: 25
      }

      Image {
        x: 20
        y: 30
        height: 20
        width: 20
        source: "file:../../images/4644327-200.png"
        fillMode: Image.PreserveAspectCrop
      }
    }


    Button {
      id: settingsButton
      width: 290
      height: 80
      anchors.bottom: parent.bottom
      anchors.bottomMargin: 0

      MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: {
          isExiting = false
          settingsSuccess()
          isExiting = true
        }
      }

      Image {
        source: "file:../../images/gradient_1440_1024.png"
        anchors.fill: parent
      }

      Rectangle {
        x: 0
        y: 0
        width: 290
        height: 1
        color: "dimgray"
      }
      Rectangle {
        x: 0
        y: 79
        width: 290
        height: 1
        color: "dimgray"
      }

      Text {
        text: "Настройки"
        font.pixelSize: 20
        x: 50
        y: 25
      }

      Image {
        x: 20
        y: 30
        height: 20
        width: 20
        source: "file:../../images/Settings.png"
        fillMode: Image.PreserveAspectCrop
      }
    }
  }


  Rectangle {
    x: 290
    width: 2
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    color: "dimgray"
  }


  Rectangle {
    id: rightArea
    anchors.left: parent.left
    anchors.leftMargin: 292
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.bottom: parent.bottom
    color: "transparent"
    clip: true


    Row {
      id: topButtonsRow
      spacing: 10
      anchors.top: parent.top
      anchors.topMargin: 20
      anchors.left: parent.left
      anchors.leftMargin: 20

     Button{
       width: 130
       height: 35
       onClicked:{
         colorstate = 0
       }
       background:  Rectangle {
         anchors.fill: parent
         radius: 10
         color: colorstate === 0 ? "blue" : "gainsboro"
        }
       Text {
         text: "Все файлы"
         font.pixelSize: 15
         color: "Black"
         anchors.centerIn: parent
       }
      }
     Button{
       width: 110
       height: 35
       onClicked:{
         colorstate = 1
       }
       background: Rectangle {
         radius: 10
         color: colorstate === 1 ? "blue" : "gainsboro"
         Text {
           text: "Загрузки"
           font.pixelSize: 15
           anchors.centerIn: parent
         }
       }
     }
      Button{
        width: 110
        height: 35
        onClicked:{
          colorstate = 2
        }
        background: Rectangle {
          radius: 10
          color: colorstate === 2 ? "blue" : "gainsboro"
          Text {
            text: "Раздачи"
            font.pixelSize: 15
            anchors.centerIn: parent
          }
        }
      }
      Button{
        width: 90
        height: 35
        onClicked:{
          colorstate = 3
        }
        background: Rectangle {
          radius: 10
          color: colorstate === 3 ? "blue" : "gainsboro"
          Text {
            text: "Поиск"
            font.pixelSize: 15
            anchors.centerIn: parent
          }
        }
      }

    }


    Rectangle {
      id: searchBarBg
      color: "gainsboro"
      radius: 5
      anchors.top: topButtonsRow.bottom
      anchors.topMargin: 20
      anchors.left: parent.left
      anchors.leftMargin: 20
      anchors.right: parent.right
      anchors.rightMargin: 20
      height: 40

      TextField {
        placeholderText: "Поиск"
        width: parent.width
        color: "slategray"
        font.pixelSize: 20
        height: 40
        background: Rectangle {
          color: "gainsboro"
          radius: 5
        }
      }
    }
    ListView{
      height: parent.height-170
      width:parent.width-45
      y:140
      x:20
      Rectangle{
          anchors.fill: parent
          color:"gainsboro"
      }
      ScrollBar.vertical: ScrollBar {
        id: tel
        policy: ScrollBar.AlwaysOn
        anchors.right: parent.right
        anchors.rightMargin: 2
        width: 3
        opacity: 0.4

        HoverHandler {
          id: hoverHandler
          cursorShape: Qt.PointingHandCursor
        }

        contentItem: Rectangle {
          radius: 2
          color: hoverHandler.hovered ? "#6C8EBF" : "#478CFC"

          Behavior on color {
            ColorAnimation {
              duration: 150
            }
          }
        }

        background: Rectangle {
          color: "transparent";
          radius: 2
        }

        onHoveredChanged: {
          if (hovered) {
            tel.opacity = 0.7
          } else {
            tel.opacity = 0.4
          }
        }
      }
    }
  }
}
