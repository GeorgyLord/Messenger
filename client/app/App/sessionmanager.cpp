// Copyright 2024 BlueBird Team

#include "sessionmanager.h" // NOLINT
#include <QDebug>

SessionManager* SessionManager::m_instance = nullptr;

SessionManager* SessionManager::instance() {
    if (!m_instance) {
        m_instance = new SessionManager();
    }
    return m_instance;
}

SessionManager::SessionManager(QObject *parent) : QObject(parent) {}

void SessionManager::login(int id, const QString &name) {
    qDebug() << "[SM] Успешная авторизация";
    m_userId = id;
    m_username = name;
    m_isLoggedIn = true;
    emit sessionChanged();
}

void SessionManager::logout() {
    qDebug() << "[SM] Выход из аккаунта";
    m_userId = -1;
    m_username = "";
    m_isLoggedIn = false;
    emit sessionChanged();
}
