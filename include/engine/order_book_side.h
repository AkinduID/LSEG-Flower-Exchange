#pragma once

#include <algorithm>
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
    std::map<double, std::list<Order>, PriceCompare> orders_; // Best price is always at the beginning

public:

    /** Returns the orders in the order book side. */
    const std::map<double, std::list<Order>, PriceCompare>& getOrders() const {
        return orders_;
    }

    std::list<Order>& getBestPriceLevelOrders() {
        return orders_.begin()->second;
    }

    /** Inserts an order into the order book side. */
    void insertOrder(const Order& order) {
        orders_[order.price()].push_back(order);
    }

    void erasePriceLevel(double price) {
        orders_.erase(price);
    }

    void addOrder(const Order& order) {
        insertOrder(order);
    }

    template <typename OppositeCompare>
    bool isMatchingOrder(const Order& order,
                         const OrderBookSide<OppositeCompare>& oppositeSide) const {
        const auto& oppositeOrders = oppositeSide.getOrders();
        if (oppositeOrders.empty()) {
            return false;
        }

        if (order.side() == OrderSide::Buy) {
            return oppositeOrders.begin()->first <= order.price();
        }
        return oppositeOrders.begin()->first >= order.price();
    }

    template <typename OppositeCompare, typename FillHandler>
    void matchOrder(Order& order,
                    OrderBookSide<OppositeCompare>& oppositeSide,
                    FillHandler onFill) {
        while (order.remaining() > 0 && isMatchingOrder(order, oppositeSide)) {
            const double price = oppositeSide.getOrders().begin()->first;
            auto& restingOrders = oppositeSide.getBestPriceLevelOrders();
            auto restingOrder = restingOrders.begin();
            const int tradedQuantity =
                std::min(order.remaining(), restingOrder->remaining());

            onFill(*restingOrder, tradedQuantity);
            order.fill(tradedQuantity);
            restingOrder->fill(tradedQuantity);

            if (restingOrder->isFilled()) {
                restingOrders.erase(restingOrder);
            }
            if (restingOrders.empty()) {
                oppositeSide.erasePriceLevel(price);
            }
        }
    }
};

