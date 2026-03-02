import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")
    Window {
        id:login
        width: 640*2
        height: 480*2
        visible: true
        title: qsTr("Hello World")
        Rectangle{
            width: 355
            height: 305
            anchors.centerIn: parent
            color: "gray"
            radius:5
        }
        Image {
            anchors.fill: parent
            source: "file:../../gradient_1440_1024.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }



        Rectangle{
            width: 350
            height: 300
            anchors.centerIn: parent
            color: "whitesmoke"
            radius:5
            Text{
                text:"Войти как"
                font.pixelSize: 30
                anchors.horizontalCenter: parent.horizontalCenter
                y: 20
            }
            Button{
                width: 300
                height: 40
                anchors.horizontalCenter: parent.horizontalCenter
                y:230
                background:  Rectangle{
                    color: "blue"
                    radius:5
                    Text{
                        color:"white"
                        text:"Войти"
                        anchors.centerIn: parent
                        font.pixelSize: 20
                    }
                }
            }
            Rectangle{
                color: "gainsboro"
                radius:5
                width: 300
                height: 40
                anchors.horizontalCenter: parent.horizontalCenter
                y:165
                TextField {
                    id: nameInput2
                    placeholderText: "Пароль"  // Текст-подсказка
                    width: 300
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
                color: "gainsboro"
                radius:5
                width: 300
                height: 40
                anchors.horizontalCenter: parent.horizontalCenter
                y:100
                TextField {
                    id: nameInput
                    placeholderText: "Логин"  // Текст-подсказка
                    width: 300
                    color: "slategray"
                    font.pixelSize: 20
                    height: 40
                    background: Rectangle{
                        color: "gainsboro"
                        radius: 5
                    }
                }
            }
            Image {
                source: "file:../../bird(1).png"
                width: 150
                height:150
                x:-50
                y:-80
                fillMode: Image.PreserveAspectCrop  // Как заполнять фон
            }
        }









    }
    Window {
        id:settings
        width: 1280
        height: 960
        visible: true
        title: qsTr("Hello World")

        Image {
            anchors.fill: parent
            source: "file:../../gradient_1028_960.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }

        Rectangle{
            width: 50
            height: 50
            x:0
            y:0
            Image {
                anchors.fill: parent
                source: "file:../../Buttonexit.png"  // Абсолютный путь к файлу
                fillMode: Image.PreserveAspectCrop
            }
        }

        Rectangle{
            x:0
            y:50
            height: 1
            width: 2000
            color:"dimgray"
        }
        Rectangle{
            x:200
            y:50
            height: 1000
            width: 2
            color:"dimgray"
        }
        Text{
            text:"Файлы"
            color:"black"
            font.pointSize: 13
            x: 40
            y: 70
        }
        Text{
            text:"Шифрование"
            color:"black"
            font.pointSize: 13
            x: 40
            y: 100
        }
        Text{
            text:"Соединение"
            color:"black"
            font.pointSize: 13
            x: 40
            y: 130
        }
        Text{
            text:"Дополнительно"
            color:"black"
            font.pointSize: 13
            x: 40
            y: 160
        }
        Text{
            text:"Файлы"
            color:"black"
            font.pointSize: 30
            x: 240
            y: 60
        }

        Text{
            text:"text there"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 130
        }
        Text{
            text:"text there"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 150
        }
        Text{
            text:"text there"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 170
        }
        Text{
            text:"text there"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 190
        }
        Text{
            text:"text there"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 210
        }


        Text{
            text:"Цвета приложения, кастомизация кнопок (можно заменять картинки кнопок)"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 270
        }
        Text{
            text:"Отправка сообщений с задержкой"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 290
        }
        Text{
            text:"Безопасность с email"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 310
        }
        Text{
            text:"Возможность перессылать любые файлы"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 330
        }
        Text{
            text:"Использовать только Wi-fi"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 350
        }
        Text{
            text:"Автопереводчик"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 370
        }
        Text{
            text:"Стикеры"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 390
        }
        Text{
            text:"Редактирование профиля"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 410
        }
        Text{
            text:"Папка сохранения данных"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 430
        }
        Text{
            text:"Удаление аккаунта"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 450
        }
        Text{
            text:"Выгрузка данных (для бэкап)"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 470
        }
        Text{
            text:"Запрет делать print-screen"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 490
        }
        Text{
            text:"Обмен сообщениями"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 510
        }
        Text{
            text:"Уведомления"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 530
        }
        Text{
            text:"Удаление аккаунта через какое-то время"
            color:"black"
            font.pointSize: 13
            x: 240
            y: 550
        }

    }

}
