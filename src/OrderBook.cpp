#include "./../include/OrderBook.h"
#include <algorithm>
#include <list>
#include <iostream>
#include <iomanip>

void OrderBook::printOrderBook(const std::string& instrument) const {

    std::cout << "\n=============================\n";
    std::cout << "OrderBook : " << instrument << "\n";
    std::cout << "=============================\n";

    std::cout << std::left
              << std::setw(12) << "OrderID"
              << std::setw(10) << "Qty"
              << std::setw(12) << "Price"
              << " | "
              << std::setw(12) << "Price"
              << std::setw(10) << "Qty"
              << std::setw(12) << "OrderID"
              << "\n";

    std::cout << "-----------------------------------------------------------\n";

    // Buy side (descending prices)
    auto buyIt = buy_side.orders.rbegin();
    // Sell side (ascending prices)
    auto sellIt = sell_side.orders.begin();

    // Secondary iterators for the lists at each price level
    auto buyListIt = (buyIt != buy_side.orders.rend()) ? buyIt->second.begin() : list<Order>::iterator();
    auto sellListIt = (sellIt != sell_side.orders.end()) ? sellIt->second.begin() : list<Order>::iterator();

    while (buyIt != buy_side.orders.rend() || sellIt != sell_side.orders.end()) {

        // BUY SIDE
        if (buyIt != buy_side.orders.rend()) {
            std::cout << std::left << std::setw(12) << buyListIt->orderId();
            std::cout << std::right << std::setw(10) << buyListIt->remaining();
            std::cout << std::right << std::setw(12) << std::fixed << std::setprecision(2) << buyListIt->price();
            
            ++buyListIt;
            if (buyListIt == buyIt->second.end()) {
                ++buyIt;
                if (buyIt != buy_side.orders.rend()) buyListIt = buyIt->second.begin();
            }
        } else {
            std::cout << std::setw(12) << ""
                      << std::setw(10) << ""
                      << std::setw(12) << "";
        }

        std::cout << " | ";

        // SELL SIDE
        if (sellIt != sell_side.orders.end()) {
            std::cout << std::setfill(' ');
            std::cout << std::right << std::setw(12) << std::fixed << std::setprecision(2) << sellListIt->price();
            std::cout << std::right << std::setw(10) << sellListIt->remaining();
            std::cout << std::left << std::setw(12) << sellListIt->orderId();
            
            ++sellListIt;
            if (sellListIt == sellIt->second.end()) {
                ++sellIt;
                if (sellIt != sell_side.orders.end()) sellListIt = sellIt->second.begin();
            }
        } else {
            std::cout << std::setw(12) << ""
                      << std::setw(10) << ""
                      << std::setw(12) << "";
        }

        std::cout << "\n";
    }

    std::cout << "=============================\n";
}


void OrderBook::processOrder(Order& order) {
    // Merge matching and processing to avoid redundant scans
    matchOrder(order);

    // If still remaining → add to book
    if (order.remaining() > 0) {
        addOrder(order);
    }
}

bool OrderBook::isMatchingOrder(const Order& order) {
    if (order.side() == OrderSide::Buy) { // BUY
        if (sell_side.orders.empty()) return false;
        return sell_side.orders.begin()->first <= order.price();
    } else { // SELL
        if (buy_side.orders.empty()) return false;
        return buy_side.orders.rbegin()->first >= order.price();
    }
}

void OrderBook::matchOrder(Order& order) {

    if (order.side() == OrderSide::Buy) { // BUY against Sell Side (lowest price first)

        while (order.remaining() > 0 && !sell_side.orders.empty()) {
            auto it = sell_side.orders.begin(); // Lowest price
            if (it->first <= order.price()) {
                auto& orderList = it->second;
                auto listIt = orderList.begin();

                int tradedQty = std::min(order.remaining(), listIt->remaining());

                FilledOrder filled;
                filled.order_id = listIt->orderId();
                filled.client_order_id = listIt->clientOrderId();
                filled.price = listIt->price();
                filled.quantity = tradedQty;
                filled.side = OrderSide::Sell;
                filled_orders.push_back(filled);

                order.fill(tradedQty);
                listIt->fill(tradedQty);

                if (listIt->isFilled()) {
                    orderList.erase(listIt);
                }

                if (orderList.empty()) {
                    sell_side.orders.erase(it);
                }
            } else {
                break; // Sell price too high
            }
        }

    } else { // SELL against Buy Side (highest price first)

        // Using a while loop with direct erase to avoid reverse iterator complexities
        while (order.remaining() > 0 && !buy_side.orders.empty()) {
            auto it = buy_side.orders.rbegin(); // Highest price
            if (it->first >= order.price()) {
                auto& orderList = it->second;
                auto listIt = orderList.begin();

                int tradedQty = std::min(order.remaining(), listIt->remaining());

                FilledOrder filled;
                filled.order_id = listIt->orderId();
                filled.client_order_id = listIt->clientOrderId();
                filled.price = listIt->price();
                filled.quantity = tradedQty;
                filled.side = OrderSide::Buy;
                filled_orders.push_back(filled);

                order.fill(tradedQty);
                listIt->fill(tradedQty);

                if (listIt->isFilled()) {
                    orderList.erase(listIt);
                }

                if (orderList.empty()) {
                    // Erase the price level entirely
                    auto baseIt = std::prev(buy_side.orders.end());
                    buy_side.orders.erase(baseIt);
                }
            } else {
                break; // Buy price too low
            }
        }
    }
}

void OrderBook::addOrder(const Order& order) {

    if (order.side() == OrderSide::Buy) {
        buy_side.insertOrder(order, true);

    } else {
        sell_side.insertOrder(order, false);
    }
}