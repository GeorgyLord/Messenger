import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Window {
        id:login
        width: 640*2
        height: 480*2
        visible: true
        minimumWidth: 640*2
        maximumWidth: 640*2
        minimumHeight: 480*2
        maximumHeight: 480*2
        title: qsTr("Blue bird - Логин")

        property bool isExiting: true

        //onClosing: {
        //    if (isExiting) {
        //        Qt.quit()
        //    }
        //}

        Rectangle{
            width: 355
            height: 305
            anchors.centerIn: parent
            color: "gray"
            radius:5
        }
        Image {
            anchors.fill: parent
            source: "file:../../images/gradient_1440_1024.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        signal loginSuccess()
        signal loginProcessed()
        signal authSuccess()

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
                    if (!loginButton.isLoading) {
                        loginButton.isLoading = true;
                        coreConnector.login(nameInput.text, nameInput2.text);
                        loginButton.isLoading = false;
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
                source: "file:../../images/bird(1).png"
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
                    authSuccess()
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
                isExiting = false;
                loginButton.isLoading = false;
                showDialog();
                isExiting = true;
            }
        }
    }
