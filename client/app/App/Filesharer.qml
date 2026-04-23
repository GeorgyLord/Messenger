import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Window {
    id:filasharer
    width: 1280
    height: 960
    visible: true
    title: qsTr("Blue bird - Файлообменник")
    signal dialogSuccess()
    signal settingsSuccess()

    property bool isExiting: true

    onClosing: {
        if (isExiting) {
            Qt.quit()
        }
    }

    Text{
        text: "File sharer"
        x: 10
        y: 10
        font.pointSize: 18
    }

    Rectangle{
        x:0
        y:50
        height: 1
        width: 290
        color:"dimgray"
    }
    Rectangle{
        x:290
        y:0
        height: 1000
        width: 2
        color:"dimgray"
    }
    Button{
            x:0
            y:640
            width:290
            height:80

            MouseArea {
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked:{
                    isExiting = false;
                    dialogSuccess()
                    isExiting = true;
                }
            }
            Image {
                source: "file:../../images/gradient_1440_1024.png"
                anchors.fill: parent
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
        }
    Button{
        x:0
        y:720
        width:290
        height:80

        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            onClicked:{
                isExiting = false;
                settingsSuccess()
                isExiting = true;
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
    }
    Rectangle{
        x:0
        y:720
        height: 1
        width: 290
        color:"dimgray"
    }
    Text{
        text:"Настройки"
        font.pixelSize: 20
        x:50
        y:745
    }

    Rectangle{
        x:0
        y:640
        height: 1
        width: 290
        color:"dimgray"
    }
    Text{
        text:"Чат"
        font.pixelSize: 20
        x:50
        y:665
    }
    Image {
        x:20
        y:670
        height: 20
        width: 20
        source: "file:../../images/4644327-200.png"  // Абсолютный путь к файлу
        fillMode: Image.PreserveAspectCrop  // Как заполнять фон
    }
    Image {
        x:20
        y:750
        height: 20
        width: 20
        source: "file:../../images/Settings.png"  // Абсолютный путь к файлу
        fillMode: Image.PreserveAspectCrop  // Как заполнять фон
    }
    Rectangle{
        x:320
        y:20
        height:35
        width:130
        radius: 10
        color:'blue'
        Text{
            font.pixelSize: 15
            text:'Все файлы'
            anchors.centerIn: parent
            color:'white'
        }
    }
    Rectangle{
        x:480
        y:20
        height:35
        width:110
        radius: 10
        color:'#F5F5F5'
        Text{
            font.pixelSize: 15
            text:'Загрузки'
            anchors.centerIn: parent
        }
    }
    Rectangle{
        x:620
        y:20
        height:35
        width:110
        radius: 10
        color:'#F5F5F5'
        Text{
            font.pixelSize: 15
            text:'Раздачи'
            anchors.centerIn: parent
        }
    }
    Rectangle{
        x:760
        y:20
        height:35
        width:90
        radius: 10
        color:'#F5F5F5'
        Text{
            font.pixelSize: 15
            text:'Поиск'
            anchors.centerIn: parent
        }
    }
    Rectangle{
        color: "gainsboro"
        radius:5
        width: 850
        height: 40
        x:310
        y:80
        TextField {
            placeholderText: "Поиск"  // Текст-подсказка
            width: 850
            color: "slategray"
            font.pixelSize: 20
            height: 40
            background: Rectangle{
                color: "gainsboro"
                radius: 5
            }
        }
    }
    Rectangle{
        color: "#E5E5E5"
        radius:5
        width: 852
        height: 82
        x:309
        y:139
    }
    Rectangle{
        color: "white"
        radius:5
        width: 850
        height: 80
        x:310
        y:140
        Image {
            x:5
            y:5
            height: 40
            width: 40
            source: "file:../../images/Group 45.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        Text{
            text:"Название файла"
            x:50
            y:10
            font.pixelSize: 15
        }
        Text{
            text:"2,5 Мб"
            x:50
            y:30
            font.pixelSize: 10
        }
        Rectangle{
            x:50
            y:50
            color:"#00C853"
            height:5
            width:780
            radius:5
        }
    }
}
