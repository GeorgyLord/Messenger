// Copyright 2026 BlueBird Team

#ifndef CLIENT_APP_APP_MESSAGEMODEL_H_
#define CLIENT_APP_APP_MESSAGEMODEL_H_

#include <QAbstractListModel>
#include <QDateTime>
#include <QList>

#include "databasemanager.h" // NOLINT
#include "sessionmanager.h" // NOLINT
// #include "networkmanager.h"

struct Message {
  int id;
  int id_chat;
  QString text;
  QString sender;
  int id_sender;
  QString recipient;
  int id_recipient;
  QDateTime timestamp;
  int status;  // 0=Sending, 1=Read
  bool is_file;
  QString file_path;
  Message() = default;
  Message(int id, QString sender, int user_id_sender, QString recipient,
          QString text, QDateTime time, int status, bool _is_file = 0,
          QString _file_path = "")
      : id(id),
        text(text),
        sender(sender),
        recipient(recipient),
        id_sender(user_id_sender),
        timestamp(time),
        status(status),
        is_file(_is_file),
        file_path(_file_path) {
    id_chat = -1;
    // id_sender = -1;
    // id_recipient = -1;
    // recipient = "";
    if (recipient == "") {
      recipient = SessionManager::instance()->username();
      // recipient = NetworkManager::getCurrentUsername();
    }
  }
};

class MessageModel : public QAbstractListModel {
  Q_OBJECT
  Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

 public:
  enum Roles {
    TextRole = Qt::UserRole + 1,
    SenderRole,
    TimestampRole,
    TimeStringRole,
    IsOutgoingRole,
    StatusRole,
    IsFileRole,
    FilePathRole
  };

  enum MessageStatus { StatusSending = 0, StatusRead = 1 };
  Q_ENUM(MessageStatus)

  explicit MessageModel(DatabaseManager* db, QObject* parent = nullptr);

  int rowCount(const QModelIndex& parent = QModelIndex()) const override;
  QVariant data(const QModelIndex& index,
                int role = Qt::DisplayRole) const override;
  QHash<int, QByteArray> roleNames() const override;

  Q_INVOKABLE void addMessage(const QString& text, const int id_sender,
                              const int& id_recipient);
  Q_INVOKABLE void addReceivedMessage(const QString& text,
                                      const int& id_sender);
  Q_INVOKABLE void addSentMessage(const QString& text, const int& id_recipient);

  Q_INVOKABLE void clear();

  Q_INVOKABLE void loadHistory();

  Q_INVOKABLE void setStatus(int index, int status);

  Q_INVOKABLE void loadMessagesForContact(const QString& contactName);

  void set_networkManager(NetworkManager* nm);
 signals:
  void countChanged();
  void newMessageAdded(int index);

 private:
  DatabaseManager* m_db;
  QList<Message> m_messages;
  NetworkManager* m_networkManager;

  QString formatTime(const QDateTime& time) const;
  void appendMessage(Message& message);

  QString m_activeContact;
};

Q_DECLARE_METATYPE(Message)
Q_DECLARE_METATYPE(QSharedPointer<Message>)

#endif  // CLIENT_APP_APP_MESSAGEMODEL_H_
