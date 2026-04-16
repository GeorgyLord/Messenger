import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Window {
    id:dialog
    width: 1280
    height: 960
    visible: false
    property int heiword: 100
    title: qsTr("Blue bird - Разговаривейте и общайтесь")
    signal settingsSuccess()
    signal fileSuccess()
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
        source: "file:../../images/fon2.jpg"  // Абсолютный путь к файлу
        fillMode: Image.PreserveAspectCrop  // Как заполнять фон
    }
    Image {
        x:310
        y:745
        height: 30
        width: 30
        source: "file:../../images/attach_file.png"  // Абсолютный путь к файлу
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
            width: 990
            height: 670
            x: 290
            y: 50
            clip: true
            model: messageModel

            onCountChanged: {
                positionViewAtEnd()
            }
            ScrollBar.vertical: ScrollBar {
                contentItem: Rectangle {
                    radius: 8
                    color:"#478CFC"
                }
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
            source: "file:../../images/Group 1.png"  // Абсолютный путь к файлу
            fillMode: Image.PreserveAspectCrop  // Как заполнять фон
        }
        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            onClicked: {
                if (teee.text !== "") {
                    // Вызываем C++ метод. Он сохранит в SQLite и обновит ListView
                    messageModel.addSentMessage(teee.text, "UserName");
                    teee.text = "";
                }

                // Добавляем текст в массив
                saved_messages.push(teee.text)
            }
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


    Item {
        id: customButton
        x: 14
        y: 136
        height: 49
        width: 260

        // Фон кнопки
        Rectangle {
            id: buttonBackground
            anchors.fill: parent
            radius: 35

            // Градиент для фона
            gradient: Gradient {
                GradientStop {
                    position: 0.0
                    color: mouseArea.containsMouse ? "#1c34b0" : "#6a11cb"
                }
                GradientStop {
                    position: 1.0
                    color: mouseArea.containsMouse ? "#16a4c0" : "#16beb6"
                }
            }
        }

        // Текст кнопки
        Text {
            anchors.centerIn: parent
            text: "Добавить нового пользователя"
            color: "white"
            font {
                pixelSize: 15
                bold: true
            }
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        // Область мыши
        MouseArea {
            id: mouseArea
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor

            onClicked: {
                newUser.visible = true
            }

            onEntered: {
                pulseAnimation.start()
            }

            onExited: {
                pulseAnimation.stop()
                customButton.scale = 1.0
            }
        }

        // Анимация пульсации
        SequentialAnimation {
            id: pulseAnimation
            NumberAnimation {
                target: customButton
                property: "scale"
                to: 1.1
                duration: 200
                easing.type: Easing.InOutQuad
            }
        }
    }


    Button{
        x:0
        y:640
        width:290
        height:80
        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked:{
                fileSuccess()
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
                settingsSuccess()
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
    Text{
        text:"Передача файлов"
        font.pixelSize: 20
        x:50
        y:665
    }
    Text{
        text:"Настройки"
        font.pixelSize: 20
        x:50
        y:745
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
        source: "file:../../images/Settings.png"  // Абсолютный путь к файлу
        fillMode: Image.PreserveAspectCrop  // Как заполнять фон
    }
    Window{
        id:newUser
        visible: false
        height:500
        width: 500
        color: "lightgray"
        title: qsTr("Добавление нового пользователя")
        Text{
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Добавление нового пользователя"
            font.pixelSize: 20
            y:30
        }
        Rectangle{
            color: "white"
            height: 50
            width: 420
            anchors.horizontalCenter: parent.horizontalCenter
            y: 100
            radius:5
            Text{
                text:"ID:"
                anchors.verticalCenter: parent.verticalCenter
                x:10
                font.pixelSize: 20
            }
            TextField {
                id:findMe
                x:40
                anchors.verticalCenter: parent.verticalCenter
                height: 40
                width: 340
                font.pixelSize: 20
                horizontalAlignment: TextInput.AlignHCenter
                background: Rectangle{
                    color: "gainsboro"
                    radius: 5
                }
                Rectangle{
                    height:40
                    width: 40
                    y:0
                    x:340
                    Image {
                        anchors.fill: parent
                        source: "file:../../images/lupa.png"
                    }
                }
            }
        }

        Item {
            id:eraseTextfield
            height: 40
            width: 180
            anchors.horizontalCenter: parent.horizontalCenter
            y:170

            // Фон кнопки
            Rectangle {
                anchors.fill: parent
                radius: 15
                gradient: Gradient {
                    GradientStop {
                        position: 0.0
                        color: eraseTextfield.containsMouse ? "#e32636" : "#e32636"
                    }
                    GradientStop {
                        position: 1.0
                        color: eraseTextfield.containsMouse ? "#e32636" : "#e68619"
                    }
                }
            }

            // Текст кнопки
            Text {
                anchors.centerIn: parent
                text: "Отчистить поле ввода"
                color: "white"
                font {
                    pixelSize: 14
                    bold: true
                }
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            // Область мыши
            MouseArea {
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor

                onClicked: {
                    findMe.text = ""
                }

                onEntered: {
                    pulseAnimation2.start()
                }

                onExited: {
                    pulseAnimation2.stop()
                    eraseTextfield.scale = 1.0
                }
            }

            // Анимация пульсации
            SequentialAnimation {
                id: pulseAnimation2
                NumberAnimation {
                    target: eraseTextfield
                    property: "scale"
                    to: 1.1
                    duration: 200
                    easing.type: Easing.InOutQuad
                }
            }
        }


        Item {
            id:addNewFriend
            y: 300
            height:70
            width:250
            anchors.horizontalCenter: parent.horizontalCenter

            // Фон кнопки
            Rectangle {
                anchors.fill: parent
                radius: 15
                gradient: Gradient {
                    GradientStop {
                        position: 0.0
                        color: addNewFriend.containsMouse ? "#35b7f8" : "#3333ff"
                    }
                    GradientStop {
                        position: 1.0
                        color: addNewFriend.containsMouse ? "#3333ff" : "#35b7f8"
                    }
                }
            }

            // Текст кнопки
            Text {
                anchors.centerIn: parent
                text: "Добавить пользователя"
                color: "white"
                font {
                    pixelSize: 14
                    bold: true
                }
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            // Область мыши
            MouseArea {
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onEntered: {
                    pulseAnimation3.start()
                }

                onExited: {
                    pulseAnimation3.stop()
                    addNewFriend.scale = 1.0
                }
            }

            // Анимация пульсации
            SequentialAnimation {
                id: pulseAnimation3
                NumberAnimation {
                    target: addNewFriend
                    property: "scale"
                    to: 1.1
                    duration: 200
                    easing.type: Easing.InOutQuad
                }
            }
        }
    }
}
