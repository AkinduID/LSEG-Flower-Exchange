#include <gtest/gtest.h>
#include "engine/exchange_system.h"
#include "util/utils.h"

TEST(ExchangeSystemTest, DefaultConstructor) {
    ExchangeSystem es;
    // Add checks for default state
}

TEST(ExchangeSystemTest, ProcessValidAndInvalidOrders) {
    ExchangeSystem es;
    InputOrder validOrder("cl1", "Rose", 2, 10.5, 100);
    InputOrder invalidOrder("cl2", "Invalid", 2, 10.5, 100);
    std::vector<InputOrder> orders = {validOrder, invalidOrder};
    es.processOrders(orders);
    // Should have at least one report for valid and one for invalid
    EXPECT_GE(es.reports().size(), 2);
    bool foundReject = false, foundNew = false;
    for (const auto& r : es.reports()) {
        if (r.status == OrderStatus::Rejected) foundReject = true;
        if (r.status == OrderStatus::New) foundNew = true;
    }
    EXPECT_TRUE(foundReject);
    EXPECT_TRUE(foundNew);
}

TEST(ExchangeSystemTest, ValidatesOrderSizeBoundsAndIncrement) {
    ExchangeSystem es;
    const std::vector<InputOrder> orders = {
        InputOrder("min-valid", "Rose", 1, 10.0, 10),
        InputOrder("below-min", "Rose", 1, 10.0, 9),
        InputOrder("max-valid", "Rose", 1, 10.0, 990),
        InputOrder("max-exclusive", "Rose", 1, 10.0, 1000),
        InputOrder("wrong-increment", "Rose", 1, 10.0, 15)
    };

    es.processOrders(orders);

    std::map<std::string, OrderStatus> statusByClientOrderId;
    for (const auto& report : es.reports()) {
        statusByClientOrderId[report.client_order_id] = report.status;
    }

    EXPECT_EQ(statusByClientOrderId["min-valid"], OrderStatus::New);
    EXPECT_EQ(statusByClientOrderId["below-min"], OrderStatus::Rejected);
    EXPECT_EQ(statusByClientOrderId["max-valid"], OrderStatus::New);
    EXPECT_EQ(statusByClientOrderId["max-exclusive"], OrderStatus::Rejected);
    EXPECT_EQ(statusByClientOrderId["wrong-increment"], OrderStatus::Rejected);
}

TEST(ExchangeSystemTest, ValidateOrderReturnsReasonOrEmptyString) {
    const Order validOrder("o1", "c1", "Rose", OrderSide::Buy, 10.0, 10);
    const Order invalidOrder("o2", "c2", "Invalid", OrderSide::Buy, 10.0, 10);

    EXPECT_TRUE(validateOrder(validOrder).empty());
    EXPECT_EQ(validateOrder(invalidOrder), "Invalid Instrument");
}
