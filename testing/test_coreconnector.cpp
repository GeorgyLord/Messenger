// Copyright 2024 BlueBird Team

#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QTemporaryFile>

#include "СoreСonnector.h"  // NOLINT(build/include_subdir)
#include "DatabaseManager.h"  // NOLINT(build/include_subdir)
#include "MessageModel.h"     // NOLINT(build/include_subdir)
#include "NetworkManager.h"   // NOLINT(build/include_subdir)
#include "SessionManager.h"   // NOLINT(build/include_subdir)

class CoreConnectorTest : public ::testing::Test {
 protected:
  void SetUp() override {
    temp_file_.open();
    db_path_ = temp_file_.fileName();

    db_ = DatabaseManager::instance();
    db_->initialize(db_path_);

    nm_ = new NetworkManager();
    model_ = new MessageModel(db_);
    connector_ = new CoreConnector();

    connector_->setNetworkManager(nm_);
    connector_->setMessageModel(model_);
  }

  void TearDown() override {
    delete connector_;
    delete model_;
    delete nm_;

    SessionManager::instance()->logout();
    QSqlDatabase::database().close();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
    temp_file_.close();
  }

  QTemporaryFile temp_file_;
  QString db_path_;
  DatabaseManager* db_;
  NetworkManager* nm_;
  MessageModel* model_;
  CoreConnector* connector_;
};

// ============================================
// ТЕСТЫ НАЧАЛЬНОГО СОСТОЯНИЯ
// ============================================

TEST_F(CoreConnectorTest, InitialStateIsNotLoggedIn) {
  EXPECT_FALSE(connector_->isLoggedIn());
}

TEST_F(CoreConnectorTest, InitialIsConnectedIsFalse) {
  EXPECT_FALSE(connector_->isConnected());
}

TEST_F(CoreConnectorTest, InitialLastErrorIsEmpty) {
  EXPECT_EQ(connector_->lastError(), "");
}

// ============================================
// ТЕСТЫ ДЛЯ login()
// ============================================

TEST_F(CoreConnectorTest, LoginDoesNotCrashWithEmptyCredentials) {
  EXPECT_NO_THROW(connector_->login("", ""));
}

TEST_F(CoreConnectorTest, LoginDoesNotCrashWithEmptyUsername) {
  EXPECT_NO_THROW(connector_->login("", "pass"));
}

TEST_F(CoreConnectorTest, LoginDoesNotCrashWithEmptyPassword) {
  EXPECT_NO_THROW(connector_->login("user", ""));
}

// ============================================
// ТЕСТЫ ДЛЯ logout()
// ============================================

TEST_F(CoreConnectorTest, LogoutWhenNotLoggedInDoesNothing) {
  EXPECT_NO_THROW(connector_->logout());
  EXPECT_FALSE(connector_->isLoggedIn());
}

TEST_F(CoreConnectorTest, LogoutDoesNotCrashMultipleTimes) {
  connector_->logout();
  connector_->logout();
  EXPECT_FALSE(connector_->isLoggedIn());
}

// ============================================
// ТЕСТЫ ДЛЯ setNetworkManager
// ============================================

TEST_F(CoreConnectorTest, SetNetworkManagerDoesNotCrash) {
  NetworkManager* new_nm = new NetworkManager();
  EXPECT_NO_THROW(connector_->setNetworkManager(new_nm));
  delete new_nm;
}

TEST_F(CoreConnectorTest, SetNetworkManagerWithNullptr) {
  EXPECT_NO_THROW(connector_->setNetworkManager(nullptr));
}

// ============================================
// ТЕСТЫ ДЛЯ setMessageModel
// ============================================

TEST_F(CoreConnectorTest, SetMessageModelDoesNotCrash) {
  MessageModel* new_model = new MessageModel(db_);
  EXPECT_NO_THROW(connector_->setMessageModel(new_model));
  delete new_model;
}

TEST_F(CoreConnectorTest, SetMessageModelWithNullptr) {
  EXPECT_NO_THROW(connector_->setMessageModel(nullptr));
}

// ============================================
// ТЕСТЫ ДЛЯ РАЗЛИЧНЫХ СОСТОЯНИЙ
// ============================================

TEST_F(CoreConnectorTest, MultipleLoginAttempts) {
  connector_->login("user1", "pass1");
  connector_->login("user2", "pass2");
  EXPECT_NO_THROW(connector_->login("user3", "pass3"));
}

TEST_F(CoreConnectorTest, LoginAfterLogout) {
  connector_->login("user", "pass");
  connector_->logout();
  EXPECT_NO_THROW(connector_->login("newuser", "newpass"));
}

// ============================================
// ТЕСТЫ БЕЗОПАСНОСТИ
// ============================================

TEST_F(CoreConnectorTest, LoginWithVeryLongUsername) {
  QString long_name(10000, 'a');
  EXPECT_NO_THROW(connector_->login(long_name, "pass"));
}

TEST_F(CoreConnectorTest, LoginWithVeryLongPassword) {
  QString long_pass(10000, 'b');
  EXPECT_NO_THROW(connector_->login("user", long_pass));
}

TEST_F(CoreConnectorTest, LoginWithSpecialCharacters) {
  EXPECT_NO_THROW(connector_->login("user!@#$%", "pass!@#$%"));
}

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
