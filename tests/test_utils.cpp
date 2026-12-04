#include <gtest/gtest.h>
#include "util/utils.h"
#include "domain/order.h"

TEST(UtilsTest, GetStatusText) {
    EXPECT_EQ(Utils::getStatusText(OrderStatus::New), "New");
    EXPECT_EQ(Utils::getStatusText(OrderStatus::Rejected), "Rejected");
    EXPECT_EQ(Utils::getStatusText(OrderStatus::Fill), "Fill");
    EXPECT_EQ(Utils::getStatusText(OrderStatus::Pfill), "Pfill");
    EXPECT_EQ(Utils::getStatusText(static_cast<OrderStatus>(99)), "Unknown");
}

TEST(UtilsTest, GenerateOrderIdUnique) {
    std::string id1 = Utils::generateOrderId();
    std::string id2 = Utils::generateOrderId();
    EXPECT_NE(id1, id2);
}

TEST(UtilsTest, ValidateOrder) {
    const Order validOrder("ord1", "cl1", "Rose", OrderSide::Buy, 10.0, 20);
    EXPECT_TRUE(Utils::validateOrder(validOrder).empty());

    const Order invalidOrder("ord2", "cl2", "Invalid", OrderSide::Buy, 10.0, 20);
    EXPECT_EQ(Utils::validateOrder(invalidOrder), "Invalid Instrument");
}
