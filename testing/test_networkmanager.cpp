#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QTemporaryDir>
#include "networkmanager.h"
#include "databasemanager.h"
#include "sessionmanager.h"

class NetworkManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        tempDir = new QTemporaryDir();
        dbPath = tempDir->path() + "/test.db";
        
        DatabaseManager* db = DatabaseManager::instance();
        db->initialize(dbPath);
        
        nm = new NetworkManager();
    }

    void TearDown() override {
        delete nm;
        delete tempDir;
        
        SessionManager::instance()->logout();
        QSqlDatabase::database().close();
        QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
    }

    NetworkManager* nm;
    QTemporaryDir* tempDir;
    QString dbPath;
};

// ============================================
// ТЕСТЫ НАЧАЛЬНОГО СОСТОЯНИЯ
// ============================================

TEST_F(NetworkManagerTest, InitialStateIsDisconnected) {
    EXPECT_FALSE(nm->getState());
}

TEST_F(NetworkManagerTest, GetCurrentUserIdInitiallyNegative) {
    EXPECT_EQ(nm->getCurrentUserId(), -1);
}

TEST_F(NetworkManagerTest, GetCurrentUsernameInitiallyEmpty) {
    EXPECT_EQ(nm->getCurrentUsername(), "");
}

// ============================================
// ТЕСТЫ ОТПРАВКИ КОМАНД
// ============================================

TEST_F(NetworkManagerTest, SendLoginDoesNotCrash) {
    EXPECT_NO_THROW(nm->sendLogin("testuser", "password123"));
}

TEST_F(NetworkManagerTest, SendLoginWithEmptyUsername) {
    EXPECT_NO_THROW(nm->sendLogin("", "pass"));
}

TEST_F(NetworkManagerTest, SendLoginWithEmptyPassword) {
    EXPECT_NO_THROW(nm->sendLogin("user", ""));
}

TEST_F(NetworkManagerTest, SendLoginWithLongUsername) {
    QString longName(1000, 'a');
    EXPECT_NO_THROW(nm->sendLogin(longName, "pass"));
}

TEST_F(NetworkManagerTest, SendLoginWithSpecialChars) {
    EXPECT_NO_THROW(nm->sendLogin("user!@#$%", "pass!@#$%"));
}

TEST_F(NetworkManagerTest, SendRegisterDoesNotCrash) {
    EXPECT_NO_THROW(nm->sendRegister("newuser", "pass123", "Test user"));
}

TEST_F(NetworkManagerTest, SendRegisterWithEmptyDescription) {
    EXPECT_NO_THROW(nm->sendRegister("user", "pass", ""));
}

TEST_F(NetworkManagerTest, SendUnregDoesNotCrash) {
    EXPECT_NO_THROW(nm->sendUnreg());
}

TEST_F(NetworkManagerTest, SendExitDoesNotCrash) {
    EXPECT_NO_THROW(nm->sendExit());
}

TEST_F(NetworkManagerTest, SendFindUserDoesNotCrash) {
    EXPECT_NO_THROW(nm->sendFindUser("Alice"));
}

TEST_F(NetworkManagerTest, SendFindUserWithEmptyString) {
    EXPECT_NO_THROW(nm->sendFindUser(""));
}

TEST_F(NetworkManagerTest, SendFindUserWithLongQuery) {
    QString longQuery(1000, 'x');
    EXPECT_NO_THROW(nm->sendFindUser(longQuery));
}

TEST_F(NetworkManagerTest, SendStatusUserDoesNotCrash) {
    EXPECT_NO_THROW(nm->sendStatusUser(123));
}

TEST_F(NetworkManagerTest, SendStatusUserWithZeroId) {
    EXPECT_NO_THROW(nm->sendStatusUser(0));
}

TEST_F(NetworkManagerTest, SendStatusUserWithNegativeId) {
    EXPECT_NO_THROW(nm->sendStatusUser(-1));
}

TEST_F(NetworkManagerTest, SendStatusMessDoesNotCrash) {
    EXPECT_NO_THROW(nm->sendStatusMess(456));
}

