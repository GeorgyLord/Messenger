import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Window {
    id:settings
    width: 1280
    height: 960
    visible: true
    title: qsTr("Blue bird - Настройки")
    signal fileSuccess()
    signal dialogSuccess()
    property bool isExiting: true
    onClosing: {
        if (isExiting) {
            Qt.quit()
        }
    }
    Text{
        text: "SETTINGS          +"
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
                    fileSuccess()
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
    Rectangle{
        x:0
        y:720
        height: 1
        width: 290
        color:"dimgray"
    }
    Text{
        text:"Чат"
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
        text:"Передача файлов"
        font.pixelSize: 20
        x:50
        y:665
    }
    Image {
        x:20
        y:670
        height: 20
        width: 20
        source: "file:../../images/swap_horiz.png"  // Абсолютный путь к файлу
        fillMode: Image.PreserveAspectCrop  // Как заполнять фон
    }
    Image {
        x:20
        y:750
        height: 20
        width: 20
        source: "file:../../images/4644327-200.png"  // Абсолютный путь к файлу
        fillMode: Image.PreserveAspectCrop  // Как заполнять фон
    }
    Rectangle{
        height:237
        width:622
        y: 69
        x: 474
        color:"gray"
        radius:5
    }
    Rectangle{
        height:235
        width:620
        y: 70
        x: 475
        color:"white"
        radius:5
        Image {
            x:10
            y:10
            height: 40
            width: 40
            source: "file:../../images/Group 49.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        Text{
            text:"Приватность"
            font.pixelSize: 15
            x: 60
            y: 10
        }
        Text{
            text:"Настройки приватности и шифрования"
            font.pixelSize: 10
            x: 60
            y: 35
            color:"gray"
        }
        Rectangle{
            x: 13
            y: 58
            height: 83
            width: 593
            color:sHactive.checked ? "#F87171": "#00ca71"
            radius:10
        }
        Rectangle{
            x: 15
            y: 60
            id:sHrect
            height: 80
            width: 589
            color:sHactive.checked ? "#FEE2E2" : "#e5f9ed"
            radius:10
            Image {
                x:13
                y:13
                height: 15
                width: 13
                source:sHactive.checked ? "file:../../images/Vector 102.png":"file:../../images/Vector 62.png"  // Абсолютный путь к файлу
                fillMode: Image.PreserveAspectCrop  // Как заполнять фон
            }
            Text{
                text:sHactive.checked ?"Шифрование отключено": "Шифрование активно"
                font.pixelSize: 15
                x: 36
                y: 10
                color:sHactive.checked ?"#DC2626":"#00ca71"
            }
            Switch{
                id: sHactive
                x: 509
                y: 25
            }
            Text{
                text:sHactive.checked ?"Соединение небезопасно ваши сообщения не защищены.": "Ваши сообщения защищены с помощью RSA + AES шифрования."
                font.pixelSize: 15
                x: 36
                y: 30
                color:sHactive.checked ?"#DC2626":"#00ca71"
            }
            Text{
                text:sHactive.checked ?"":"Только вы и получатель можете их прочитать."
                font.pixelSize: 15
                x: 36
                y: 50
                color:sHactive.checked ?"#DC2626":"#00ca71"
            }
        }


        Rectangle{
            x: 13
            y: 158
            height: 63
            width: 593
            color:"gray"
            radius:10
        }
        Rectangle{
            x: 15
            y: 160
            height: 60
            width: 589
            color:"#f5f5f5"
            radius:10
            Image {
                x:13
                y:20
                height: 15
                width: 13
                source: "file:../../images/Vector 61.png"  // Абсолютный путь к файлу
                fillMode: Image.PreserveAspectCrop  // Как заполнять фон
            }
            Text{
                text:"Ключи безопасности"
                font.pixelSize: 15
                x: 36
                y: 10
                color:"black"
            }
            Text{
                text:"Управление ключами шифрования"
                font.pixelSize: 15
                x: 36
                y: 30
                color:"black"
            }
        }
    }
    Rectangle{
        height:277
        width:622
        y: 329
        x: 474
        color:"gray"
        radius:5
    }
    Rectangle{
        height:275
        width:620
        y: 330
        x: 475
        color:"white"
        radius:5
        Image {
            x:10
            y:10
            height: 40
            width: 40
            source: "file:../../images/strelochki.PNG"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        Text{
            text:"Служба раздачи"
            font.pixelSize: 15
            x: 60
            y: 10
        }
        Text{
            text:"Управление фоновой службой файлообмена"
            font.pixelSize: 10
            x: 60
            y: 35
            color:"gray"
        }

        Rectangle{
            x: 13
            y: 78
            height: 63
            width: 593
            color:"gray"
            radius:10
        }

        Rectangle{
            x: 15
            y: 80
            height: 60
            width: 589
            color:"#f5f5f5"
            radius:10
            Text{
                text:"Автозапуск службы"
                font.pixelSize: 15
                x: 20
                y: 10
                color:"black"
            }
            Text{
                text:"Запускать службу при старте приложения"
                font.pixelSize: 15
                x: 20
                y: 30
                color:"gray"
            }
            Switch{
                x: 509
                y: 15
            }
        }


        Rectangle{
            x: 13
            y: 158
            height: 103
            width: 593
            color:"gray"
            radius:10
        }
        Rectangle{
            x: 15
            y: 160
            height: 100
            width: 589
            color:"#f5f5f5"
            radius:10
            Text{
                text:"Статус службы"
                font.pixelSize: 15
                x: 20
                y: 10
                color:"black"
            }
            Text{
                text:"Служба активна"
                font.pixelSize: 15
                x: 20
                y: 30
                color:"gray"
            }
        }
        Button{
            x:35
            y:220
            width: 180
            height: 30
            background: Rectangle{
                color:"#DC2626"
                radius:5
                Text{
                    text:"Остановить службу"
                    font.pixelSize: 15
                    color:"white"
                    anchors.centerIn: parent
                }
            }
        }

        Button{
            x:235
            y:220
            width: 180
            height: 30
            background: Rectangle{
                color:"#0062FF"
                radius:5
                Text{
                    text:"Перезапустить"
                    font.pixelSize: 15
                    color:"white"
                    anchors.centerIn: parent
                }
            }
        }
    }
}
