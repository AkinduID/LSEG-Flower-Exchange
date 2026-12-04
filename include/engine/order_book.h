#pragma once

#include "engine/order_book_side.h"
#include <vector>
#include <functional>


/** Structure to track filled orders. */
struct FilledOrder {
    std::string order_id;        // Order ID
    std::string client_order_id; // Client order ID
    double price;                // Fill price
    int quantity;                // Fill quantity
    OrderSide side;              // 1 = Buy, 2 = Sell
};

/**
 * @class OrderBook
 * @brief Represents the order book for a single instrument, with buy and sell sides.
 */
class OrderBook {
private:
    OrderBookSide<std::greater<double>> buy_side_; // Buy side of the book, highest price first
    OrderBookSide<std::less<double>> sell_side_;   // Sell side of the book, lowest price first

public:
    const OrderBookSide<std::greater<double>>& getBuySide() const { return buy_side_; }
    const OrderBookSide<std::less<double>>& getSellSide() const { return sell_side_; }

    /** Process an order (match or add to book). */
    std::vector<FilledOrder> processOrder(Order& order);
};
