#include <gtest/gtest.h>
#include "packetparser.h"

class PacketParserTest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {
    }
};

TEST_F(PacketParserTest, ParseErrorResponse) {
    QByteArray data = "400:Bad Request\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_TRUE(response->isError);
    EXPECT_EQ(response->code, 400);
    EXPECT_EQ(response->message, "Bad Request");
}

TEST_F(PacketParserTest, IsResponseDetection) {
    QByteArray responseData = "200:online userID:123\n";
    EXPECT_TRUE(PacketParser::isResponse(responseData));
    
    QByteArray commandData = "MESS\tAlice\tHello";
    EXPECT_FALSE(PacketParser::isResponse(commandData));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}