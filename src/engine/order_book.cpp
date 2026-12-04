#include "engine/order_book.h"

std::vector<FilledOrder> OrderBook::processOrder(Order& order) {
    std::vector<FilledOrder> filled_orders;
    const auto recordFill = [&filled_orders](const Order& restingOrder, int quantity) {
        FilledOrder filled;
        filled.order_id = restingOrder.orderId();
        filled.client_order_id = restingOrder.clientOrderId();
        filled.price = restingOrder.price();
        filled.quantity = quantity;
        filled.side = restingOrder.side();
        filled_orders.push_back(filled);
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
    return filled_orders;
}