#pragma once

#include <map>
#include <vector>

#include "domain/execution_report.h"
#include "order_book.h"
#include "domain/order.h"

using namespace std;

/**
 * @class ExchangeSystem
 * @brief Manages the overall exchange, including order books and order processing.
 */
class ExchangeSystem {
public:
    map<string, OrderBook> order_books; ///< Map of instrument to order book
    vector<ExecutionReport> reports;   ///< All execution reports

    /**
     * @brief Process a list of orders, updating order books and generating reports.
     * @param inputOrders Vector of input orders to process.
     */
    void processOrders(const std::vector<InputOrder>& inputOrders);
};