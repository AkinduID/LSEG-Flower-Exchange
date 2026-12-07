#include <gtest/gtest.h>
#include "util/utils.h"
#include "domain/order.h"

TEST(UtilsTest, ValidateOrder) {
    const Order validOrder("ord1", "cl1", "Rose", OrderSide::Buy, 10.0, 20);
    EXPECT_TRUE(Utils::validateOrder(validOrder).empty());

    const Order invalidOrder("ord2", "cl2", "Invalid", OrderSide::Buy, 10.0, 20);
    EXPECT_EQ(Utils::validateOrder(invalidOrder), "Invalid Instrument");
}
