#include "engine/exchange_system.h"
#include "domain/order.h"
#include "domain/execution_report.h"
#include "engine/validate_order.h"

#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>
#include <iomanip>
#include <chrono>

using namespace std;

void ExchangeSystem::processOrders(const std::vector<InputOrder>& inputOrders) {
    for (const auto& inputOrder : inputOrders) {
        Order order = Order::InputToOrder(inputOrder, generateOrderId());
        const std::string reason = validateOrder(order);
        if (!reason.empty()) {
            ExecutionReport r = ExecutionReport::createRejectReport(order, inputOrder, order.instrument(), reason);
            reports_.push_back(r);
            continue;
        }
        int originalQuantity = order.remaining();
        const std::vector<FilledOrder> filledOrders =
            order_books_[order.instrument()].processOrder(order);
        for (const auto& filled : filledOrders) {
            reports_.push_back(ExecutionReport::createFillReport(filled, order.instrument(), filled.side, filled.price, filled.quantity));
            reports_.push_back(ExecutionReport::createAggressorReport(order, order.instrument(), filled.price, filled.quantity, order.isFilled() ? OrderStatus::Fill : OrderStatus::Pfill));
        }
        if (order.remaining() > 0 && order.remaining() == originalQuantity) {
            reports_.push_back(ExecutionReport::createNewReport(order, order.instrument()));
        }
    }
}

std::string ExchangeSystem::generateOrderId() {
    static int counter = 1;
    return "ord" + std::to_string(counter++);
}

