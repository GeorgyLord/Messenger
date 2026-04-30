import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Item {
  id: filasharer
  anchors.fill: parent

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

  =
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

      Rectangle {
        width: 130
        height: 35
        radius: 10
        color: "blue"
        Text {
          text: "Все файлы"
          font.pixelSize: 15
          color: "white"
          anchors.centerIn: parent
        }
      }
      Rectangle {
        width: 110
        height: 35
        radius: 10
        color: "#F5F5F5"
        Text {
          text: "Загрузки"
          font.pixelSize: 15
          anchors.centerIn: parent
        }
      }
      Rectangle {
        width: 110
        height: 35
        radius: 10
        color: "#F5F5F5"
        Text {
          text: "Раздачи"
          font.pixelSize: 15
          anchors.centerIn: parent
        }
      }
      Rectangle {
        width: 90
        height: 35
        radius: 10
        color: "#F5F5F5"
        Text {
          text: "Поиск"
          font.pixelSize: 15
          anchors.centerIn: parent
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


    Rectangle {
      color: "#E5E5E5"
      radius: 5
      anchors.top: searchBarBg.bottom
      anchors.topMargin: 5
      anchors.left: parent.left
      anchors.leftMargin: 19
      anchors.right: parent.right
      anchors.rightMargin: 19
      height: 82
    }


    Rectangle {
      color: "white"
      radius: 5
      anchors.top: searchBarBg.bottom
      anchors.topMargin: 6
      anchors.left: parent.left
      anchors.leftMargin: 20
      anchors.right: parent.right
      anchors.rightMargin: 20
      height: 80

      Image {
        x: 5
        y: 5
        height: 40
        width: 40
        source: "file:../../images/Group 45.png"
        fillMode: Image.PreserveAspectCrop
      }

      Text {
        text: "Название файла"
        x: 50
        y: 10
        font.pixelSize: 15
      }

      Text {
        text: "2,5 Мб"
        x: 50
        y: 30
        font.pixelSize: 10
      }

      Rectangle {
        x: 50
        y: 50
        color: "#00C853"
        height: 5
        width: parent.width - 60
        radius: 5
      }
    }
  }
}
