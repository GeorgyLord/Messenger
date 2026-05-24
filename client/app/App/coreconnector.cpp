// Copyright 2024 BlueBird Team

#include "CoreConnector.h"  // NOLINT(build/include_subdir)

#include <QDebug>

#include "MessageModel.h"    // NOLINT(build/include_subdir)
#include "NetworkManager.h"  // NOLINT(build/include_subdir)

CoreConnector::CoreConnector(QObject* parent) : QObject{parent} {
  qDebug() << "[CoreConnecter] Class 'CoreConnecter' is initialized";
}

void CoreConnector::setNetworkManager(NetworkManager* nm) {
  m_networkManager = nm;
  connect(m_networkManager, &NetworkManager::loginResponse, this,
          &CoreConnector::onLoginResponse);
}

void CoreConnector::setMessageModel(MessageModel* mm) { m_messageModel = mm; }

void CoreConnector::login(const QString& username, const QString& password) {
  qDebug() << "[core connector] Login username:" << username
           << " password:" << password;
  m_networkManager->sendLogin(username, password);
}

void CoreConnector::logout() {
  if (m_isLoggedIn) {
    m_isLoggedIn = false;
    m_currentUser.clear();
    m_isConnected = false;
    emit connectionStatusChanged();
    qDebug() << "Logged out";
  }
}

void CoreConnector::onLoginResponse(int userID, const QString& message) {
  m_currentUserID = userID;
  m_isLoggedIn = true;
  m_isConnected = true;
  emit loginSuccess();
  emit connectionStatusChanged();
  qDebug() << "[core connector] Login successful";
}

void CoreConnector::onMessageReceived(const QString& sender,
                                      const QString& text) {
  qDebug() << "[CoreConnector] Получено новое сообщение от:" << sender
           << "текст:" << text;
}
