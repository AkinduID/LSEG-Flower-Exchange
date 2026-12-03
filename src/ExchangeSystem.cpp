#include "../include/ExchangeSystem.h"
#include "../include/Order.h"
#include "../include/Utils.h"
#include "../include/ExecutionReport.h"

#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>
#include <iomanip>
#include <chrono>

using namespace std;

void ExchangeSystem::processOrders(const std::vector<InputOrder>& inputOrders) {
    for (const auto& inputOrder : inputOrders) {
        Order order = Utils::convertInputOrderToOrder(inputOrder, Utils::generateOrderId());
        string reason;
        if (!Utils::validateOrder(order, reason)) {
            ExecutionReport r = ExecutionReport::createRejectReport(order, inputOrder, order.instrument(), reason);
            reports.push_back(r);
            continue;
        }
        int originalQuantity = order.remaining();
        order_books[order.instrument()].clearFilledOrders();
        order_books[order.instrument()].processOrder(order);
        for (const auto& filled : order_books[order.instrument()].filled_orders) {
            reports.push_back(ExecutionReport::createFillReport(filled, order.instrument(), filled.side, filled.price, filled.quantity));
            reports.push_back(ExecutionReport::createAggressorReport(order, order.instrument(), filled.price, filled.quantity, order.isFilled() ? OrderStatus::Fill : OrderStatus::Pfill));
        }
        if (order.remaining() > 0 && order.remaining() == originalQuantity) {
            reports.push_back(ExecutionReport::createNewReport(order, order.instrument()));
        }
    }
}

