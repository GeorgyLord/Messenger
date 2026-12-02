import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Dialogs

Item  {
  id: dialog
  anchors.fill: parent
  property int heiword: 100

  signal settingsSuccess
  signal fileSuccess
  property bool isExiting: true

  // Переменные текущего собеседника
  property string currentChatPartner: ""
  property bool currentPartnerOnline: currentChatPartner !== "" ? databaseManager.getUserOnlineStatus(currentChatPartner) : false
  property string chosenFilePath: ""
  property string chatSearchQuery: ""


  // Timer {
  //     id: messageRefreshTimer
  //     interval: 1000
  //     running: currentChatPartner !== ""
  //     repeat: true
  //     onTriggered: {
  //       messageModel.loadMessagesForContact(currentChatPartner)
  //       console.log("Обновление сообщений для: " + currentChatPartner)
  //     }
  //   }
  MessageDialog {
    id: errorFolderDialog
    title: "Ошибка"
    text: "Не удалось открыть файл или папку. Возможно, путь поврежден или у приложения нет прав доступа."
    buttons: MessageDialog.Ok
  }

  FileDialog {
    id: fileDialog
    title: "Выберите файл"
    fileMode: FileDialog.OpenFile

    onAccepted: {
      console.log("Выбран файл: " + fileDialog.currentFile)
      let rawUrl = fileDialog.selectedFile.toString()
      let cleanPath = ""
      if (Qt.platform.os === "windows") {
          cleanPath = rawUrl.replace(/^file:\/\/\//, "")
      } else {
          cleanPath = rawUrl.replace(/^file:\/\//, "")
      }
      chosenFilePath = decodeURIComponent(cleanPath)
      console.log("chosenFilePath = " + chosenFilePath);
    }
    onRejected: {
      console.log("Диалог закрыт")
    }
  }

  Rectangle {
    anchors.fill: parent
    color: "white"
    z: -1
  }

  Row {
    x: 10
    y: 10
    spacing: 12

    Text {
      text: "PTP MESSENGER"
      font.pointSize: 18
      font.family: "Arial"
      font.weight: Font.Bold
      color: "#333333"
    }

    Rectangle {
      id: connectionIndicator
      width: 12
      height: 12
      radius: 6
      anchors.verticalCenter: parent.verticalCenter

      color: networkManager.getState() ? "#4CAF50" : "#F44336"

      Behavior on color {
        ColorAnimation {
          duration: 300
        }
      }

      ToolTip.visible: statusMouseArea.containsMouse
      ToolTip.text: networkManager.getState() ? "Подключено к серверу" : "Соединение разорвано"

      MouseArea {
       id: statusMouseArea
       anchors.fill: parent
       hoverEnabled: true
      }
    }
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
    id: chatAvatar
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
    Rectangle {
      width: 13
      height: 13
      radius: 7
      color: currentPartnerOnline ? "#4CAF50" : "#9E9E9E"
      border.color: "white"
      border.width: 2
      anchors.right: parent.right
      anchors.top: parent.top
      anchors.rightMargin: -1
      anchors.topMargin: -1
      z: 1
    }
  }

  Text {
    id: chatPartnerName
    text: currentChatPartner
    anchors.left: chatAvatar.right
    anchors.leftMargin: 12
    anchors.verticalCenter: chatAvatar.verticalCenter
    font.pixelSize: 18
    font.weight: Font.Medium
    color: "#333333"
    visible: currentChatPartner !== ""
  }

  Image {
      x:290
      y:50
      height: 670
      width: 1400
      source: "file:images/fon2.jpg"  // Абсолютный путь к файлу
      fillMode: Image.PreserveAspectCrop  // Как заполнять фон
  }

  Row {
    id: inputRow
    visible: currentChatPartner !== ""
    x: 330
    y: parent.height - 60
    spacing: 8

    Rectangle {
      width: 40
      height: 40
      radius: 20
      color: "#e0e0e0"
      visible: chosenFilePath === ""

      Image {
        anchors.centerIn: parent
        width: 24
        height: 24
        source: "file:images/attach_file.png"
        fillMode: Image.PreserveAspectFit
        opacity: 0.7
      }

      MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked: {
          console.log("Прикрепление файла")
          fileDialog.open()
        }
      }
    }

    Rectangle {
      id: filePreview
      height: 40
      width: 180
      color: "#E3F2FD"
      radius: 5
      border.color: "#478CFC"
      border.width: 1
      visible: chosenFilePath !== ""

      Row {
        anchors.fill: parent
        anchors.leftMargin: 10
        anchors.rightMargin: 10
        spacing: 8

        Image {
          width: 20
          height: 20
          anchors.verticalCenter: parent.verticalCenter
          source: "file:images/attach_file.png"
        }

        Text {
          id: fileNameDisplay
          // Извлекаем только имя файла из полного пути
          text: chosenFilePath.split('/').pop()
          width: 110
          elide: Text.ElideRight
          font.pixelSize: 12
          anchors.verticalCenter: parent.verticalCenter
          color: "#333333"
        }

        // КНОПКА УДАЛЕНИЯ ФАЙЛА (Крестик)
        Text {
          text: "✕"
          font.pixelSize: 16
          font.bold: true
          color: "#F44336"
          anchors.verticalCenter: parent.verticalCenter

          MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: {
              chosenFilePath = "" // Сбрасываем путь
              console.log("Файл удален из выбора")
            }
          }
        }
      }
    }

    Rectangle {
      id: inputContainer
      color: "gainsboro"
      radius: 5
      width: chosenFilePath === "" ? (parent.parent.width - 430 - 48) : (parent.parent.width - 430 - 188 - 8)
      height: 40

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
          // ОТПРАВКА СООБЩЕНИЦ ПРИ НАЖАТИИ ENTER

          // if (teee.text !== "" && currentChatPartner !== "") {
          //   networkManager.sendMess(currentChatPartner, teee.text)
          //   messageModel.addSentMessage(teee.text, currentChatPartner)
          //   teee.text = ""
          // }
        }
      }
    }

    Rectangle {
      width: 40
      height: 40
      radius: 20
      color: "#478CFC"
      Image {
          anchors.fill: parent
          source: "file:images/Group 1.png"  // Абсолютный путь к файлу
          fillMode: Image.PreserveAspectCrop  // Как заполнять фон
      }
      Text {
        anchors.centerIn: parent
        //source:
        font.pixelSize: 20
        color: "white"
      }

      MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        // onClicked: {
        //   if (teee.text !== "") {
        //     networkManager.sendMess(1, teee.text)
        //     messageModel.addSentMessage(teee.text, "UserName")
        //     teee.text = ""
        //   }
        // }
        onClicked: {
          if (currentChatPartner !== "" && teee.text !== ""){
            var partnerId = databaseManager.getUserIdByUsername(currentChatPartner)

            var currentTime = Math.floor(Date.now() / 1000)
            var myName = Session.username
            var partnerName = currentChatPartner
            var chatId = databaseManager.getChatId(myName, partnerName)

            if (chosenFilePath !== ""){
              //var fileNameOnly = chosenFilePath.split('/').pop();
              var fileSize = databaseManager.getFileSize(chosenFilePath)
              console.log("Отпрвка файла (кому):", currentChatPartner, partnerId, chosenFilePath)
              databaseManager.qsaveMessage(-1, chatId, teee.text, myName, partnerName, 0, currentTime, 1, chosenFilePath)
              fileManager.startTrackFile(-1, chosenFilePath, fileSize, 0)
              networkManager.sendMessFile(partnerId, teee.text, chosenFilePath);
            }
            else{
              console.log("Отпрвка сообщения (кому):", currentChatPartner, partnerId)
              databaseManager.qsaveMessage(-1, chatId, teee.text, myName, partnerName, 0, currentTime)
              networkManager.sendMess(partnerId, teee.text)
            }
            messageModel.loadMessagesForContact(currentChatPartner)
            teee.text = ""
            chosenFilePath = ""
          }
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
    visible: currentChatPartner !== ""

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
        databaseManager.deleteMessagesBySender(currentChatPartner)
        messageModel.clear()
      }
    }
    MenuItem {
      text: "Удалить чат"
      contentItem: Text {
        text: parent.text
        color: "red"
        font.pixelSize: 14
        leftPadding: 10
      }

      onTriggered: {
        if (currentChatPartner !== "") {
            databaseManager.deleteChat(currentChatPartner)
            messageModel.clear()
            currentChatPartner = ""

            console.log("Чат полностью удален")
        }
      }
    }
  }

  ListView {
    id: messageList
    visible: currentChatPartner !== ""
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

    delegate: Item {
      id: delegateRoot
      width: messageList.width
      height: bubble.height + 15

      Rectangle {
        id: bubble
        property bool isMe: model.sender === Session.username

        anchors.right: isMe ? parent.right : undefined
        anchors.left: isMe ? undefined : parent.left
        anchors.rightMargin: 15
        anchors.leftMargin: 15

        width: model.isFile ? 280 : Math.min(msgText.implicitWidth + 40, delegateRoot.width - 100)
        height: contentColumn.implicitHeight + 20

        color: isMe ? "#478CFC" : "#E0E0E0"
        radius: 12

        Column {
          id: contentColumn
          anchors.fill: parent
          anchors.margins: 10
          spacing: 8

          Row {
            id: fileBlock
            visible: model.isFile
            width: parent.width
            spacing: 10

            Rectangle {
              width: 36
              height: 36
              radius: 6
              color: "white"
              Image {
                anchors.centerIn: parent
                width: 20
                height: 20
                source: "file:images/attach_file.png"
                fillMode: Image.PreserveAspectFit
              }
            }

            Column {
              width: parent.width - 50
              Text {
                text: "Файл"
                font.pixelSize: 10
                color: bubble.isMe ? "#D1D1D1" : "#666666"
              }
              Text {
                text: model.filePath.split('/').pop()
                color: bubble.isMe ? "white" : "black"
                font.weight: Font.Bold
                font.pixelSize: 12
                elide: Text.ElideMiddle
                width: parent.width
              }
            }
          }

          Text {
            id: msgText
            text: model.text
            color: bubble.isMe ? "white" : "black"
            font.pointSize: 11
            wrapMode: Text.WordWrap
            width: parent.width
          }
        }

        Text {
          text: {
            var str = ""
            if (bubble.isMe) {
               str += (model.status === 0 ? "..." : "✓ ")
            }
            return str
          }
          font.pixelSize: 9
          color: bubble.isMe ? "white" : "gray"
          anchors.bottom: parent.bottom
          anchors.right: parent.right
          anchors.rightMargin: 8
          anchors.bottomMargin: 4
          opacity: 0.7
        }

        MouseArea {
          anchors.fill: parent
          enabled: model.isFile
          cursorShape: Qt.PointingHandCursor
          onClicked: {
            console.log("Открываем файл: " + networkManager.getDownloadFolder())
            // var temp = model.filePath.split('/').pop();
            // var success = databaseManager.openFolderAndSelectFile(networkManager.getDownloadFolder()+"/"+temp)
            // var success2 = databaseManager.openFolderAndSelectFile(model.filePath)

            // if (!(success || success2)) {
            //   console.log("Ошибка: не удалось открыть проводник")
            //   errorFolderDialog.open()
            // }
            var fileName = model.filePath.split('/').pop();
            var success = false;

            if (bubble.isMe) {
                console.log("Я отправитель, открываю оригинал: " + model.filePath);
                success = databaseManager.openFolderAndSelectFile(model.filePath);
            }
            else {
              var downloadPath = networkManager.getDownloadFolder() + "/" + fileName;
              console.log("Я получатель, открываю из загрузок: " + downloadPath);
              success = databaseManager.openFolderAndSelectFile(downloadPath);
            }
            if (!success) {
              console.log("Ошибка: файл не найден или доступ запрещен.");
              errorFolderDialog.open();
            }
          }
        }
      }
    }
  }

  TextField {
    id: chatSearchField
    x: 20
    y: 70
    placeholderText: "Поиск"
    width: 250
    color: "slategray"
    font.pixelSize: 20
    height: 40
    text: chatSearchQuery
    onTextChanged: chatSearchQuery = text

    background: Rectangle {
      color: "gainsboro";
      radius: 20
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
      anchors.fill: parent;
      color: "lightgray";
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
    x:0
    y:640
    width: 290
    height: 80
    anchors.bottom: parent.bottom
    anchors.bottomMargin: 80
    z: 2
    Image {
      source: "file:images/button_second.jpg"
      anchors.fill: parent
    }
    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        onClicked:{
            isExiting = false
            fileSuccess()
            isExiting = true
        }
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
      anchors.verticalCenter: parent.verticalCenter
      x:50
    }
    Image {
      x: 20
      anchors.verticalCenter: parent.verticalCenter
      height: 20
      width: 20
      source: "file:images/swap_horiz.png"
      fillMode: Image.PreserveAspectCrop
    }
  }





  Button{
      x:0
      y:720
      width:290
      height:80
      anchors.bottom: parent.bottom
      anchors.bottomMargin: 0
      Image {
        anchors.fill: parent
        source: "file:images/button_first.jpg"
      }
      MouseArea {
          anchors.fill: parent
          hoverEnabled: true
          cursorShape: Qt.PointingHandCursor
          onClicked:{
              isExiting=false
              settingsSuccess()
              isExiting=true
          }
      }
      Rectangle{
          x:0
          y:0
          height: 1
          width: 290
          color:"dimgray"
      }
      Rectangle{
          x:0
          y:79
          height: 1
          width: 290
          color:"dimgray"
      }
      Text {
        text: "Настройки"
        font.pixelSize: 20
        anchors.verticalCenter: parent.verticalCenter
        x:50
      }
      Image {
        x: 20
        anchors.verticalCenter: parent.verticalCenter
        height: 20
        width: 20
        source: "file:images/Settings.png"
        fillMode: Image.PreserveAspectCrop
        z: 2
      }
  }



  Window {
    id: newUser
    visible: false
    height: 550
    width: 450
    color: "white"
    title: "ДОБАВИТЬ ПОЛЬЗОВАТЕЛЯ"
    modality: Qt.ApplicationModal
    minimumWidth: 400
    minimumHeight: 500

    Rectangle {
      id: modalHeader
      width: parent.width
      height: 50
      color: "#f0f0f0"
      radius: 5
      z:2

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
    }



    Text {
      anchors.horizontalCenter: parent.horizontalCenter
      text: "Введите ID пользователя"
      font.pixelSize: 14
      font.weight: Font.Medium
      color: "#666666"
      y: 88
    }

    Rectangle {
      color: "#f5f5f5"
      height: 50
      width: 380
      anchors.horizontalCenter: parent.horizontalCenter
      y: 120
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
          y: 5
          x: 292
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

    ListModel {
          id: searchResultsModel
       }
       Connections {
         target: networkManager
         function onFindUserResponse(uides) {
             searchResultsModel.clear()
             for (var i = 0; i < uides.length; i++) {
                 searchResultsModel.append({ "userId": uides[i].toString() })
             }
             console.log("Результаты поиска обновлены (только ID), найдено: " + uides.length)
         }
         function onFindUserListReceived(users) {
           console.log("Получен список пользователей с полными данными")
           console.log("Количество пользователей: " + users.length)

           searchResultsModel.clear()

           if (!users || users.length === 0) {
               console.log("Список пользователей пуст")
               return
           }

           for (var i = 0; i < users.length; i++) {
               var user = users[i]
               // console.log("Пользователь " + i + ": ID=" + user.uid +
               //            ", Имя=" + user.username +
               //            ", Описание=" + user.description)
               searchResultsModel.append({
                   "userId": user.uid.toString(),
                   "username": user.username,
                   "description": user.description,
                   "displayText": user.username + " (ID: " + user.uid + ")"
               })
           }

           console.log("Результаты поиска обновлены, добавлено записей: " + searchResultsModel.count)
          }
       }

       ListView {
           id: resultsList
           x: 40
           y: 210
           width: 480
           height: 150
           anchors.left: parent.left
           anchors.right: parent.right
           anchors.margins: 20
           clip: true
           model: searchResultsModel

           delegate: Rectangle {
               width: parent.width
               height: 70
               color: "#f9f9f9"
               border.color: "#eeeeee"
               radius: 4

               Rectangle {
                   id: userAvatar
                   x: 10
                   y: 10
                   width: 40
                   height: 40
                   radius: 20
                   color: "#3b6e9b"

                   Text {
                       anchors.centerIn: parent
                       text: model.username ? model.username.charAt(0).toUpperCase() : "?"
                       color: "white"
                       font.bold: true
                   }
               }

               Text {
                   text: model.username || "Пользователь"
                   anchors.left: userAvatar.right
                   anchors.leftMargin: 12
                   anchors.top: parent.top
                   anchors.topMargin: 12
                   font.pixelSize: 16
                   font.weight: Font.Bold
                   color: "#333333"
               }
               Text {
                   text: "ID: " + (model.userId || "?")
                   anchors.left: userAvatar.right
                   anchors.leftMargin: 12
                   anchors.top: parent.top
                   anchors.topMargin: 35
                   font.pixelSize: 11
                   color: "#666666"
               }

               Text {
                   text: model.description || ""
                   anchors.left: userAvatar.right
                   anchors.leftMargin: 12
                   anchors.top: parent.top
                   anchors.topMargin: 52
                   font.pixelSize: 10
                   color: "#999999"
                   width: parent.width - 120
                   elide: Text.ElideRight
                   visible: model.description && model.description !== ""
               }

               Button {
                   text: "ДОБАВИТЬ"
                   anchors.right: parent.right
                   anchors.rightMargin: 10
                   anchors.verticalCenter: parent.verticalCenter
                   width: 90
                   height: 32

                   contentItem: Text {
                       text: parent.text
                       color: "white"
                       horizontalAlignment: Text.AlignHCenter
                       verticalAlignment: Text.AlignVCenter
                       font.pixelSize: 12
                       font.weight: Font.Bold
                   }

                   background: Rectangle {
                       color: "#4c6b2f"
                       radius: 4

                       Rectangle {
                           anchors.fill: parent
                           color: parent.parent.hovered ? "#5d7f3a" : "transparent"
                           radius: 4
                       }
                   }

                   onClicked: {
                     console.log("Добавление пользователя: " + model.username + " (ID: " + model.userId + ")")
                     databaseManager.qaddUser(model.userId, model.username, "", 0, 0);
                     databaseManager.qcreateChat(model.username)
                     newUser.visible = false
                     searchResultsModel.clear()
                     findMe.text = ""
                     databaseManager.updatePartners()
                   }
               }
           }
       }

    Button {
      y: 390
      height: 44
      width: 280
      anchors.horizontalCenter: parent.horizontalCenter
      background: Rectangle {
        color: "#4c6b2f";
        radius: 4;
        opacity: findMe.text !== "" ? 1 : 0.5
      }

      Text {
        text: "НАЙТИ ПОЛЬЗОВАТЕЛЯ"
        anchors.centerIn: parent
        font.pixelSize: 14
        font.weight: Font.Bold
        color: "white"
      }

      onClicked: {
        if (findMe.text !== "") {
          console.log("[Dialog.qml] Поиск пользователя");
          searchResultsModel.clear()
          networkManager.sendFindUser(findMe.text);
          // newUser.visible = false
          // findMe.text = ""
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
      height: chatSearchQuery === "" || modelData.toLowerCase().indexOf(chatSearchQuery.toLowerCase()) !== -1 ? 70 : 0
      visible: height > 0

      property bool isOnline: databaseManager.getUserOnlineStatus(modelData)

      Connections {
        target: databaseManager
        function onUserStatusChanged(username, online) {
            if (username === modelData) {
                isOnline = online
            }
        }
      }

      Rectangle {
        anchors.fill: parent
        color: currentChatPartner === modelData ? "#eeeeee" : "white"
        border.color: "black"
        border.width: 1

        Rectangle {
          id: av
          x: 10
          anchors.verticalCenter: parent.verticalCenter
          width: 40
          height: 40
          radius: 20
          color: "blue"
          Text {
            anchors.centerIn: parent
            text: modelData ? modelData.charAt(0).toUpperCase() : "?"
            color: "white"
            font.pixelSize: 20
            font.weight: 500
          }
          Rectangle {
            width: 12
            height: 12
            radius: 6
            color: isOnline ? "#4CAF50" : "#9E9E9E"
            border.color: "white"
            border.width: 2
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.rightMargin: -1
            anchors.topMargin: -1
          }
        }

        Text {
          text: modelData
          x: 60
          anchors.verticalCenter: parent.verticalCenter
          font.pixelSize: 18
          color: "black"
        }
        // Text {
        //   text: isOnline ? "В сети" : "Не в сети"
        //   x: 60
        //   anchors.verticalCenter: parent.verticalCenter
        //   anchors.verticalCenterOffset: 10
        //   font.pixelSize: 11
        //   color: isOnline ? "#4CAF50" : "#9E9E9E"
        // }

        MouseArea {
          anchors.fill: parent
          onClicked: {
            currentChatPartner = modelData
            messageModel.loadMessagesForContact(modelData)
            console.log("Клик по чату: " + modelData)
            console.log(currentChatPartner)
            chosenFilePath = ""
          }
        }
      }
    }
  }
  Connections {
      target: databaseManager

      function onUserStatusChanged(username, online) {
        if (username === currentChatPartner) {
          currentPartnerOnline = online
        }
      }

      function onChatPartnersChanged() {
          console.log("Список чатов обновился в базе данных!")
          // if (currentChatPartner === "" && databaseManager.chatPartners.length > 0) {
          //     currentChatPartner = databaseManager.chatPartners[0]
          //     messageModel.loadMessagesForContact(currentChatPartner)
          // }
      }
  }
}
