import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Item {
  id: settings
  anchors.fill: parent
  signal fileSuccess
  signal dialogSuccess
  property bool isExiting: true

  Rectangle {
    anchors.fill: parent
    color: "white"
    z: -1
  }

  Text {
    text: "SETTINGS          +"
    x: 10
    y: 10
    font.pointSize: 18
  }

  Rectangle {
    x: 0
    y: 50
    height: 1
    width: 290
    color: "dimgray"
  }

  Rectangle {
    x: 290
    y: 0
    height: 1000
    width: 2
    color: "dimgray"
  }

  Button {
    id: transferButton
    width: 290
    height: 80
    anchors.bottom: chatButton.top
    anchors.bottomMargin: 0

    MouseArea {
      anchors.fill: parent
      hoverEnabled: true
      cursorShape: Qt.PointingHandCursor
      onClicked: {
        isExiting = false
        fileSuccess()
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
      height: 1
      width: 290
      color: "dimgray"
    }
    Rectangle {
      x: 0
      y: 79
      height: 1
      width: 290
      color: "dimgray"
    }
    Text {
      text: "Передача файлов"
      font.pixelSize: 20
      x: 50
      y: 25
    }
    Image {
      x: 20
      y: 30
      height: 20
      width: 20
      source: "file:../../images/swap_horiz.png"
      fillMode: Image.PreserveAspectCrop
    }
  }

  Button {
    id: chatButton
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
      height: 1
      width: 290
      color: "dimgray"
    }
    Rectangle {
      x: 0
      y: 79
      height: 1
      width: 290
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

  Rectangle {
    id: rightContainer
    anchors.left: parent.left
    anchors.leftMargin: 474
    anchors.right: parent.right
    anchors.rightMargin: 0
    y: 69
    height: 237
    color: "gray"
    radius: 5
  }

  Rectangle {
    id: privacyRect
    anchors.left: parent.left
    anchors.leftMargin: 475
    anchors.right: parent.right
    anchors.rightMargin: 0
    y: 70
    height: 235
    color: "white"
    radius: 5

    Image {
      x: 10
      y: 10
      height: 40
      width: 40
      source: "file:../../images/Group 49.png"
      fillMode: Image.PreserveAspectCrop
    }

    Text {
      text: "Приватность"
      font.pixelSize: 15
      x: 60
      y: 10
    }

    Text {
      text: "Настройки приватности и шифрования"
      font.pixelSize: 10
      x: 60
      y: 35
      color: "gray"
    }

    Rectangle {
      x: 13
      y: 58
      height: 83
      anchors.left: parent.left
      anchors.leftMargin: 13
      anchors.right: parent.right
      anchors.rightMargin: 13
      color: sHactive.checked ? "#F87171" : "#00ca71"
      radius: 10
    }

    Rectangle {
      id: sHrect
      x: 15
      y: 60
      height: 80
      anchors.left: parent.left
      anchors.leftMargin: 15
      anchors.right: parent.right
      anchors.rightMargin: 15
      color: sHactive.checked ? "#FEE2E2" : "#e5f9ed"
      radius: 10

      Image {
        x: 13
        y: 13
        height: 15
        width: 13
        source: sHactive.checked ? "file:../../images/Vector 102.png" : "file:../../images/Vector 62.png"
        fillMode: Image.PreserveAspectCrop
      }

      Text {
        text: sHactive.checked ? "Шифрование отключено" : "Шифрование активно"
        font.pixelSize: 15
        x: 36
        y: 10
        color: sHactive.checked ? "#DC2626" : "#00ca71"
      }

      Switch {
        id: sHactive
        anchors.right: parent.right
        anchors.rightMargin: 13
        y: 25
      }

      Text {
        text: sHactive.checked ? "Соединение небезопасно ваши сообщения не защищены." : "Ваши сообщения защищены с помощью RSA + AES шифрования."
        font.pixelSize: 15
        x: 36
        y: 30
        color: sHactive.checked ? "#DC2626" : "#00ca71"
      }

      Text {
        text: sHactive.checked ? "" : "Только вы и получатель можете их прочитать."
        font.pixelSize: 15
        x: 36
        y: 50
        color: sHactive.checked ? "#DC2626" : "#00ca71"
      }
    }

    Rectangle {
      x: 13
      y: 158
      height: 63
      anchors.left: parent.left
      anchors.leftMargin: 13
      anchors.right: parent.right
      anchors.rightMargin: 13
      color: "gray"
      radius: 10
    }

    Rectangle {
      x: 15
      y: 160
      height: 60
      anchors.left: parent.left
      anchors.leftMargin: 15
      anchors.right: parent.right
      anchors.rightMargin: 15
      color: "#f5f5f5"
      radius: 10

      Image {
        x: 13
        y: 20
        height: 15
        width: 13
        source: "file:../../images/Vector 61.png"
        fillMode: Image.PreserveAspectCrop
      }

      Text {
        text: "Ключи безопасности"
        font.pixelSize: 15
        x: 36
        y: 10
        color: "black"
      }

      Text {
        text: "Управление ключами шифрования"
        font.pixelSize: 15
        x: 36
        y: 30
        color: "black"
      }
    }
  }

  Rectangle {
    id: secondContainer
    anchors.left: parent.left
    anchors.leftMargin: 474
    anchors.right: parent.right
    anchors.rightMargin: 0
    y: 329
    height: 277
    color: "gray"
    radius: 5
  }

  Rectangle {
    id: shareRect
    anchors.left: parent.left
    anchors.leftMargin: 475
    anchors.right: parent.right
    anchors.rightMargin: 0
    y: 330
    height: 275
    color: "white"
    radius: 5

    Image {
      x: 10
      y: 10
      height: 40
      width: 40
      source: "file:../../images/strelochki.PNG"
      fillMode: Image.PreserveAspectCrop
    }

    Text {
      text: "Служба раздачи"
      font.pixelSize: 15
      x: 60
      y: 10
    }

    Text {
      text: "Управление фоновой службой файлообмена"
      font.pixelSize: 10
      x: 60
      y: 35
      color: "gray"
    }

    Rectangle {
      x: 13
      y: 78
      height: 63
      anchors.left: parent.left
      anchors.leftMargin: 13
      anchors.right: parent.right
      anchors.rightMargin: 13
      color: "gray"
      radius: 10
    }

    Rectangle {
      x: 15
      y: 80
      height: 60
      anchors.left: parent.left
      anchors.leftMargin: 15
      anchors.right: parent.right
      anchors.rightMargin: 15
      color: "#f5f5f5"
      radius: 10

      Text {
        text: "Автозапуск службы"
        font.pixelSize: 15
        x: 20
        y: 10
        color: "black"
      }

      Text {
        text: "Запускать службу при старте приложения"
        font.pixelSize: 15
        x: 20
        y: 30
        color: "gray"
      }

      Switch {
        anchors.right: parent.right
        anchors.rightMargin: 13
        y: 15
      }
    }

    Rectangle {
      x: 13
      y: 158
      height: 103
      anchors.left: parent.left
      anchors.leftMargin: 13
      anchors.right: parent.right
      anchors.rightMargin: 13
      color: "gray"
      radius: 10
    }

    Rectangle {
      x: 15
      y: 160
      height: 100
      anchors.left: parent.left
      anchors.leftMargin: 15
      anchors.right: parent.right
      anchors.rightMargin: 15
      color: "#f5f5f5"
      radius: 10

      Text {
        text: "Статус службы"
        font.pixelSize: 15
        x: 20
        y: 10
        color: "black"
      }

      Text {
        text: "Служба активна"
        font.pixelSize: 15
        x: 20
        y: 30
        color: "gray"
      }
    }

    Button {
      x: 35
      y: 220
      width: 180
      height: 30
      background: Rectangle {
        color: "#DC2626"
        radius: 5
        Text {
          text: "Остановить службу"
          font.pixelSize: 15
          color: "white"
          anchors.centerIn: parent
        }
      }
    }

    Button {
      x: 235
      y: 220
      width: 180
      height: 30
      background: Rectangle {
        color: "#0062FF"
        radius: 5
        Text {
          text: "Перезапустить"
          font.pixelSize: 15
          color: "white"
          anchors.centerIn: parent
        }
      }
    }
  }
}
