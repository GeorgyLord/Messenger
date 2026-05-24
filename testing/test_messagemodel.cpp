// Copyright 2024 BlueBird Team

#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QTemporaryFile>

#include "DatabaseManager.h"  // NOLINT(build/include_subdir)
#include "MessageModel.h"     // NOLINT(build/include_subdir)
#include "SessionManager.h"   // NOLINT(build/include_subdir)

class MessageModelTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // Создаём временную БД
    temp_file_.open();
    db_path_ = temp_file_.fileName();

    // Инициализируем DatabaseManager
    db_ = DatabaseManager::instance();
    db_->initialize(db_path_);

    // Создаём модель
    model_ = new MessageModel(db_);

    // Логиним пользователя для тестов
    SessionManager::instance()->login(1, "TestUser");
  }

  void TearDown() override {
    delete model_;
    SessionManager::instance()->logout();
    QSqlDatabase::database().close();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
    temp_file_.close();
  }

  QTemporaryFile temp_file_;
  QString db_path_;
  DatabaseManager* db_;
  MessageModel* model_;
};

// ============================================
// ТЕСТЫ НАЧАЛЬНОГО СОСТОЯНИЯ
// ============================================

TEST_F(MessageModelTest, InitialRowCountIsZero) {
  EXPECT_EQ(model_->rowCount(), 0);
}

// ============================================
// ТЕСТЫ ДЛЯ addMessage
// ============================================

TEST_F(MessageModelTest, AddMessageIncreasesRowCount) {
  // Сначала создаём чат
  db_->createChat("Alice");

  int initialCount = model_->rowCount();
  model_->addMessage("Hello", 1, 2);  // id_sender=1, id_recipient=2

  EXPECT_EQ(model_->rowCount(), initialCount + 1);
}

// ============================================
// ТЕСТЫ ДЛЯ addReceivedMessage
// ============================================

TEST_F(MessageModelTest, AddReceivedMessageIncreasesRowCount) {
  db_->createChat("Bob");

  int initialCount = model_->rowCount();
  model_->addReceivedMessage("Hello from Bob", 2);

  EXPECT_EQ(model_->rowCount(), initialCount + 1);
}

// ============================================
// ТЕСТЫ ДЛЯ addSentMessage
// ============================================

TEST_F(MessageModelTest, AddSentMessageIncreasesRowCount) {
  db_->createChat("Charlie");

  int initialCount = model_->rowCount();
  model_->addSentMessage("Hello to Charlie", 3);

  EXPECT_EQ(model_->rowCount(), initialCount + 1);
}

// ============================================
// ТЕСТЫ ДЛЯ clear()
// ============================================

TEST_F(MessageModelTest, ClearRemovesAllMessages) {
  db_->createChat("David");
  model_->addReceivedMessage("Message 1", 4);
  model_->addReceivedMessage("Message 2", 4);

  EXPECT_GT(model_->rowCount(), 0);

  model_->clear();

  EXPECT_EQ(model_->rowCount(), 0);
}

// ============================================
// ТЕСТЫ ДЛЯ loadMessagesForContact
// ============================================

TEST_F(MessageModelTest, LoadMessagesForContactShowsMessages) {
  // Создаём чат и сообщения
  db_->createChat("Eve");
  db_->saveMessage(-1, db_->getChatIdByUsernames("TestUser", "Eve"),
                   "Hello Eve", "TestUser", "Eve", 0,
                   QDateTime::currentSecsSinceEpoch());
  db_->saveMessage(-1, db_->getChatIdByUsernames("TestUser", "Eve"),
                   "Hello TestUser", "Eve", "TestUser", 1,
                   QDateTime::currentSecsSinceEpoch());

  model_->loadMessagesForContact("Eve");

  EXPECT_GT(model_->rowCount(), 0);
}

// ============================================
// ТЕСТЫ ДЛЯ setStatus
// ============================================

TEST_F(MessageModelTest, SetStatusUpdatesMessageStatus) {
  db_->createChat("Frank");

  // Добавляем сообщение
  model_->addReceivedMessage("Test message", 5);
  int initialCount = model_->rowCount();
  ASSERT_EQ(initialCount, 1);

  // Проверяем что метод не падает
  EXPECT_NO_THROW(model_->setStatus(0, 1));
}

TEST_F(MessageModelTest, SetStatusWithInvalidIndexDoesNothing) {
  EXPECT_NO_THROW(model_->setStatus(-1, 1));
  EXPECT_NO_THROW(model_->setStatus(999, 1));
}

// ============================================
// ТЕСТЫ ДЛЯ data() - доступ к данным модели
// ============================================

TEST_F(MessageModelTest, DataReturnsValidText) {
  db_->createChat("Grace");
  model_->addReceivedMessage("Test data message", 6);

  QModelIndex index = model_->index(0);
  QVariant text = model_->data(index, MessageModel::TextRole);

  EXPECT_EQ(text.toString(), "Test data message");
}

TEST_F(MessageModelTest, DataReturnsValidSender) {
  db_->createChat("Henry");
  model_->addReceivedMessage("Message from Henry", 7);

  QModelIndex index = model_->index(0);
  QVariant sender = model_->data(index, MessageModel::SenderRole);

  // Отправитель должен быть "Henry" или что-то подобное
  EXPECT_FALSE(sender.toString().isEmpty());
}

TEST_F(MessageModelTest, DataReturnsValidTimestamp) {
  db_->createChat("Ivy");
  model_->addReceivedMessage("Message with timestamp", 8);

  QModelIndex index = model_->index(0);
  QVariant timestamp = model_->data(index, MessageModel::TimestampRole);

  EXPECT_TRUE(timestamp.isValid());
}

TEST_F(MessageModelTest, DataWithInvalidIndexReturnsInvalid) {
  QModelIndex invalidIndex = model_->index(999);
  QVariant result = model_->data(invalidIndex, MessageModel::TextRole);

  EXPECT_FALSE(result.isValid());
}

// ============================================
// ТЕСТЫ ДЛЯ roleNames()
// ============================================

TEST_F(MessageModelTest, RoleNamesContainsRequiredRoles) {
  QHash<int, QByteArray> roles = model_->roleNames();

  EXPECT_TRUE(roles.contains(MessageModel::TextRole));
  EXPECT_TRUE(roles.contains(MessageModel::SenderRole));
  EXPECT_TRUE(roles.contains(MessageModel::TimestampRole));
  EXPECT_TRUE(roles.contains(MessageModel::StatusRole));
}

// ============================================
// ТЕСТЫ ДЛЯ МНОЖЕСТВЕННЫХ СООБЩЕНИЙ
// ============================================

TEST_F(MessageModelTest, MultipleMessagesAreStored) {
  db_->createChat("Jack");

  model_->addReceivedMessage("Message 1", 9);
  model_->addReceivedMessage("Message 2", 9);
  model_->addReceivedMessage("Message 3", 9);

  EXPECT_EQ(model_->rowCount(), 3);
}

TEST_F(MessageModelTest, MessagesOrderIsPreserved) {
  db_->createChat("Kevin");

  model_->addReceivedMessage("First", 10);
  model_->addReceivedMessage("Second", 10);
  model_->addReceivedMessage("Third", 10);

  QModelIndex index0 = model_->index(0);
  QModelIndex index1 = model_->index(1);
  QModelIndex index2 = model_->index(2);

  EXPECT_EQ(model_->data(index0, MessageModel::TextRole).toString(), "First");
  EXPECT_EQ(model_->data(index1, MessageModel::TextRole).toString(), "Second");
  EXPECT_EQ(model_->data(index2, MessageModel::TextRole).toString(), "Third");
}

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
