#include <gtest/gtest.h>
#include <stdexcept>
#include "engine/order.h"

TEST(OrderTest, ParameterizedConstructor) {
    Order order("ord1", "cl1", "Rose", OrderSide::Buy, 10.5, 100);
    EXPECT_EQ(order.orderId(), "ord1");
    EXPECT_EQ(order.clientOrderId(), "cl1");
    EXPECT_EQ(order.instrument(), "Rose");
    EXPECT_EQ(order.side(), OrderSide::Buy);
    EXPECT_EQ(order.price(), 10.5);
    EXPECT_EQ(order.remaining(), 100);
}

TEST(OrderTest, FillUpdatesRemainingAndRejectsInvalidQuantity) {
    Order order("ord1", "cl1", "Rose", OrderSide::Buy, 10.5, 100);

    order.fill(40);
    EXPECT_EQ(order.remaining(), 60);
    EXPECT_FALSE(order.isFilled());

    EXPECT_THROW(order.fill(0), std::invalid_argument);
    EXPECT_THROW(order.fill(61), std::invalid_argument);
    EXPECT_EQ(order.remaining(), 60);

    order.fill(60);
    EXPECT_TRUE(order.isFilled());
}

// Add more Order tests here
