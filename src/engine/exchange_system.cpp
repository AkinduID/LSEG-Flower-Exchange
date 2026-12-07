#include "engine/exchange_system.h"
#include "engine/order.h"
#include "engine/execution_report.h"

#include <algorithm>
#include <array>
#include <string>
#include <vector>

namespace {
const std::array<std::string, 5> VALID_INSTRUMENTS = {{
    "Rose", "Lavender", "Lotus", "Tulip", "Orchid"
}};

constexpr int MIN_ORDER_SIZE = 10;
constexpr int MAX_ORDER_SIZE_EXCLUSIVE = 1000;
constexpr int ORDER_SIZE_INCREMENT = 10;
constexpr double MIN_VALID_ORDER_PRICE = 0.0;
}

void ExchangeSystem::processOrders(const std::vector<InputOrder>& inputOrders) {
    for (const auto& inputOrder : inputOrders) {
        Order order = Order::InputToOrder(inputOrder, generateOrderId());
        const std::string reason = validateOrder(order);
        if (!reason.empty()) {
            ExecReport r = ExecReport::createRejectReport(order, inputOrder, order.instrument(), reason);
            reports_.push_back(r);
            continue;
        }
        int originalQuantity = order.remaining();
        const std::vector<FilledOrder> filledOrders =
            order_books_[order.instrument()].processOrder(order);
        for (const auto& filled : filledOrders) {
            reports_.push_back(ExecReport::createFillReport(filled, order.instrument(), filled.side, filled.price, filled.quantity));
            reports_.push_back(ExecReport::createAggressorReport(order, order.instrument(), filled.price, filled.quantity, order.isFilled() ? OrderStatus::Fill : OrderStatus::Pfill));
        }
        if (order.remaining() > 0 && order.remaining() == originalQuantity) {
            reports_.push_back(ExecReport::createNewReport(order, order.instrument()));
        }
    }
}

std::string ExchangeSystem::generateOrderId() {
    static int counter = 1;
    return "ord" + std::to_string(counter++);
}

std::string ExchangeSystem::validateOrder(const Order& order) {
    const auto validInstrument = std::find(
        VALID_INSTRUMENTS.begin(),
        VALID_INSTRUMENTS.end(),
        order.instrument()
    );
    if (validInstrument == VALID_INSTRUMENTS.end()) {
        return "Invalid Instrument";
    }

    if (order.side() != OrderSide::Buy && order.side() != OrderSide::Sell) {
        return "Invalid Side";
    }

    if (order.remaining() < MIN_ORDER_SIZE ||
        order.remaining() >= MAX_ORDER_SIZE_EXCLUSIVE ||
        order.remaining() % ORDER_SIZE_INCREMENT != 0
    ) {
        return "Invalid Size";
    }

    if (order.price() <= MIN_VALID_ORDER_PRICE) {
        return "Invalid Price";
    }

    return {};
}