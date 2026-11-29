import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Item  {
    id:login
    anchors.fill: parent
    property bool isExiting: true

    signal loginSuccess()
    signal loginProcessed()
    signal authSuccess()


    Image {
        anchors.fill: parent
        source: "file:images/gradient_1440_1024.png"  // Абсолютный путь к файлу
        fillMode: Image.PreserveAspectCrop  // Как заполнять фон
    }

    // Rectangle{
    //     width: 355
    //     height: 305
    //     anchors.centerIn: parent
    //     color: "gray"
    //     radius:5
    // }

    Rectangle{
        width: 350
        height: 330
        anchors.centerIn: parent
        color: "whitesmoke"
        radius:5
        Text{
            text:"Войти как"
            font.pixelSize: 30
            anchors.horizontalCenter: parent.horizontalCenter
            y: 20
        }

        Text {
            id: errorText
            anchors.horizontalCenter: parent.horizontalCenter
            y: 200
            color: "red"
            font.pixelSize: 14
            font.bold: true
            text: ""
            z: 100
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
                //loginSuccess()
                if (!loginButton.isLoading || 1) {
                    if (nameInput.text.trim() === "" || nameInput2.text.trim() === "") {
                        errorText.text = "Ошибка: Заполните все поля!";
                        console.log("Ошибка: Пустые поля авторизации");
                        return;
                    }
                    errorText.text = ""
                    loginButton.isLoading = true;
                    console.log("Попытка входа ");
                    coreConnector.login(nameInput.text, String(hashCRC.calculate_crc32(nameInput2.text)));
                    // loginButton.isLoading = false;
                }
            }

        }
        Rectangle{
            color: "gainsboro"
            radius:5
            width: 300
            height: 40
            anchors.horizontalCenter: parent.horizontalCenter
            y:145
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
            anchors.horizontalCenter: parent.horizontalCenter
            y: 80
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
            source: "file:images/bird(1).png"
            width: 150
            height:150
            x:-50
            y:-80
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        Button{
            hoverEnabled: false
            height: 20
            width: 300
            anchors.horizontalCenter: parent.horizontalCenter
            onClicked: {
                isExiting = false;
                authSuccess()
                isExiting = true;
            }
            y:290
            background: Rectangle{
                color:"whitesmoke"
                Text{
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: "Нет аккаунта? нажмите сюда"
                    font.pointSize: 10
                    color:"gray"
                }
            }
        }
    }

    Connections {
        target: networkManager

        function onLoginResponse(userID, message) {
            console.log("Успешный вход!");
            // isExiting = false;
            loginButton.isLoading = false;
            //showDialog();
            mainWindow.showDialogPage();
            // isExiting = true;
        }
    }
}
