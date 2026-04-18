import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Window 2.15

ApplicationWindow {
    id: mainWindow
    visible: false
    width: 0
    height: 0

    property var currentWindow: null

    Component.onCompleted: {
        showLogin()
    }

    function showLogin() {
        if (currentWindow) {
            currentWindow.destroy()
        }

        var component = Qt.createComponent("Login.qml")
        if (component.status === Component.Ready) {
            currentWindow = component.createObject(mainWindow)
            currentWindow.onLoginSuccess.connect(showDialog)
            currentWindow.onAuthSuccess.connect(showAuth)
            currentWindow.show()
        }
    }

    function showAuth() {
            if (currentWindow) {
                currentWindow.close()
                currentWindow.destroy()
            }

            var component = Qt.createComponent("Authorization.qml")
            if (component.status === Component.Ready) {
                currentWindow = component.createObject(mainWindow)
                currentWindow.onLoginSuccess.connect(showLogin)
                currentWindow.onDialogSuccess.connect(showDialog)
                currentWindow.show()
            }
        }

    function showDialog() {
        if (currentWindow) {
            currentWindow.close()
            currentWindow.destroy()
        }

        var component = Qt.createComponent("Dialog.qml")
        if (component.status === Component.Ready) {
            currentWindow = component.createObject(mainWindow)
            currentWindow.onSettingsSuccess.connect(showSettings)
            currentWindow.onFileSuccess.connect(showFilesharer)
            currentWindow.show()
        }
    }

    function showSettings() {
        if (currentWindow) {
            currentWindow.close()
            currentWindow.destroy()
        }

        var component = Qt.createComponent("Settings.qml")
        if (component.status === Component.Ready) {
            currentWindow = component.createObject(mainWindow)
            currentWindow.onFileSuccess.connect(showFilesharer)
            currentWindow.onDialogSuccess.connect(showDialog)
            currentWindow.show()
        }
    }

    function showFilesharer() {
        if (currentWindow) {
            currentWindow.close()
            currentWindow.destroy()
        }

        var component = Qt.createComponent("Filesharer.qml")
        if (component.status === Component.Ready) {
            currentWindow = component.createObject(mainWindow)
            currentWindow.onDialogSuccess.connect(showDialog)
            currentWindow.onSettingsSuccess.connect(showSettings)
            currentWindow.show()
        }
    }

    function showAuthorization() {
        if (currentWindow) {
            currentWindow.close()
            currentWindow.destroy()
        }

        var component = Qt.createComponent("Authorization.qml")
        if (component.status === Component.Ready) {
            currentWindow = component.createObject(mainWindow)
            currentWindow.show()
        }
    }
}
