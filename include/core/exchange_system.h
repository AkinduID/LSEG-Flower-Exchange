#pragma once

#include <map>
#include <string>
#include <vector>
#include <array>
#include <string_view>

#include "core/execution_report.h"
#include "order_book.h"
#include "core/order.h"

namespace exchange_rules {

inline constexpr std::array<std::string_view, 5> VALID_INSTRUMENTS = {{
    "Rose", "Lavender", "Lotus", "Tulip", "Orchid"
}};

inline constexpr int    MIN_ORDER_SIZE            = 10;
inline constexpr int    MAX_ORDER_SIZE_EXCLUSIVE  = 1000;
inline constexpr int    ORDER_SIZE_INCREMENT      = 10;
inline constexpr double MIN_VALID_ORDER_PRICE     = 0.0;

}

/**
 * @class ExchangeSystem
 * @brief Manages the overall exchange, including order books and order processing.
 */
class ExchangeSystem {
private:
    std::map<std::string, OrderBook> order_books_; // Map of instrument to order book
    std::vector<ExecReport> reports_;   // All execution reports

public:

    /** Process a list of input orders, updating order books and generating reports. */
    void processOrders(const std::vector<InputOrder>& inputOrders);

    /** Get the execution reports generated during order processing. */
    const std::vector<ExecReport>& reports() const { return reports_; }

    /** Get the current state of all order books. */
    const std::map<std::string, OrderBook>& books() const { return order_books_; }

    /** Generate a unique order ID. */
    std::string generateOrderId();

    /** Validate an order's fields. return an empty string if valid, otherwise the validation failure reason. */
    std::string validateOrder(const Order& order);
};