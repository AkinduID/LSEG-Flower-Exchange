#pragma once

#include <list>
#include <map>

#include "domain/order.h"

/**
 * @class OrderBookSide
 * @brief Represents one side (buy or sell) of an order book, managing orders at each price level.
 */
template <typename PriceCompare>
class OrderBookSide {
private:
    std::map<double, std::list<Order>, PriceCompare> orders_; ///< Best price is always at the beginning

public:

    /**
     * @brief Returns the orders in the order book side.
     *
     * @return The orders in the order book side.
     */
    const std::map<double, std::list<Order>, PriceCompare>& getOrders() const {
        return orders_;
    }

    std::list<Order>& getBestPriceLevelOrders() {
        return orders_.begin()->second;
    }

    /**
     * @brief Inserts an order into the order book side.
     *
     * @param order The order to insert.
     */
    void insertOrder(const Order& order) {
        orders_[order.price()].push_back(order);
    }

    void erasePriceLevel(double price) {
        orders_.erase(price);
    }
};

