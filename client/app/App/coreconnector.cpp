#include "coreconnector.h"
#include "networkmanager.h"
#include <QDebug>
#include "messagemodel.h"

CoreConnector::CoreConnector(QObject *parent)
    : QObject{parent}
{
    // ТО ЧТО ПРОИСОДИТ ВО ВРЕМЯ ИНИЦИАЛИЗАЦИИ КЛАССА
    qDebug() << "[CoreConnecter] Class 'CoreConnecter' is initialized";
}

void CoreConnector::setNetworkManager(NetworkManager *nm)
{
    m_networkManager = nm;
    connect(m_networkManager, &NetworkManager::loginResponse, this, &CoreConnector::onLoginResponse);
    //connect(m_networkManager, &NetworkManager::loginSuccess, this, &CoreConnector::loginSuccess);

    /*connect(m_networkManager, &NetworkManager::loginFailed, this, [this](const QString &err){
        emit loginFailed(err);
    });*/
}

void CoreConnector::setMessageModel(MessageModel *mm)
{
    m_messageModel = mm;
}


void CoreConnector::login(const QString &username, const QString &password)
{
    qDebug() << "[core connector] Login username:" << username << " password:"<<password;
    m_networkManager->sendLogin(username, password);
    // if (username.isEmpty() || password.isEmpty()) {
    //     m_lastError = "[core connector] Логин и пароль не могут быть пустыми";
    //     emit loginFailed(m_lastError);
    //     emit errorOccurred(m_lastError);
    //     return;
    // }
    // if (username.length() >= 3 && password.length() >= 8) {
    //     qDebug() << "[core connector] Логин и пароль соответствуют требованиям";
    //     m_networkManager->sendLogin(username, password);
    // }
    // else {
    //     m_lastError = "Логин должен быть не менее 3 символов, а пароль не менее 8";
    //     emit loginFailed(m_lastError);
    //     emit errorOccurred(m_lastError);
    //     qDebug() << "[core connector] Login failed:" << m_lastError;
    // }
}

void CoreConnector::logout()
{
    if (m_isLoggedIn) {
        m_isLoggedIn = false;
        m_currentUser.clear();
        m_isConnected = false;
        emit connectionStatusChanged();
        qDebug() << "Logged out";
    }
}

void CoreConnector::onLoginResponse(int userID, const QString &message) {
    m_currentUserID = userID;
    m_isLoggedIn = true;
    m_isConnected = true;
    emit loginSuccess();
    emit connectionStatusChanged();
    qDebug() << "[core connector] Login successful";
}


void CoreConnector::onMessageReceived(const QString &sender, const QString &text)
{
    qDebug() << "[CoreConnector] Получено новое сообщение от:" << sender << "текст:" << text;

}
