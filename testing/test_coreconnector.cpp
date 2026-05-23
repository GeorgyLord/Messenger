#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QTemporaryFile>
#include "coreconnector.h"
#include "networkmanager.h"
#include "messagemodel.h"
#include "databasemanager.h"
#include "sessionmanager.h"

class CoreConnectorTest : public ::testing::Test {
protected:
    void SetUp() override {
        tempFile.open();
        dbPath = tempFile.fileName();
        
        db = DatabaseManager::instance();
        db->initialize(dbPath);
        
        nm = new NetworkManager();
        model = new MessageModel(db);
        connector = new CoreConnector();
        
        connector->setNetworkManager(nm);
        connector->setMessageModel(model);
    }

    void TearDown() override {
        delete connector;
        delete model;
        delete nm;
        
        SessionManager::instance()->logout();
        QSqlDatabase::database().close();
        QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
        tempFile.close();
    }

    QTemporaryFile tempFile;
    QString dbPath;
    DatabaseManager* db;
    NetworkManager* nm;
    MessageModel* model;
    CoreConnector* connector;
};

// ============================================
// ТЕСТЫ НАЧАЛЬНОГО СОСТОЯНИЯ
// ============================================

TEST_F(CoreConnectorTest, InitialStateIsNotLoggedIn) {
    EXPECT_FALSE(connector->isLoggedIn());
}

TEST_F(CoreConnectorTest, InitialIsConnectedIsFalse) {
    EXPECT_FALSE(connector->isConnected());
}

TEST_F(CoreConnectorTest, InitialLastErrorIsEmpty) {
    EXPECT_EQ(connector->lastError(), "");
}

// ============================================
// ТЕСТЫ ДЛЯ login()
// ============================================

TEST_F(CoreConnectorTest, LoginDoesNotCrashWithEmptyCredentials) {
    EXPECT_NO_THROW(connector->login("", ""));
}

TEST_F(CoreConnectorTest, LoginDoesNotCrashWithEmptyUsername) {
    EXPECT_NO_THROW(connector->login("", "pass"));
}

TEST_F(CoreConnectorTest, LoginDoesNotCrashWithEmptyPassword) {
    EXPECT_NO_THROW(connector->login("user", ""));
}

// ============================================
// ТЕСТЫ ДЛЯ logout()
// ============================================

TEST_F(CoreConnectorTest, LogoutWhenNotLoggedInDoesNothing) {
    EXPECT_NO_THROW(connector->logout());
    EXPECT_FALSE(connector->isLoggedIn());
}

TEST_F(CoreConnectorTest, LogoutDoesNotCrashMultipleTimes) {
    connector->logout();
    connector->logout();
    EXPECT_FALSE(connector->isLoggedIn());
}

// ============================================
// ТЕСТЫ ДЛЯ setNetworkManager
// ============================================

TEST_F(CoreConnectorTest, SetNetworkManagerDoesNotCrash) {
    NetworkManager* newNm = new NetworkManager();
    EXPECT_NO_THROW(connector->setNetworkManager(newNm));
    delete newNm;
}

TEST_F(CoreConnectorTest, SetNetworkManagerWithNullptr) {
    EXPECT_NO_THROW(connector->setNetworkManager(nullptr));
}

// ============================================
// ТЕСТЫ ДЛЯ setMessageModel
// ============================================

TEST_F(CoreConnectorTest, SetMessageModelDoesNotCrash) {
    MessageModel* newModel = new MessageModel(db);
    EXPECT_NO_THROW(connector->setMessageModel(newModel));
    delete newModel;
}

TEST_F(CoreConnectorTest, SetMessageModelWithNullptr) {
    EXPECT_NO_THROW(connector->setMessageModel(nullptr));
}

// ============================================
// ТЕСТЫ ДЛЯ РАЗЛИЧНЫХ СОСТОЯНИЙ
// ============================================

TEST_F(CoreConnectorTest, MultipleLoginAttempts) {
    connector->login("user1", "pass1");
    connector->login("user2", "pass2");
    EXPECT_NO_THROW(connector->login("user3", "pass3"));
}

TEST_F(CoreConnectorTest, LoginAfterLogout) {
    connector->login("user", "pass");
    connector->logout();
    EXPECT_NO_THROW(connector->login("newuser", "newpass"));
}

// ============================================
// ТЕСТЫ БЕЗОПАСНОСТИ
// ============================================

TEST_F(CoreConnectorTest, LoginWithVeryLongUsername) {
    QString longName(10000, 'a');
    EXPECT_NO_THROW(connector->login(longName, "pass"));
}

TEST_F(CoreConnectorTest, LoginWithVeryLongPassword) {
    QString longPass(10000, 'b');
    EXPECT_NO_THROW(connector->login("user", longPass));
}

TEST_F(CoreConnectorTest, LoginWithSpecialCharacters) {
    EXPECT_NO_THROW(connector->login("user!@#$%", "pass!@#$%"));
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}