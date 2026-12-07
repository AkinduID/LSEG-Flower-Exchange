#include <gtest/gtest.h>
#include "engine/order_book.h"

TEST(OrderBookTest, DefaultConstructor) {
    OrderBook ob;
    // Add checks for default state
}

TEST(OrderBookTest, insertOrderAndMatch) {
    OrderBook ob;
    Order buyOrder("b1", "buy-client", "Rose", OrderSide::Buy, 100, 50);
    EXPECT_TRUE(ob.processOrder(buyOrder).empty());
    EXPECT_EQ(ob.getBuySide().getOrders().size(), 1);
    Order sellOrder("s1", "sell-client", "Rose", OrderSide::Sell, 100, 50);
    const auto fills = ob.processOrder(sellOrder);
    EXPECT_EQ(ob.getBuySide().getOrders().size(), 0);
    EXPECT_EQ(ob.getSellSide().getOrders().size(), 0);
    ASSERT_EQ(fills.size(), 1);
    EXPECT_EQ(fills.front().order_id, "b1");
    EXPECT_EQ(fills.front().quantity, 50);
}

TEST(OrderBookTest, TemplateOrdersSidesByBestPriceAndPreservesTimePriority) {
    OrderBook ob;
    Order lowerBuy("b1", "buy-client-1", "Rose", OrderSide::Buy, 90, 10);
    Order higherBuy("b2", "buy-client-2", "Rose", OrderSide::Buy, 91, 10);
    Order firstAtPrice("b3", "buy-client-3", "Rose", OrderSide::Buy, 91, 10);
    Order higherSell("s1", "sell-client-1", "Rose", OrderSide::Sell, 104, 10);
    Order lowerSell("s2", "sell-client-2", "Rose", OrderSide::Sell, 102, 10);

    ob.processOrder(lowerBuy);
    ob.processOrder(higherBuy);
    ob.processOrder(firstAtPrice);
    ob.processOrder(higherSell);
    ob.processOrder(lowerSell);

    ASSERT_FALSE(ob.getBuySide().getOrders().empty());
    EXPECT_EQ(ob.getBuySide().getOrders().begin()->first, 91);
    EXPECT_EQ(ob.getBuySide().getOrders().begin()->second.front().orderId(), "b2");
    ASSERT_FALSE(ob.getSellSide().getOrders().empty());
    EXPECT_EQ(ob.getSellSide().getOrders().begin()->first, 102);
}

TEST(OrderBookTest, EachProcessOrderReturnsOnlyItsOwnFills) {
    OrderBook ob;
    Order firstBuy("b1", "buy-client-1", "Rose", OrderSide::Buy, 100, 10);
    Order firstSell("s1", "sell-client-1", "Rose", OrderSide::Sell, 100, 10);
    Order secondBuy("b2", "buy-client-2", "Rose", OrderSide::Buy, 90, 10);
    Order secondSell("s2", "sell-client-2", "Rose", OrderSide::Sell, 90, 10);

    EXPECT_TRUE(ob.processOrder(firstBuy).empty());
    const auto firstFills = ob.processOrder(firstSell);
    ASSERT_EQ(firstFills.size(), 1);
    EXPECT_EQ(firstFills.front().order_id, "b1");

    EXPECT_TRUE(ob.processOrder(secondBuy).empty());
    const auto secondFills = ob.processOrder(secondSell);
    ASSERT_EQ(secondFills.size(), 1);
    EXPECT_EQ(secondFills.front().order_id, "b2");
}
