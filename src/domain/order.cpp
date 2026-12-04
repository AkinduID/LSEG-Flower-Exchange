#include "domain/order.h"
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

Order Order::InputToOrder(const InputOrder& input, std::string orderId) {
    OrderSide side = static_cast<OrderSide>(0);
    if (input.side == 1) side = OrderSide::Buy;
    else if (input.side == 2) side = OrderSide::Sell;
    return Order(std::move(orderId), input.client_order_id, input.instrument,
        side, input.price, input.quantity);
}