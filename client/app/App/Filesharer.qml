import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Window {
  id: filasharer
  width: 1280
  height: 960
  visible: true
  title: qsTr("Blue bird - Файлообменник")

  minimumWidth: 900
  minimumHeight: 700

  RowLayout {
    anchors.fill: parent
    spacing: 0

    Rectangle {
      Layout.preferredWidth: 290
      Layout.fillHeight: true
      color: "transparent"

      Rectangle {
        anchors.fill: parent
        color: "transparent"

        Text {
          text: "File sharer"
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

        Image {
          x: 0
          y: parent.height - 320
          height: 80
          width: 290
          source: "file:../../images/gradient_1028_960.png"
          fillMode: Image.PreserveAspectCrop
        }

        Rectangle {
          x: 0
          y: parent.height - 240
          height: 1
          width: 290
          color: "dimgray"
        }

        Text {
          text: "Настройки"
          font.pixelSize: 20
          x: 50
          y: parent.height - 215
        }

        Rectangle {
          x: 0
          y: parent.height - 320
          height: 1
          width: 290
          color: "dimgray"
        }

        Text {
          text: "Передача файлов"
          font.pixelSize: 20
          x: 50
          y: parent.height - 295
        }

        Image {
          x: 20
          y: parent.height - 290
          height: 20
          width: 20
          source: "file:../../images/swap_horiz.png"
          fillMode: Image.PreserveAspectCrop
        }

        Image {
          x: 20
          y: parent.height - 210
          height: 20
          width: 20
          source: "file:../../images/Settings.png"
          fillMode: Image.PreserveAspectCrop
        }
      }
    }

    Rectangle {
      Layout.preferredWidth: 2
      Layout.fillHeight: true
      color: "dimgray"
    }

    Rectangle {
      Layout.fillWidth: true
      Layout.fillHeight: true
      color: "transparent"

      RowLayout {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 20
        spacing: 10

        Rectangle {
          height: 35
          width: 130
          radius: 10
          color: 'blue'
          Text {
            font.pixelSize: 15
            text: 'Все файлы'
            anchors.centerIn: parent
            color: 'white'
          }
        }

        Rectangle {
          height: 35
          width: 110
          radius: 10
          color: '#F5F5F5'
          Text {
            font.pixelSize: 15
            text: 'Загрузки'
            anchors.centerIn: parent
          }
        }

        Rectangle {
          height: 35
          width: 110
          radius: 10
          color: '#F5F5F5'
          Text {
            font.pixelSize: 15
            text: 'Раздачи'
            anchors.centerIn: parent
          }
        }

        Rectangle {
          height: 35
          width: 90
          radius: 10
          color: '#F5F5F5'
          Text {
            font.pixelSize: 15
            text: 'Поиск'
            anchors.centerIn: parent
          }
        }
      }

      Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 20
        anchors.topMargin: 80
        height: 40
        color: "gainsboro"
        radius: 5

        TextField {
          anchors.fill: parent
          placeholderText: "Поиск"
          color: "slategray"
          font.pixelSize: 20
          background: Rectangle {
            color: "gainsboro"
            radius: 5
          }
        }
      }

      Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 20
        anchors.topMargin: 139
        height: 82
        color: "#E5E5E5"
        radius: 5
      }

      Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 20
        anchors.topMargin: 140
        height: 80
        color: "white"
        radius: 5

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
          anchors.right: parent.right
          anchors.rightMargin: 10
          width: parent.width - 60
          radius: 5
        }
      }
    }
  }
}