TEST_F(NetworkManagerTest, SendStatusMessWithZeroId) {
    EXPECT_NO_THROW(nm->sendStatusMess(0));
}

TEST_F(NetworkManagerTest, SendMessDoesNotCrash) {
    EXPECT_NO_THROW(nm->sendMess(789, "Hello, world!"));
}

TEST_F(NetworkManagerTest, SendMessWithEmptyText) {
    EXPECT_NO_THROW(nm->sendMess(1, ""));
}

TEST_F(NetworkManagerTest, SendMessWithVeryLongText) {
    QString longText(10000, 'A');
    EXPECT_NO_THROW(nm->sendMess(1, longText));
}

TEST_F(NetworkManagerTest, SendMessWithZeroUserId) {
    EXPECT_NO_THROW(nm->sendMess(0, "Hello"));
}

TEST_F(NetworkManagerTest, SendMessWithNegativeUserId) {
    EXPECT_NO_THROW(nm->sendMess(-1, "Hello"));
}

// ============================================
// ТЕСТЫ ПОВТОРНЫХ ВЫЗОВОВ
// ============================================

TEST_F(NetworkManagerTest, MultipleSendLoginCalls) {
    for (int i = 0; i < 10; ++i) {
        EXPECT_NO_THROW(nm->sendLogin("user", "pass"));
    }
}

TEST_F(NetworkManagerTest, MultipleSendFindUserCalls) {
    for (int i = 0; i < 10; ++i) {
        EXPECT_NO_THROW(nm->sendFindUser("user" + QString::number(i)));
    }
}

// ============================================
// ТЕСТЫ ДЛЯ ФАЙЛОВ (ВРЕМЕННО ОТКЛЮЧЕНЫ - private метод)
// ============================================

// TEST_F(NetworkManagerTest, SendFileWithInvalidPath) {
//     bool errorReceived = false;
//     
//     QObject::connect(nm, &NetworkManager::errorOccured, 
//         [&errorReceived](const QString&) {
//             errorReceived = true;
//         });
//     
//     nm->sendFile("C:/nonexistent/path/to/file.txt");
//     
//     EXPECT_TRUE(errorReceived);
// }
// 
// TEST_F(NetworkManagerTest, SendFileWithEmptyPath) {
//     bool errorReceived = false;
//     
//     QObject::connect(nm, &NetworkManager::errorOccured, 
//         [&errorReceived](const QString&) {
//             errorReceived = true;
//         });
//     
//     nm->sendFile("");
//     
//     EXPECT_TRUE(errorReceived);
// }

// ============================================
// ТЕСТЫ ДЛЯ СОСТОЯНИЙ
// ============================================

TEST_F(NetworkManagerTest, ConnectToServerDoesNotCrash) {
    EXPECT_NO_THROW(nm->connectToServer("188.127.254.3", 8082, 8003));
}

TEST_F(NetworkManagerTest, DisconnectFromServerDoesNotCrash) {
    EXPECT_NO_THROW(nm->disconnectFromServer());
}

TEST_F(NetworkManagerTest, ConnectAfterDisconnectDoesNotCrash) {
    nm->connectToServer("188.127.254.3", 8082, 8003);
    nm->disconnectFromServer();
    EXPECT_NO_THROW(nm->connectToServer("188.127.254.3", 8082, 8003));
}

// ============================================
// ТЕСТЫ ДЛЯ РАЗНЫХ ПОРТОВ И ХОСТОВ
// ============================================

TEST_F(NetworkManagerTest, ConnectToDifferentPorts) {
    EXPECT_NO_THROW(nm->connectToServer("188.127.254.3", 8082, 8003));
    EXPECT_NO_THROW(nm->connectToServer("188.127.254.3", 8000, 8003));
    EXPECT_NO_THROW(nm->connectToServer("188.127.254.3", 8001, 8002));
}

TEST_F(NetworkManagerTest, ConnectToDifferentHosts) {
    EXPECT_NO_THROW(nm->connectToServer("127.0.0.1", 8082, 8003));
    EXPECT_NO_THROW(nm->connectToServer("192.168.1.1", 8082, 8003));
    EXPECT_NO_THROW(nm->connectToServer("188.127.254.3", 8082, 8003));
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
