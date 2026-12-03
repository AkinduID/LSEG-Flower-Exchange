#include <gtest/gtest.h>
#include <stdexcept>
#include "../include/Order.h"

TEST(OrderTest, DefaultConstructor) {
    Order order;
    EXPECT_EQ(order.orderId(), "");
    EXPECT_EQ(order.remaining(), 0);
    EXPECT_EQ(order.price(), 0.0);
    // Add more checks as needed
}

TEST(OrderTest, ParameterizedConstructor) {
    Order order("ord1", "cl1", "Rose", OrderSide::Buy, 10.5, 100);
    EXPECT_EQ(order.orderId(), "ord1");
    EXPECT_EQ(order.clientOrderId(), "cl1");
    EXPECT_EQ(order.instrument(), "Rose");
    EXPECT_EQ(order.side(), OrderSide::Buy);
    EXPECT_EQ(order.price(), 10.5);
    EXPECT_EQ(order.remaining(), 100);
}

TEST(OrderTest, EqualityOperator) {
    Order o1("ord1", "cl1", "Rose", OrderSide::Buy, 10.5, 100);
    Order o2("ord2", "cl1", "Rose", OrderSide::Sell, 11.0, 200);
    EXPECT_TRUE(o1 == o2);
    Order o3("ord3", "cl2", "Rose", OrderSide::Buy, 10.5, 100);
    EXPECT_FALSE(o1 == o3);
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
