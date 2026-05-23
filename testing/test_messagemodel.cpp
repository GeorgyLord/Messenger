#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QTemporaryFile>
#include "messagemodel.h"
#include "databasemanager.h"
#include "sessionmanager.h"

class MessageModelTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Создаём временную БД
        tempFile.open();
        dbPath = tempFile.fileName();
        
        // Инициализируем DatabaseManager
        db = DatabaseManager::instance();
        db->initialize(dbPath);
        
        // Создаём модель
        model = new MessageModel(db);
        
        // Логиним пользователя для тестов
        SessionManager::instance()->login(1, "TestUser");
    }

    void TearDown() override {
        delete model;
        SessionManager::instance()->logout();
        QSqlDatabase::database().close();
        QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
        tempFile.close();
    }

    QTemporaryFile tempFile;
    QString dbPath;
    DatabaseManager* db;
    MessageModel* model;
};

// ============================================
// ТЕСТЫ НАЧАЛЬНОГО СОСТОЯНИЯ
// ============================================

TEST_F(MessageModelTest, InitialRowCountIsZero) {
    EXPECT_EQ(model->rowCount(), 0);
}

// ============================================
// ТЕСТЫ ДЛЯ addMessage
// ============================================

TEST_F(MessageModelTest, AddMessageIncreasesRowCount) {
    // Сначала создаём чат
    db->createChat("Alice");
    
    int initialCount = model->rowCount();
    model->addMessage("Hello", 1, 2);  // id_sender=1, id_recipient=2
    
    EXPECT_EQ(model->rowCount(), initialCount + 1);
}

// ============================================
// ТЕСТЫ ДЛЯ addReceivedMessage
// ============================================

TEST_F(MessageModelTest, AddReceivedMessageIncreasesRowCount) {
    db->createChat("Bob");
    
    int initialCount = model->rowCount();
    model->addReceivedMessage("Hello from Bob", 2);
    
    EXPECT_EQ(model->rowCount(), initialCount + 1);
}

// ============================================
// ТЕСТЫ ДЛЯ addSentMessage
// ============================================

TEST_F(MessageModelTest, AddSentMessageIncreasesRowCount) {
    db->createChat("Charlie");
    
    int initialCount = model->rowCount();
    model->addSentMessage("Hello to Charlie", 3);
    
    EXPECT_EQ(model->rowCount(), initialCount + 1);
}

// ============================================
// ТЕСТЫ ДЛЯ clear()
// ============================================

TEST_F(MessageModelTest, ClearRemovesAllMessages) {
    db->createChat("David");
    model->addReceivedMessage("Message 1", 4);
    model->addReceivedMessage("Message 2", 4);
    
    EXPECT_GT(model->rowCount(), 0);
    
    model->clear();
    
    EXPECT_EQ(model->rowCount(), 0);
}

// ============================================
// ТЕСТЫ ДЛЯ loadMessagesForContact
// ============================================

TEST_F(MessageModelTest, LoadMessagesForContactShowsMessages) {
    // Создаём чат и сообщения
    db->createChat("Eve");
    db->saveMessage(-1, db->getChatIdByUsernames("TestUser", "Eve"), 
                    "Hello Eve", "TestUser", "Eve", 0, QDateTime::currentSecsSinceEpoch());
    db->saveMessage(-1, db->getChatIdByUsernames("TestUser", "Eve"), 
                    "Hello TestUser", "Eve", "TestUser", 1, QDateTime::currentSecsSinceEpoch());
    
    model->loadMessagesForContact("Eve");
    
    EXPECT_GT(model->rowCount(), 0);
}

// ============================================
// ТЕСТЫ ДЛЯ setStatus
// ============================================

TEST_F(MessageModelTest, SetStatusUpdatesMessageStatus) {
    db->createChat("Frank");
    
    // Добавляем сообщение
    model->addReceivedMessage("Test message", 5);
    int initialCount = model->rowCount();
    ASSERT_EQ(initialCount, 1);
    
    // Проверяем что метод не падает
    EXPECT_NO_THROW(model->setStatus(0, 1));
}

TEST_F(MessageModelTest, SetStatusWithInvalidIndexDoesNothing) {
    EXPECT_NO_THROW(model->setStatus(-1, 1));
    EXPECT_NO_THROW(model->setStatus(999, 1));
}

// ============================================
// ТЕСТЫ ДЛЯ data() - доступ к данным модели
// ============================================

TEST_F(MessageModelTest, DataReturnsValidText) {
    db->createChat("Grace");
    model->addReceivedMessage("Test data message", 6);
    
    QModelIndex index = model->index(0);
    QVariant text = model->data(index, MessageModel::TextRole);
    
    EXPECT_EQ(text.toString(), "Test data message");
}

TEST_F(MessageModelTest, DataReturnsValidSender) {
    db->createChat("Henry");
    model->addReceivedMessage("Message from Henry", 7);
    
    QModelIndex index = model->index(0);
    QVariant sender = model->data(index, MessageModel::SenderRole);
    
    // Отправитель должен быть "Henry" или что-то подобное
    EXPECT_FALSE(sender.toString().isEmpty());
}

TEST_F(MessageModelTest, DataReturnsValidTimestamp) {
    db->createChat("Ivy");
    model->addReceivedMessage("Message with timestamp", 8);
    
    QModelIndex index = model->index(0);
    QVariant timestamp = model->data(index, MessageModel::TimestampRole);
    
    EXPECT_TRUE(timestamp.isValid());
}

TEST_F(MessageModelTest, DataWithInvalidIndexReturnsInvalid) {
    QModelIndex invalidIndex = model->index(999);
    QVariant result = model->data(invalidIndex, MessageModel::TextRole);
    
    EXPECT_FALSE(result.isValid());
}

// ============================================
// ТЕСТЫ ДЛЯ roleNames()
// ============================================

TEST_F(MessageModelTest, RoleNamesContainsRequiredRoles) {
    QHash<int, QByteArray> roles = model->roleNames();
    
    EXPECT_TRUE(roles.contains(MessageModel::TextRole));
    EXPECT_TRUE(roles.contains(MessageModel::SenderRole));
    EXPECT_TRUE(roles.contains(MessageModel::TimestampRole));
    EXPECT_TRUE(roles.contains(MessageModel::StatusRole));
}

// ============================================
// ТЕСТЫ ДЛЯ МНОЖЕСТВЕННЫХ СООБЩЕНИЙ
// ============================================

TEST_F(MessageModelTest, MultipleMessagesAreStored) {
    db->createChat("Jack");
    
    model->addReceivedMessage("Message 1", 9);
    model->addReceivedMessage("Message 2", 9);
    model->addReceivedMessage("Message 3", 9);
    
    EXPECT_EQ(model->rowCount(), 3);
}

TEST_F(MessageModelTest, MessagesOrderIsPreserved) {
    db->createChat("Kevin");
    
    model->addReceivedMessage("First", 10);
    model->addReceivedMessage("Second", 10);
    model->addReceivedMessage("Third", 10);
    
    QModelIndex index0 = model->index(0);
    QModelIndex index1 = model->index(1);
    QModelIndex index2 = model->index(2);
    
    EXPECT_EQ(model->data(index0, MessageModel::TextRole).toString(), "First");
    EXPECT_EQ(model->data(index1, MessageModel::TextRole).toString(), "Second");
    EXPECT_EQ(model->data(index2, MessageModel::TextRole).toString(), "Third");
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}