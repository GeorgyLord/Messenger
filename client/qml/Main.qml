import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Window 2.15

ApplicationWindow {
    id: mainWindow
    visible: true
    width: 1080
    height: 600
    title: "Blue Bird Messenger"


    Loader {
        id: mainLoader
        anchors.fill: parent
        source: "Login.qml"
        //source: "Filesharer.qml"
    }
    function showDialogPage() {
        mainLoader.source = "Dialog.qml"
    }
    function showLoginPage() {
        mainLoader.source = "Login.qml"
    }
    Connections {
        target: mainLoader.item
        ignoreUnknownSignals: true

        function onLoginSuccess() {
            mainLoader.source = "Login.qml"
        }

        function onAuthSuccess() {
            mainLoader.source = "Authorization.qml"
        }

        function onSettingsSuccess() {
            mainLoader.source = "Settings.qml"
        }

        function onFileSuccess() {
            mainLoader.source = "Filesharer.qml"
        }

        function onDialogSuccess() {
            mainLoader.source = "Dialog.qml"
        }
    }
}
