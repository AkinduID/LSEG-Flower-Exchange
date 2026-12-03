#include <gtest/gtest.h>
#include "../include/OrderBook.h"

TEST(OrderBookTest, DefaultConstructor) {
    OrderBook ob;
    // Add checks for default state
}

TEST(OrderBookTest, AddOrderAndMatch) {
    OrderBook ob;
    Order buyOrder("b1", "buy-client", "Rose", OrderSide::Buy, 100, 50);
    ob.processOrder(buyOrder);
    EXPECT_EQ(ob.buy_side.orders.size(), 1);
    Order sellOrder("s1", "sell-client", "Rose", OrderSide::Sell, 100, 50);
    ob.processOrder(sellOrder);
    EXPECT_EQ(ob.buy_side.orders.size(), 0);
    EXPECT_EQ(ob.sell_side.orders.size(), 0);
    EXPECT_EQ(ob.filled_orders.size(), 1);
}

// Add more OrderBook tests here
