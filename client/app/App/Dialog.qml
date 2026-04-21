import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15

Window {
  id: dialog
  width: 1280
  height: 960
  visible: true
  property int heiword: 100
  title: qsTr("Blue bird - Разговаривайте и общайтесь")

  signal settingsSuccess
  signal fileSuccess
  property bool isExiting: true

  //onClosing: {
  //    if (isExiting) {
  //        Qt.quit()
  //    }
  //}

  /*
  ListModel {
    id: messageModel

    function addSentMessage(text, userName) {
      append({
               "text": text,
               "isOutgoing": true,
               "status": 0,
               "userName": userName
             })
    }
  }
  */
  // Имя текущего собеседника
  property string currentChatPartner: ""

  Text {
    text: "PTP MESSENGER          +"
    x: 10
    y: 10
    font.pointSize: 18
  }

  Rectangle {
    x: 0
    y: 50
    height: 1
    width: parent.width
    color: "dimgray"
  }

  Rectangle {
    x: 290
    y: 0
    height: parent.height
    width: 2
    color: "dimgray"
  }

  Rectangle {
    x: 315
    y: 5
    color: "#3A76F0"
    height: 40
    width: 40
    radius: 30
    visible: currentChatPartner !== ""
    Text {
      text: currentChatPartner.substring(0, 2).toUpperCase()
      anchors.centerIn: parent
      font.pixelSize: 15
      color: "white"
    }
  }

  Image {
    x: 290
    y: 50
    height: parent.height - 240
    width: parent.width - 290
    source: "file:../../images/fon2.jpg"
    fillMode: Image.PreserveAspectCrop
  }

  Rectangle {
    id: inputContainer
    color: "gainsboro"
    radius: 5
    width: parent.width - 430
    height: 40
    x: 350
    y: parent.height - 100

    TextField {
      id: teee
      placeholderText: "Text there"
      anchors.fill: parent
      anchors.leftMargin: 10
      anchors.rightMargin: 10
      color: "black"
      font.pixelSize: 16
      background: Rectangle {
        color: "transparent"
      }

      onAccepted: {
        if (teee.text !== "") {
          networkManager.sendMess(1, teee.text)
          messageModel.addSentMessage(teee.text, "UserName")
          var lastIndex = messageModel.count - 1
          if (lastIndex >= 0) {
            messageModel.setProperty(lastIndex, "status", 1)
          }
          teee.text = ""
        }
      }
    }
  }

  Button {
      id: menuButton
      x: parent.width - 40
      y: 10
      width: 30
      height: 30
      flat: true

      contentItem: Text {
          text: "⋮"
          font.pixelSize: 24
          color: "dimgray"
          horizontalAlignment: Text.AlignHCenter
          verticalAlignment: Text.AlignVCenter
      }

      background: Rectangle {
          color: menuButton.hovered ? "#eeeeee" : "transparent"
          radius: 15
      }

      onClicked: optionsMenu.open()
  }

  // выпадающее окно для настройки чата
  Menu {
      id: optionsMenu
      x: menuButton.x - width + menuButton.width
      y: menuButton.y + menuButton.height

      MenuItem {
          text: "Очистить чат"
          contentItem: Text {
              text: parent.text
              color: "red"
              font.pixelSize: 14
              leftPadding: 10
          }

          onTriggered: {
            databaseManager.deleteMessagesBySender("Me")
            messageModel.clear()
          }
      }
  }

  Image {
    x: 310
    y: parent.height - 95
    height: 30
    width: 30
    source: "file:../../images/attach_file.png"
    fillMode: Image.PreserveAspectCrop
    opacity: 0.7

    MouseArea {
      anchors.fill: parent
      onClicked: {
        console.log("Прикрепление файла")
      }
    }
  }

  ListView {
    id: messageList
    width: parent.width - 290
    height: parent.height - 150
    x: 290
    y: 50
    clip: true
    model: messageModel
    spacing: 5

    onCountChanged: {
      positionViewAtEnd()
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
        color: "transparent"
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

    delegate: Item {
      id: delegateRoot
      width: messageList.width
      height: bubble.height + 15

      Rectangle {
        id: bubble
        property bool isMe: model.sender === "Me"

        anchors.right: isMe ? parent.right : undefined
        anchors.left: isMe ? undefined : parent.left
        anchors.rightMargin: 15
        anchors.leftMargin: 15

        width: {
          var textWidth = msgText.implicitWidth
          var maxWidth = delegateRoot.width - 100
          if (textWidth + 40 > maxWidth) {
            return maxWidth
          }
          return Math.max(textWidth + 40, 70)
        }

        height: msgText.implicitHeight + 30

        color: isMe ? "#478CFC" : "lightgray"
        radius: 12

        Text {
          id: msgText
          text: model.text
          color: bubble.isMe ? "white" : "black"
          anchors.centerIn: parent
          font.pointSize: 13
          wrapMode: Text.WordWrap
          width: parent.width - 24
        }

        Text {
          visible: bubble.isMe
          text: {
            if (model.status === 0)
              return "..."
            if (model.status === 1)
              return "R"
            return ""
          }
          font.pixelSize: 11
          color: "white"
          anchors.bottom: parent.bottom
          anchors.right: parent.right
          anchors.rightMargin: 8
          anchors.bottomMargin: 6
          opacity: 0.7
        }
      }
    }
  }

  Button {
    x: parent.width - 50
    y: parent.height - 95
    height: 30
    width: 30
    property var saved_messages: []

    background: Rectangle {
      color: "#478CFC"
      radius: 15

      Text {
        anchors.centerIn: parent
        font.pixelSize: 16
        color: "white"
      }
    }

    onClicked: {
      if (teee.text !== "") {
        networkManager.sendMess(1, teee.text)
        messageModel.addSentMessage(teee.text, "UserName")
        var lastIndex = messageModel.count - 1
        /*
        if (lastIndex >= 0) {
          messageModel.setProperty(lastIndex, "status", 1)
        }*/
        teee.text = ""
      }
      saved_messages.push(teee.text)
    }
  }

  Rectangle {
    color: "gainsboro"
    radius: 20
    width: 250
    height: 40
    x: 20
    y: 70
    TextField {
      placeholderText: "Поиск"
      width: 250
      color: "slategray"
      font.pixelSize: 20
      height: 40
      background: Rectangle {
        color: "gainsboro"
        radius: 20
      }
    }
  }

  Rectangle {
    x: 0
    y: 130
    height: 1
    width: 290
    color: "dimgray"
  }

  Rectangle {
    x: 0
    y: 132
    height: 51
    width: 290
    color: "black"
    radius: 15
  }



  Button {
    x: 0
    y: 133
    height: 49
    width: 289
    background: Rectangle {
      anchors.fill: parent
      color: "lightgray"
      radius: 15
      Text {
        text: "Добавить нового пользователя"
        anchors.centerIn: parent
        font.pixelSize: 15
      }
    }
    onClicked: {
      newUser.visible = true
    }
  }

  Button {
    x: 0
    y: parent.height - 180
    width: 290
    height: 80
    onClicked: {
      isExiting = false;
      fileSuccess()
      isExiting = true;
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
  }

  Button {
    x: 0
    y: parent.height - 100
    width: 290
    height: 80
    onClicked: {
      isExiting = false;
      settingsSuccess()
      isExiting = true;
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
  }

  Text {
    text: "Передача файлов"
    font.pixelSize: 20
    x: 50
    y: parent.height - 155
  }

  Text {
    text: "Настройки"
    font.pixelSize: 20
    x: 50
    y: parent.height - 75
  }

  Image {
    x: 20
    y: parent.height - 150
    height: 20
    width: 20
    source: "file:../../images/swap_horiz.png"
    fillMode: Image.PreserveAspectCrop
  }

  Image {
    x: 20
    y: parent.height - 70
    height: 20
    width: 20
    source: "file:../../images/Settings.png"
    fillMode: Image.PreserveAspectCrop
  }

  Window {
    id: newUser
    visible: false
    height: 520
    width: 560
    color: "white"
    title: "ДОБАВИТЬ ПОЛЬЗОВАТЕЛЯ"
    modality: Qt.ApplicationModal

    Rectangle {
      width: parent.width
      height: 50
      color: "#f0f0f0"
      radius: 5

      Rectangle {
        width: parent.width
        height: 1
        color: "#d0d0d0"
        anchors.bottom: parent.bottom
      }

      Text {
        text: "ДОБАВИТЬ ПОЛЬЗОВАТЕЛЯ"
        anchors.centerIn: parent
        font.pixelSize: 16
        font.weight: Font.Bold
        color: "#333333"
        font.family: "Arial"
      }

      Button {
        width: 30
        height: 30
        anchors.right: parent.right
        anchors.rightMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        background: Rectangle {
          color: "transparent"
          radius: 4
        }
        Text {
          text: "✕"
          anchors.centerIn: parent
          font.pixelSize: 18
          color: "#999999"
        }
        onClicked: {
          newUser.visible = false
          findMe.text = ""
        }
      }
    }

    Rectangle {
      width: 80
      height: 80
      radius: 40
      color: "#e0e0e0"
      anchors.horizontalCenter: parent.horizontalCenter
      y: 80

      Text {
        anchors.centerIn: parent
        font.pixelSize: 45
      }
    }

    Text {
      anchors.horizontalCenter: parent.horizontalCenter
      text: "Введите ID пользователя"
      font.pixelSize: 14
      font.weight: Font.Medium
      color: "#666666"
      y: 185
    }

    Rectangle {
      color: "#f5f5f5"
      height: 50
      width: 380
      anchors.horizontalCenter: parent.horizontalCenter
      y: 215
      radius: 4
      border.width: 1
      border.color: findMe.activeFocus ? "#3b6e9b" : "#d0d0d0"

      Text {
        text: "ID:"
        anchors.verticalCenter: parent.verticalCenter
        x: 15
        font.pixelSize: 14
        color: "#666666"
      }

      TextField {
        id: findMe
        x: 45
        anchors.verticalCenter: parent.verticalCenter
        height: 40
        width: 295
        font.pixelSize: 14
        color: "#333333"
        selectionColor: "#3b6e9b"
        placeholderText: "Введите ID или логин"
        placeholderTextColor: "#999999"
        background: Rectangle {
          color: "transparent"
        }

        Rectangle {
          height: 30
          width: 30
          y: 10
          x: 295
          radius: 4
          color: findMe.text !== "" ? "#3b6e9b" : "#e0e0e0"
          visible: findMe.text !== ""

          Text {
            text: "✕"
            anchors.centerIn: parent
            font.pixelSize: 14
            color: findMe.text !== "" ? "white" : "#999999"
          }

          MouseArea {
            anchors.fill: parent
            onClicked: {
              findMe.text = ""
            }
          }
        }
      }
    }

    Button {
      height: 36
      width: 160
      anchors.horizontalCenter: parent.horizontalCenter
      y: 290
      background: Rectangle {
        color: "#f0f0f0"
        radius: 4
        border.width: 1
        border.color: "#d0d0d0"
      }

      Text {
        text: "ОЧИСТИТЬ"
        font.pixelSize: 13
        font.weight: Font.Medium
        anchors.centerIn: parent
        color: "#666666"
      }

      onClicked: {
        findMe.text = ""
      }
    }

    Rectangle {
      width: parent.width - 80
      height: 1
      color: "#e0e0e0"
      anchors.horizontalCenter: parent.horizontalCenter
      y: 360
    }

    Button {
      y: 390
      height: 44
      width: 280
      anchors.horizontalCenter: parent.horizontalCenter
      background: Rectangle {
        color: "#4c6b2f"
        radius: 4
        opacity: findMe.text !== "" ? 1 : 0.5
      }

      Text {
        text: "ДОБАВИТЬ ПОЛЬЗОВАТЕЛЯ"
        anchors.centerIn: parent
        font.pixelSize: 14
        font.weight: Font.Bold
        color: "white"
      }

      onClicked: {
        if (findMe.text !== "") {
          console.log("Добавлен пользователь:", findMe.text)
          newUser.visible = false
          findMe.text = ""
        }
      }
    }

    Rectangle {
      width: parent.width
      height: 35
      color: "#fafafa"
      anchors.bottom: parent.bottom
      radius: 5

      Text {
        text: "Вы можете добавить друга по ID или никнейму"
        anchors.centerIn: parent
        font.pixelSize: 11
        color: "#999999"
      }
    }
  }
  ListView {
    id: chatList
    x: 0
    y: 185
    width: 289
    height: parent.height - 185 - 180
    clip: true
    model: databaseManager.chatPartners

    delegate: Item {
      width: 289
      height: 70
      Rectangle {
        anchors.fill: parent
        color: currentChatPartner === modelData ? "#eeeeee" : "white"
        border.color: "black"
        border.width: 1

        Rectangle {
          id: av
          x: 10; anchors.verticalCenter: parent.verticalCenter
          width: 40; height: 40; radius: 20
          color: "blue"
          Text {
            anchors.centerIn: parent
            text: modelData ? modelData.charAt(0).toUpperCase() : "?"
            color: "white"
          }
        }

        Text {
          text: modelData
          x: 60
          anchors.verticalCenter: parent.verticalCenter
          font.pixelSize: 18
          color: "black"
        }

        MouseArea {
          anchors.fill: parent
          onClicked: {
            currentChatPartner = modelData
            console.log("Клик по чату: " + modelData)
          }
        }
      }
    }
  }
}
