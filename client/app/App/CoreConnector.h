#ifndef CORECONNECTOR_H
#define CORECONNECTOR_H

#include <QObject>
class NetworkManager;

class CoreConnector : public QObject
{
    Q_OBJECT
    //МАКРОСЫ
    Q_PROPERTY(bool isConnected READ isConnected NOTIFY connectionStatusChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY errorOccurred)
public:
    explicit CoreConnector(QObject *parent = nullptr);

    void setNetworkManager(NetworkManager *nm);

    Q_INVOKABLE void login(const QString &username, const QString &password);
    Q_INVOKABLE void logout();

    Q_INVOKABLE bool isLoggedIn() const {
        return m_isLoggedIn;
    }

    bool isConnected() const {
        return m_isConnected;
    }
    QString lastError() const {
        return m_lastError;
    }

private:
    bool m_isConnected;
    bool m_isLoggedIn;
    QString m_lastError;
    QString m_currentUser;
    NetworkManager *m_networkManager = nullptr;
    int m_currentUserID;

private slots:
    void onLoginResponse(int userID, const QString &message);

signals:
    void loginSuccess();
    void loginFailed(const QString &error);
    void connectionStatusChanged();
    void errorOccurred(const QString &error);
};

#endif // CORECONNECTOR_H
