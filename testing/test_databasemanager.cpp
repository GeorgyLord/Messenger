// Copyright 2026 BlueBird Team

#include <gtest/gtest.h>
#include <QTemporaryFile>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QCoreApplication>
#include <QDebug>

#include "DatabaseManager.h"  // NOLINT(build/include_subdir)

class DatabaseManagerTest : public ::testing::Test {
 protected:
  void SetUp() override {
    db_ = new DatabaseManager();
    temp_file_.open();
    db_path_ = temp_file_.fileName();
    bool result = db_->initialize(db_path_);
    ASSERT_TRUE(result) << "Не удалось инициализировать БД";
  }

  void TearDown() override {
    delete db_;
    QSqlDatabase::database().close();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
    temp_file_.close();
  }

  QTemporaryFile temp_file_;
  QString db_path_;
  DatabaseManager* db_;
};

// Существующие тесты (2)
TEST_F(DatabaseManagerTest, CreateTables) {
  QSqlQuery query;

  bool result = query.exec(
      "SELECT name FROM sqlite_master WHERE type='table' "
      "AND name='local_messages'");
  ASSERT_TRUE(result);
  ASSERT_TRUE(query.next());
  EXPECT_EQ(query.value(0).toString(), "local_messages");

  result = query.exec(
      "SELECT name FROM sqlite_master WHERE type='table' "
      "AND name='local_chats'");
  ASSERT_TRUE(result);
  ASSERT_TRUE(query.next());
  EXPECT_EQ(query.value(0).toString(), "local_chats");
}

TEST_F(DatabaseManagerTest, CreateChat) {
  bool result = db_->createChat("TestUser");
  EXPECT_TRUE(result);
}

// НОВЫЕ ПАРАМЕТРИЗОВАННЫЕ ТЕСТЫ ДЛЯ createChat (+5)
class CreateChatParamTest : public DatabaseManagerTest,
                            public ::testing::WithParamInterface<QString> {};

TEST_P(CreateChatParamTest, CreateVariousChats) {
  QString partner_name = GetParam();
  bool result = db_->createChat(partner_name);
  EXPECT_TRUE(result) << "Не удалось создать чат с: "
                      << partner_name.toStdString();
}

INSTANTIATE_TEST_SUITE_P(
    ChatNames,
    CreateChatParamTest,
    ::testing::Values(
        "Alice",
        "Bob",
        "Charlie",
        "David",
        "Eve"));

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
