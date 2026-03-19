import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Window {
    id:settings
    width: 1280
    height: 960
    title: qsTr("Hello World")
    visible: false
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
                id: loginButton
                width: 300
                height: 40
                anchors.horizontalCenter: parent.horizontalCenter
                y:230

                property bool isLoading: false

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
                onClicked: {
                    if (!loginButton.isLoading) {
                        loginButton.isLoading = true;
                        coreConnector.login(nameInput.text, nameInput2.text);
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

        Connections {
            target: coreConnector

            function onLoginSuccess() {
                loginButton.isLoading = false;
                console.log("Успешный вход!");
            }

            function onLoginFailed(error) {
                loginButton.isLoading = false;
                console.log("Ошибка:", error);
            }
        }







    }
    Window {
        id:settingss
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

    Window {
        id:dialog
        width: 1280
        height: 960
        visible: true
        property int heiword: 100
        title: qsTr("Hello World")
        Text{
            text: "PTP MESSENGER          +"
            x: 10
            y: 10
            font.pointSize: 18
        }
        Rectangle{
            x:0
            y:50
            height: 1
            width: 2000
            color:"dimgray"
        }
        Rectangle{
            x:290
            y:0
            height: 1000
            width: 2
            color:"dimgray"
        }
        Rectangle{
            x: 315
            y: 5
            color: "#3A76F0"
            height:40
            width:40
            radius:30
            Text{
                text:"НН"
                anchors.centerIn: parent
                font.pixelSize: 15
                color: "white"
            }
        }
        Image {
            x:290
            y:50
            height: 670
            width: 1000
            source: "file:../../fon2.jpg"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        Image {
            x:310
            y:745
            height: 30
            width: 30
            source: "file:../../attach_file.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        Rectangle{
            color: "gainsboro"
            radius:5
            width: 850
            height: 40
            x:350
            y:740
            TextField {
                id: teee
                placeholderText: "Text there"  // Текст-подсказка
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
        ListView {
            id: messageList
            width: 600
            height: 500
            x: 350
            y: 200
            clip: true
            model: messageModel

            onCountChanged: {
                positionViewAtEnd()
            }

            delegate: Rectangle {
                width: msgText.width + 20
                height: msgText.height + 20
                // Если исходящее - справа и синее, входящее - слева и серое
                color: model.isOutgoing ? "#478CFC" : "lightgray"
                radius: 5
                // Выравнивание
                anchors.right: model.isOutgoing ? parent.right : undefined
                anchors.left: model.isOutgoing ? undefined : parent.left
                anchors.margins: 10

                Text {
                    id: msgText
                    text: model.text // Роль из C++
                    color: model.isOutgoing ? "white" : "black"
                    anchors.centerIn: parent
                    font.pointSize: 12
                }

                Text {
                    visible: model.isOutgoing // Статус только у исходящих
                    text: {
                        if (model.status === 0) return "..." // Отправка
                        if (model.status === 1) return "+"   // Отправлено
                        if (model.status === 2) return "++"  // Доставлено
                        if (model.status === 3) return "R"   // Прочитано
                        return ""
                    }
                    font.pixelSize: 10
                    color: "white"
                    anchors.bottom: parent.bottom
                    anchors.right: parent.right
                    anchors.rightMargin: 4
                    anchors.bottomMargin: 2
                }
            }
        }

        Button{
            property int buttonY: 100
            x:1230
            y:745
            height: 30
            width: 30
            property var saved_messages: []
            background:  Image {
                height: 30
                width: 30
                source: "file:../../Group 1.png"  // Абсолютный путь к файлу
                fillMode: Image.PreserveAspectCrop  // Как заполнять фон
            }
            onClicked: {
                if (teee.text !== "") {
                    // Вызываем C++ метод. Он сохранит в SQLite и обновит ListView
                    messageModel.addSentMessage(teee.text, "UserName");
                    teee.text = "";
                }


                // Добавляем текст в массив
                saved_messages.push(teee.text)

                // Получаем последний добавленный текст
                let currentText = saved_messages[saved_messages.length - 1]
                let currentY = buttonY
                let xforr = currentText.length
                // Создаем Rectangle с правильными значениями
                let helloText = Qt.createQmlObject(
                    'import QtQuick 2.15;
                    Rectangle {
                        radius: 5
                        x: ' + (1240 - xforr * 11.9) + '
                        y: ' + currentY + '
                        color: "#478CFC"
                        height: 50
                        width: ' + (15+xforr * 11.9) + '
                        Text {
                            color: "white"
                            text: "' + currentText + '"
                            x: 10
                            y: 11
                            font.pointSize: 15
                        }
                    }',
                    dialog,
                    "dynamicText"
                )

                // Увеличиваем Y для следующего элемента
                buttonY += 60
            }
        }
        Rectangle{
            color: "gainsboro"
            radius:20
            width: 250
            height: 40
            x:20
            y:70
            TextField {
                placeholderText: "Поиск"  // Текст-подсказка
                width: 250
                color: "slategray"
                font.pixelSize: 20
                height: 40
                background: Rectangle{
                    color: "gainsboro"
                    radius: 20
                }
            }
        }
        Rectangle{
            x:0
            y:130
            height: 1
            width: 290
            color:"dimgray"
        }
        Rectangle{
            x:0
            y:130
            height: 1
            width: 290
            color:"dimgray"
        }
        Rectangle{
            height:50
            width:50
            x:20
            y:145
            color: "#3A76F0"
            radius:30
            Text{
                anchors.centerIn: parent
                text: "НН"
                font.pixelSize: 20
                color:"white"
            }
        }
        Text{
            text:"Имя пользователя"
            x:90
            y:150
        }
        Text{
            text:"Последнее сообщение"
            x:90
            y:170
        }
        Rectangle{
            x:0
            y:210
            height: 1
            width: 290
            color:"dimgray"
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
        Image {
            x:20
            y:750
            height: 20
            width: 20
            source: "file:../../Settings.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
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
            source: "file:../../swap_horiz.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
    }
    Window {
        width: 1280
        height: 960
        visible: true
        title: qsTr("Hello World")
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
        Image {
            x:0
            y:720
            height: 80
            width: 290
            source: "file:../../gradient_1028_960.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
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
            source: "file:../../swap_horiz.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        Image {
            x:20
            y:750
            height: 20
            width: 20
            source: "file:../../Settings.png"  // Абсолютный путь к файлу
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
                source: "file:../../Group 49.png"  // Абсолютный путь к файлу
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
                    source:sHactive.checked ? "file:../../Vector 102.png":"file:../../Vector 62.png"  // Абсолютный путь к файлу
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
                    source: "file:../../Vector 61.png"  // Абсолютный путь к файлу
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
                source: "file:../../strelochki.PNG"  // Абсолютный путь к файлу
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
    // import QtQuick 2.15
    // import QtQuick.Window 2.15
    // import QtQuick.Controls

    Window {
        width: 1280
        height: 960
        visible: true
        title: qsTr("Hello World")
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
        Image {
            x:0
            y:640
            height: 80
            width: 290
            source: "file:../../gradient_1028_960.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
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
            source: "file:../../swap_horiz.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        Image {
            x:20
            y:750
            height: 20
            width: 20
            source: "file:../../Settings.png"  // Абсолютный путь к файлу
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
                id: teee_copy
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
                source: "file:../../Group 45.png"  // Абсолютный путь к файлу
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

}
