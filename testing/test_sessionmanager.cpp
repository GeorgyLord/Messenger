#include <gtest/gtest.h>
#include "sessionmanager.h"

class SessionManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Очищаем состояние перед каждым тестом
        SessionManager::instance()->logout();
    }

    void TearDown() override {
        // Очищаем после каждого теста
        SessionManager::instance()->logout();
    }
};

// Тест 1: Начальное состояние (не авторизован)
TEST_F(SessionManagerTest, InitialState) {
    SessionManager* session = SessionManager::instance();
    
    EXPECT_FALSE(session->isLoggedIn());
    EXPECT_EQ(session->userId(), -1);
    EXPECT_EQ(session->username(), "");
}

// Тест 2: Успешный вход
TEST_F(SessionManagerTest, LoginSuccess) {
    SessionManager* session = SessionManager::instance();
    
    session->login(123, "TestUser");
    
    EXPECT_TRUE(session->isLoggedIn());
    EXPECT_EQ(session->userId(), 123);
    EXPECT_EQ(session->username(), "TestUser");
}

// Тест 3: Выход из аккаунта
TEST_F(SessionManagerTest, Logout) {
    SessionManager* session = SessionManager::instance();
    
    session->login(456, "AnotherUser");
    ASSERT_TRUE(session->isLoggedIn());
    
    session->logout();
    
    EXPECT_FALSE(session->isLoggedIn());
    EXPECT_EQ(session->userId(), -1);
    EXPECT_EQ(session->username(), "");
}

// Тест 4: Повторный вход (старые данные заменяются)
TEST_F(SessionManagerTest, Relogin) {
    SessionManager* session = SessionManager::instance();
    
    session->login(111, "FirstUser");
    EXPECT_EQ(session->userId(), 111);
    EXPECT_EQ(session->username(), "FirstUser");
    
    session->login(222, "SecondUser");
    EXPECT_EQ(session->userId(), 222);
    EXPECT_EQ(session->username(), "SecondUser");
}

// Тест 5: logout() после повторного входа
TEST_F(SessionManagerTest, LogoutAfterRelogin) {
    SessionManager* session = SessionManager::instance();
    
    session->login(111, "User1");
    session->login(222, "User2");
    session->logout();
    
    EXPECT_FALSE(session->isLoggedIn());
    EXPECT_EQ(session->userId(), -1);
    EXPECT_EQ(session->username(), "");
}

// Тест 6: Пустое имя при логине
TEST_F(SessionManagerTest, LoginWithEmptyName) {
    SessionManager* session = SessionManager::instance();
    
    session->login(789, "");
    
    EXPECT_TRUE(session->isLoggedIn());
    EXPECT_EQ(session->userId(), 789);
    EXPECT_EQ(session->username(), "");
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}