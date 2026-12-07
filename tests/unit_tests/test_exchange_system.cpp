#include <gtest/gtest.h>
#include <map>
#include <string>
#include <vector>

#include "core/exchange_system.h"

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

TEST(ExchangeSystemTest, GenerateOrderIdUnique) {
    ExchangeSystem exchange;
    const std::string firstId = exchange.generateOrderId();
    const std::string secondId = exchange.generateOrderId();
    EXPECT_NE(firstId, secondId);
}

TEST(ExchangeSystemTest, ProcessValidAndInvalidOrders) {
    ExchangeSystem exchange;
    const InputOrder validOrder = makeInputOrder("cl1", "Rose", 2, 10.5, 100);
    const InputOrder invalidOrder = makeInputOrder("cl2", "Invalid", 2, 10.5, 100);
    const std::vector<InputOrder> orders = {validOrder, invalidOrder};

    exchange.processOrders(orders);

    ASSERT_GE(exchange.reports().size(), 2);
    bool foundReject = false;
    bool foundNew = false;
    for (const auto& report : exchange.reports()) {
        foundReject = foundReject || report.status() == OrderStatus::Rejected;
        foundNew = foundNew || report.status() == OrderStatus::New;
    }
    EXPECT_TRUE(foundReject);
    EXPECT_TRUE(foundNew);
}

TEST(ExchangeSystemTest, ValidatesOrderSizeBoundsAndIncrement) {
    ExchangeSystem exchange;
    const std::vector<InputOrder> orders = {
        makeInputOrder("min-valid", "Rose", 1, 10.0, 10),
        makeInputOrder("below-min", "Rose", 1, 10.0, 9),
        makeInputOrder("max-valid", "Rose", 1, 10.0, 990),
        makeInputOrder("max-exclusive", "Rose", 1, 10.0, 1000),
        makeInputOrder("wrong-increment", "Rose", 1, 10.0, 15)
    };

    exchange.processOrders(orders);

    std::map<std::string, OrderStatus> statusByClientOrderId;
    for (const auto& report : exchange.reports()) {
        statusByClientOrderId[report.clientOrderId()] = report.status();
    }

    EXPECT_EQ(statusByClientOrderId["min-valid"], OrderStatus::New);
    EXPECT_EQ(statusByClientOrderId["below-min"], OrderStatus::Rejected);
    EXPECT_EQ(statusByClientOrderId["max-valid"], OrderStatus::New);
    EXPECT_EQ(statusByClientOrderId["max-exclusive"], OrderStatus::Rejected);
    EXPECT_EQ(statusByClientOrderId["wrong-increment"], OrderStatus::Rejected);
}

TEST(ExchangeSystemTest, ValidateOrderReturnsReasonOrEmptyString) {
    ExchangeSystem exchange;
    const Order validOrder("o1", "c1", "Rose", OrderSide::Buy, 10.0, 10);
    const Order invalidOrder("o2", "c2", "Invalid", OrderSide::Buy, 10.0, 10);

    EXPECT_TRUE(exchange.validateOrder(validOrder).empty());
    EXPECT_EQ(exchange.validateOrder(invalidOrder), "Invalid Instrument");
}
