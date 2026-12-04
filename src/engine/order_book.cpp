#include "engine/order_book.h"

void OrderBook::processOrder(Order& order) {
    const auto recordFill = [this](const Order& restingOrder, int quantity) {
        FilledOrder filled;
        filled.order_id = restingOrder.orderId();
        filled.client_order_id = restingOrder.clientOrderId();
        filled.price = restingOrder.price();
        filled.quantity = quantity;
        filled.side = restingOrder.side();
        filled_orders_.push_back(filled);
    };

    if (order.side() == OrderSide::Buy) {
        buy_side_.matchOrder(order, sell_side_, recordFill);

        if (order.remaining() > 0) {
            buy_side_.addOrder(order);
        }
    } else {
        sell_side_.matchOrder(order, buy_side_, recordFill);

        if (order.remaining() > 0) {
            sell_side_.addOrder(order);
        }
    }
}