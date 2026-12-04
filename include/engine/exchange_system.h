#pragma once

#include <map>
#include <vector>

#include "domain/execution_report.h"
#include "order_book.h"
#include "domain/order.h"

/**
 * @class ExchangeSystem
 * @brief Manages the overall exchange, including order books and order processing.
 */
class ExchangeSystem {
private:
    std::map<std::string, OrderBook> order_books_; ///< Map of instrument to order book
    std::vector<ExecutionReport> reports_;   ///< All execution reports

public:

    /**
     * @brief Process a list of orders, updating order books and generating reports.
     * @param inputOrders Vector of input orders to process.
     */
    void processOrders(const std::vector<InputOrder>& inputOrders);

    const std::vector<ExecutionReport>& reports() const { return reports_; }
    const std::map<std::string, OrderBook>& books() const { return order_books_; }
};