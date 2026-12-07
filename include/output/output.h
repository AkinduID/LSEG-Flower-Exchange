#pragma once

#include <vector>
#include <string>
#include "domain/execution_report.h"
#include "engine/order_book.h"

/**
 * @class output
 * @brief Writes execution reports and order books.
 */
class output {
public:

	/**
	 * @brief Write execution reports to a CSV file.
	 * @param filePath Path to the output CSV file.
	 * @param reports Vector of execution reports.
	 */
	static void writeReportsToFile(const std::string& filePath, 
		const std::vector<ExecReport>& reports);

	/**
     * @brief Print the current state of the order book.
     * @param instrument The instrument name.
     */
    static void printOrderBook(const OrderBook& orderBook, const std::string& instrument);
};
