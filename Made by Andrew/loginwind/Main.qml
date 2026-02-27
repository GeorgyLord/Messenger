import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls

Window {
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
    Rectangle{
        width: 350
        height: 300
        anchors.centerIn: parent
        color: "whitesmoke"
        radius:5
        Text{
            text:"Войти как"
            font.pixelSize: 30
            x: 110
            y: 20
        }
    }
    Rectangle{
        width: 300
        height: 40
        x:491
        y:500
        color: "blue"
        radius:5
        Text{
            color:"white"
            text:"Войти"
            anchors.centerIn: parent
            font.pixelSize: 20
        }
    }

    Rectangle{
        width: 300
        height: 40
        x:491
        y:435
        color: "gainsboro"
        radius:5
        Text{
            text:"Пароль"
            color: "slategray"
            x:5
            y:5
            font.pixelSize: 20
        }
    }
    Rectangle{
        color: "gainsboro"
        radius:5
        width: 300
        height: 40
        x:491
        y:370
        Text{
            text:"Логин"
            color: "slategray"
            x:5
            y:5
            font.pixelSize: 20
        }
    }
}
