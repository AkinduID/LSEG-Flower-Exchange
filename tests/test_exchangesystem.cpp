#include <gtest/gtest.h>
#include "engine/exchange_system.h"

namespace {
InputOrder makeInputOrder(const std::string& clientOrderId,
                          const std::string& instrument,
                          int side,
                          double price,
                          int quantity) {
    InputOrder order;
    order.client_order_id = clientOrderId;
    order.instrument = instrument;
    order.side = side;
    order.price = price;
    order.quantity = quantity;
    return order;
}
}

TEST(ExchangeSystemTest, DefaultConstructor) {
    ExchangeSystem es;
    // Add checks for default state
}

TEST(ExchangeSystemTest, GenerateOrderIdUnique) {
    ExchangeSystem es;
    const std::string firstId = es.generateOrderId();
    const std::string secondId = es.generateOrderId();
    EXPECT_NE(firstId, secondId);
}

TEST(ExchangeSystemTest, ProcessValidAndInvalidOrders) {
    ExchangeSystem es;
    InputOrder validOrder = makeInputOrder("cl1", "Rose", 2, 10.5, 100);
    InputOrder invalidOrder = makeInputOrder("cl2", "Invalid", 2, 10.5, 100);
    std::vector<InputOrder> orders = {validOrder, invalidOrder};
    es.processOrders(orders);
    // Should have at least one report for valid and one for invalid
    EXPECT_GE(es.reports().size(), 2);
    bool foundReject = false, foundNew = false;
    for (const auto& r : es.reports()) {
        if (r.status() == OrderStatus::Rejected) foundReject = true;
        if (r.status() == OrderStatus::New) foundNew = true;
    }
    EXPECT_TRUE(foundReject);
    EXPECT_TRUE(foundNew);
}

TEST(ExchangeSystemTest, ValidatesOrderSizeBoundsAndIncrement) {
    ExchangeSystem es;
    const std::vector<InputOrder> orders = {
        makeInputOrder("min-valid", "Rose", 1, 10.0, 10),
        makeInputOrder("below-min", "Rose", 1, 10.0, 9),
        makeInputOrder("max-valid", "Rose", 1, 10.0, 990),
        makeInputOrder("max-exclusive", "Rose", 1, 10.0, 1000),
        makeInputOrder("wrong-increment", "Rose", 1, 10.0, 15)
    };

    es.processOrders(orders);

    std::map<std::string, OrderStatus> statusByClientOrderId;
    for (const auto& report : es.reports()) {
        statusByClientOrderId[report.clientOrderId()] = report.status();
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
    ExchangeSystem exchange;

    EXPECT_TRUE(exchange.validateOrder(validOrder).empty());
    EXPECT_EQ(exchange.validateOrder(invalidOrder), "Invalid Instrument");
}
