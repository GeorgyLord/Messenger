import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Window {
    id:dialog
    width: 1280
    height: 960
    visible: true
    property int heiword: 100
    title: qsTr("Blue bird - Разговаривейте и общайтесь")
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
        source: "file:../../images/Settings.png"  // Абсолютный путь к файлу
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
        source: "file:../../images/swap_horiz.png"  // Абсолютный путь к файлу
        fillMode: Image.PreserveAspectCrop  // Как заполнять фон
    }
}
