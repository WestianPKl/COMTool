#include <gtest/gtest.h>
#include <vector>
#include <cstdint>

TEST(BasicTest, Addition)
{
    int result = 2 + 3;

    EXPECT_EQ(result, 5);
}

TEST(BasicTest, BufferSize)
{
    std::vector<uint8_t> buffer = {1, 2, 3};

    EXPECT_EQ(buffer.size(), 3U);
    EXPECT_FALSE(buffer.empty());
}

TEST(BasicTest, EmptyBuffer)
{
    std::vector<uint8_t> buffer;

    EXPECT_TRUE(buffer.empty());
}