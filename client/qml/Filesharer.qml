import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls
import QtQuick.Dialogs

Item {
  id: filasharer
  anchors.fill: parent
  property int colorstate: 0
  signal dialogSuccess
  signal settingsSuccess

  //property bool isExiting: true

  // ВЫБОР ПАПКИ РАЗДАЧИ ФАЙЛОВ
  FolderDialog {
    id: folderDialog
    title: "Выберите папку"
    onAccepted: {
      console.log("Выбрана папка: " + folderDialog.currentFolder)
      //pathText.text = folderDialog.currentFolder
      fileManager.setWorkDir(folderDialog.currentFolder);
      successFolderDialog.open();
    }
    onRejected: {
      console.log("Выбор отменен")
    }
  }
  FileDialog {
      id: moveFileDialog
      title: "Выберите куда переместить файл"
      fileMode: FileDialog.SaveFile
      property string sourcePath: ""
      onAccepted: {
          console.log("Перемещение из " + sourcePath + " в " + selectedFile)
      }
  }

  Dialog {
    id: errorDialog
    title: "Ошибка"
    anchors.centerIn: parent
    standardButtons: Dialog.Ok
    property alias text: errorLabel.text
    contentItem: Text {
      id: errorLabel
      text: ""
      wrapMode: Text.WordWrap
    }
  }

  Dialog {
    id: successFolderDialog
    title: "Успешно"
    anchors.centerIn: parent
    width: 300
    modal: true
    focus: true

    standardButtons: Dialog.Ok

    contentItem: Column {
      spacing: 15
      topPadding: 10
      bottomPadding: 10

      Text {
          text: "Папка раздачи успешно выбрана"
          font.pixelSize: 14
          horizontalAlignment: Text.AlignHCenter
          width: parent.width
          wrapMode: Text.WordWrap
      }
    }
  }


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
          // isExiting = false
          dialogSuccess()
          // isExiting = true
        }
      }

      Image {
        source: "file:images/button_second.jpg"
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
        source: "file:images/4644327-200.png"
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
          // isExiting = false
          settingsSuccess()
          // isExiting = true
        }
      }

      Image {
        source: "file:images/button_first.jpg"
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
        source: "file:images/Settings.png"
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
         color: colorstate === 0 ? "#3A76F0" : "gainsboro"
        }
       Text {
         text: "Все файлы"
         font.pixelSize: 15
         color: colorstate === 0 ? "#FFFFFF" : "#000000"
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
         color: colorstate === 1 ? "#3A76F0" : "gainsboro"
         Text {
           text: "Загрузки"
           font.pixelSize: 15
           anchors.centerIn: parent
           color: colorstate === 1 ? "#FFFFFF" : "#000000"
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
          color: colorstate === 2 ? "#3A76F0" : "gainsboro"
          Text {
            text: "Раздачи"
            font.pixelSize: 15
            anchors.centerIn: parent
            color: colorstate === 2 ? "#FFFFFF" : "#000000"
          }
        }
      }
      /*
      Button{
        width: 90
        height: 35
        onClicked:{
          colorstate = 3
        }
        background: Rectangle {
          radius: 10
          color: colorstate === 3 ? "#3A76F0" : "gainsboro"
          Text {
            text: "Поиск"
            font.pixelSize: 15
            anchors.centerIn: parent
            color: colorstate === 3 ? "#FFFFFF" : "#000000"
          }
        }
      }
      */
      Button {
        width: 150
        height: 35
        onClicked: {
          console.log("Добавить папку")
          folderDialog.open()
        }
        background: Rectangle {
          radius: 10
          color: "#3A76F0"
        }
        Text {
          text: "Добавить папку"
          font.pixelSize: 15
          color: "white"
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

    ListView {
      id: filesListView
      anchors.top: searchBarBg.bottom
      anchors.topMargin: 20
      anchors.left: parent.left
      anchors.right: parent.right
      anchors.bottom: parent.bottom
      anchors.margins: 20
      clip: true
      model: fileManager.files
      spacing: 15

      delegate: Rectangle {
          color: "white"
          radius: 10
          border.color: "#E0E0E0"
          border.width: 1

          visible: {
            if (colorstate === 0) {
              return true;
            }
            if (colorstate === 1) {
              return modelData.isDownload === true;
            }
            if (colorstate === 2) {
              return modelData.isDownload === false;
            }
            return true;
          }
          height: visible ? 90 : 0
          width: visible ? filesListView.width : 0
          clip: true


        Row {
          anchors.fill: parent
          anchors.margins: 15
          spacing: 15

          Image {
              width: 32
              height: 32
              source: "file:images/icon_of_file.svg"
              fillMode: Image.PreserveAspectFit
              opacity: 0.5
              anchors.verticalCenter: parent.verticalCenter
          }

          Column {
            width: parent.width - 80
            spacing: 6
            anchors.verticalCenter: parent.verticalCenter

            Text {
              text: modelData.fileName
              font.pixelSize: 15
              font.weight: Font.Medium
              color: "#333333"
              elide: Text.ElideRight
              width: parent.width
            }

            Text {
              text: "Всего: " + modelData.fileSize
              font.pixelSize: 11
              color: "#888888"
            }

            Rectangle {
              width: parent.width
              height: 4
              color: "#F0F0F0"
              radius: 2
              Rectangle {
                width: parent.width * modelData.progress
                height: parent.height
                radius: 2
                color: modelData.isDownload ? "#3A76F0" : "#4CAF50"
              }
            }

            // динамическая строка % загрузки
            Row {
              spacing: 12
              Text {
                text: modelData.status
                font.pixelSize: 10
                color: modelData.isDownload ? "#3A76F0" : "#4CAF50"
              }
              Text {
                text: Math.floor(modelData.progress * 100) + "%"
                font.pixelSize: 10
                color: "#666666"
              }
              Text {
                text: modelData.speed
                font.pixelSize: 10
                color: "#666666"
              }
            }
          }

          Button {
            id: optionsButton
            width: 30
            height: 30
            anchors.verticalCenter: parent.verticalCenter
            flat: true

            background: Rectangle {
                color: optionsButton.hovered ? "#F0F0F0" : "transparent"
                radius: 15
            }

            contentItem: Text {
                text: "⋮"
                font.pixelSize: 22
                color: "dimgray"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            onClicked: fileMenu.open()

            Menu {
              id: fileMenu
              y: optionsButton.height

              MenuItem {
                text: "Показать в папке"
                onTriggered: {
                  if (modelData.localPath !== "") {
                    var success = databaseManager.openFolderAndSelectFile(modelData.localPath)

                    if (!success) {
                        errorDialog.text = "Файл не найден по указанному пути или был удален."
                        errorDialog.open()
                    }
                    console.log("Открываем папку: " + modelData.localPath)
                    // console.log("Открываем папку: " + finalUrl)
                  } else {
                      console.log("Путь к файлу еще не определен (загрузка)")
                  }
                }
              }

              MenuItem {
                text: "Удалить"
                onTriggered: {
                  fileManager.removeFile(index)
                }
              }
            }
          }
        }
      }
    }
  }
}
