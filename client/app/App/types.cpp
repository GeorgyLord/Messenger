#ifndef TYPES_H
#define TYPES_H

#include <QString>
#include <QDateTime>

struct Message {
    int id = -1;
    int id_chat = -1;
    QString text;
    QString sender;
    int id_sender = -1;
    QString recipient;
    int id_recipient = -1;
    QDateTime timestamp;
    int status = 0; // 0=Sending, 1=Read
};

#endif // TYPES_H
