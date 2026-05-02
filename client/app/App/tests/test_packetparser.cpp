#include <gtest/gtest.h>
#include "packetparser.h"

class PacketParserTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Инициализация перед каждым тестом
    }

    void TearDown() override {
        // Очистка после каждого теста
    }
};

TEST_F(PacketParserTest, ParseLoginResponse) {
    // Данные, которые пришли бы от сервера при успешном логине
    QByteArray data = "230:logged in userID:123\n";
    
    // Парсим ответ
    auto response = PacketParser::parseCode(data);
    
    // Проверяем, что это не ошибка
    EXPECT_FALSE(response->isError);
    
    // Проверяем код ответа (230 = успешный логин)
    EXPECT_EQ(response->code, 230);
    
    // Проверяем сообщение
    EXPECT_EQ(response->message, "logged in");
    
    // Приводим к конкретному типу LoginResponse
    auto loginResp = response.staticCast<LoginResponse>();
    
    // Проверяем, что userID извлечён правильно
    EXPECT_EQ(loginResp->userID, 123);
}

TEST_F(PacketParserTest, ParseLoginResponseWithDifferentUserId) {
    // Тест с другим ID пользователя
    QByteArray data = "230:logged in userID:456\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 230);
    
    auto loginResp = response.staticCast<LoginResponse>();
    EXPECT_EQ(loginResp->userID, 456);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}