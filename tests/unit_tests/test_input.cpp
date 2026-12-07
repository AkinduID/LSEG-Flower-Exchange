#include <gtest/gtest.h>

#include "input/input.h"

#include <cstdio>
#include <fstream>

TEST(InputTest, ReadOrdersFromEmptyFile) {
    const char* fileName = "test_empty.csv";
    {
        std::ofstream file(fileName);
        file << "ClientOrderId,Instrument,Side,Quantity,Price\n";
    }

    const auto orders = input::readOrdersFromFile(fileName);
    EXPECT_TRUE(orders.empty());
    std::remove(fileName);
}
