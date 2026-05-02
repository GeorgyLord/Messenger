QSharedPointer<LoginResponse> PacketParser::parseLogin(const QString& message) {
    int userId = 0;
    
    qDebug() << "parseLogin received:" << message;
    
    // Ищем "userID:" в строке
    int pos = message.indexOf("userID:");
    if (pos != -1) {
        int start = pos + 7;
        
        QString numStr;
        for (int i = start; i < message.length(); i++) {
            QChar ch = message[i];
            if (ch.isDigit()) {
                numStr.append(ch);
            } else {
                break;
            }
        }
        
        if (!numStr.isEmpty()) {
            userId = numStr.toInt();
        }
        
        qDebug() << "Extracted userID:" << userId;
    } else {
        qDebug() << "userID: not found in message";
    }
    
    return QSharedPointer<LoginResponse>::create(userId);
}