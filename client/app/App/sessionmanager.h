// Copyright 2024 BlueBird Team

#ifndef CLIENT_APP_APP_SESSIONMANAGER_H_
#define CLIENT_APP_APP_SESSIONMANAGER_H_

#include <QObject>
#include <QString>

class SessionManager : public QObject {
    Q_OBJECT
    Q_PROPERTY(int userId READ userId NOTIFY sessionChanged)
    Q_PROPERTY(QString username READ username NOTIFY sessionChanged)
    Q_PROPERTY(bool isLoggedIn READ isLoggedIn NOTIFY sessionChanged)

 public:
    static SessionManager* instance();

    int userId() const { return m_userId; }
    QString username() const { return m_username; }
    bool isLoggedIn() const { return m_isLoggedIn; }

    void login(int id, const QString &name);
    void logout();

 signals:
    void sessionChanged();

 private:
    explicit SessionManager(QObject *parent = nullptr);

    SessionManager(const SessionManager&) = delete;
    SessionManager& operator=(const SessionManager&) = delete;

    static SessionManager* m_instance;

    int m_userId = -1;
    QString m_username = "";
    bool m_isLoggedIn = false;
};

#endif  // CLIENT_APP_APP_SESSIONMANAGER_H_
