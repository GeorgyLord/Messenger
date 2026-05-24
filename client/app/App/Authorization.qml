import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Item {
    anchors.fill: parent
    signal loginSuccess()
    signal dialogSuccess()
    property bool isExiting: true

    Connections {
       target: networkManager
       function onRegisterResponse(message) {
           if (message === "Created") {
               console.log("Регистрация прошла успешно!");
               showLoginPage();
               // dialogSuccess();
           } else {
               errorText.text = "Ошибка: " + message;
           }
       }
       function onErrorResponse(code, message) {
           errorText.text = "Ошибка сервера (" + code + "): " + message;
       }
    }
    // Text {
    //     id: errorText
    //     anchors.horizontalCenter: parent.horizontalCenter
    //     y: 310
    //     color: "red"
    //     font.pixelSize: 14
    //     text: ""
    // }
    Image {
        anchors.fill: parent
        source: "file:images/gradient_1440_1024.png"  // Абсолютный путь к файлу
        fillMode: Image.PreserveAspectCrop  // Как заполнять фон
    }
    Rectangle{
        width: 352
        height: 397
        anchors.centerIn: parent
        color: "gray"
        radius:5
    }
    Rectangle{
        width: 350
        height: 395
        anchors.centerIn: parent
        color: "whitesmoke"
        radius:5
        Text{
            text:"Регистрация"
            font.pixelSize: 30
            anchors.horizontalCenter: parent.horizontalCenter
            y: 20
        }
        Text {
            id: errorText
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 120
            color: "red"
            font.pixelSize: 14
            font.bold: true
            text: ""
        }
        Button{
            hoverEnabled: false
            height: 20
            width: 300
            // anchors.horizontalCenter: parent.horizontalCenter
            anchors.centerIn: parent
            anchors.verticalCenterOffset: 160
            onClicked: {
                showLoginPage();
                // loginSuccess()
            }
            y:370
            background: Rectangle{
                color:"whitesmoke"
                Text{
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: "Назад"
                    font.pointSize: 10
                    color:"gray"
                }
            }
        }
    }

    Button{
        width: 300
        height: 40
        // anchors.horizontalCenter: parent.horizontalCenter
        anchors.centerIn: parent
        anchors.verticalCenterOffset: 110
        y:570
        background:  Rectangle{
            color: "blue"
            radius:5
            Text{
                color:"white"
                text:"Зарегистрироваться"
                anchors.centerIn: parent
                font.pixelSize: 20
            }
        }
        onClicked: {
            console.log("Нажата кнопка регистрации");
            errorText.text = "";
            //dialogSuccess()
            // валидация
            if (nameInput.text === "" || nameInput2.text === "" || nameInput3.text === "") {
                errorText.text = "Ошибка: Заполните все поля!";
                console.log("Ошибка: Пустые поля");
                return;
            }
            if (nameInput2.text !== nameInput3.text) {
                errorText.text = "Ошибка: Пароли не совпадают!";
                console.log("Ошибка: Пароли не совпадают");
                return;
            }
            networkManager.sendRegister(nameInput.text, String(hashCRC.calculate_crc32(nameInput2.text)), "New User");

            console.log("Запрос на регистрацию отправлен");
        }
    }



    Rectangle{
        color: "gainsboro"
        radius:5
        width: 300
        height: 40
        //anchors.horizontalCenter: parent.horizontalCenter
        anchors.centerIn: parent
        anchors.verticalCenterOffset: -30
        // y:300
        TextField {
            id: nameInput2
            placeholderText: "Пароль"  // Текст-подсказка
            echoMode: TextInput.Password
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
        // anchors.horizontalCenter: parent.horizontalCenter
        anchors.centerIn: parent
        anchors.verticalCenterOffset: 30
        y:450
        TextField {
            id: nameInput3
            placeholderText: "Пароль еще раз"  // Текст-подсказка
            echoMode: TextInput.Password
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
        // anchors.horizontalCenter: parent.horizontalCenter
        anchors.centerIn: parent
        anchors.verticalCenterOffset: -90
        // y:340
        TextField {
            id: nameInput
            placeholderText: "Логин или почта"  // Текст-подсказка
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
}
