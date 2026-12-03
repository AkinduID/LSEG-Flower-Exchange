#include "../include/Order.h"
#include <stdexcept>
#include <utility>

void Order::fill(int quantity) {
    if (quantity <= 0 || quantity > remaining_) {
        throw std::invalid_argument("Fill quantity must be positive and no greater than the remaining quantity");
    }
    remaining_ -= quantity;
}

Order::Order(std::string orderId, std::string clientOrderId, std::string instrument,
    OrderSide side, double price, int quantity)
    : order_id_(std::move(orderId)),
      client_order_id_(std::move(clientOrderId)),
      instrument_(std::move(instrument)),
      side_(side),
      price_(price),
      remaining_(quantity) {}

bool Order::operator==(const Order& other) const {
    return client_order_id_ == other.client_order_id_;
}