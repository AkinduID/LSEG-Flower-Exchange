#pragma once

#include "engine/order_book_side.h"
#include <vector>
#include <functional>


/**
 * @struct FilledOrder
 * @brief Structure to track filled orders.
 */
struct FilledOrder {
    std::string order_id;       ///< Order ID
    std::string client_order_id; ///< Client order ID
    double price;               ///< Fill price
    int quantity;               ///< Fill quantity
    OrderSide side;             ///< 1 = Buy, 2 = Sell
};

/**
 * @class OrderBook
 * @brief Represents the order book for a single instrument, with buy and sell sides.
 */
class OrderBook {
private:
    OrderBookSide<std::greater<double>> buy_side_; ///< Buy side of the book, highest price first
    OrderBookSide<std::less<double>> sell_side_; ///< Sell side of the book, lowest price first
    std::vector<FilledOrder> filled_orders_;  ///< Track orders that got filled

    /**
     * @brief Check if an order can be matched.
     */
    bool isMatchingOrder(const Order& order);
    /**
     * @brief Match an order with the opposite side.
     */
    void matchOrder(Order& order);
    /**
     * @brief Add an order to the appropriate side.
     */
    void addOrder(const Order& order);

public:

    const OrderBookSide<std::greater<double>>& getBuySide() const { return buy_side_; }
    const OrderBookSide<std::less<double>>& getSellSide() const { return sell_side_; }
    const std::vector<FilledOrder>& getFilledOrders() const { return filled_orders_; }

    /**
     * @brief Process an order (match or add to book).
     * @param order The order to process.
     */
    void processOrder(Order& order);

    /**
     * @brief Print the current state of the order book.
     * @param instrument The instrument name.
     */
    void printOrderBook(const std::string& instrument) const;

    /**
     * @brief Clear the filled orders vector.
     */
    void clearFilledOrders() { filled_orders_.clear(); }
};
