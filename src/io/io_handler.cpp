#include "domain/execution_report.h"
#include "io/io_handler.h"
#include "util/utils.h"
#include "domain/order.h"
#include "engine/order_book.h"
#include "engine/order_book_side.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <list>
#include <iomanip>
#include <iostream>

std::vector<InputOrder> io::readOrdersFromFile(const std::string& filePath) {
	std::vector<InputOrder> orders;
	std::ifstream file(filePath);
	if (!file.is_open()) {
		return orders;
	}
	std::string line;
	getline(file, line); // skip header
	while (getline(file, line)) {
		std::stringstream ss(line);
		std::string segment;
		std::vector<std::string> row;
		while (getline(ss, segment, ',')) {
			row.push_back(segment);
		}
		if (row.size() >= 5) {
			InputOrder inputOrder;
			inputOrder.client_order_id = row[0];
			inputOrder.instrument = row[1];
			inputOrder.side = std::stoi(row[2]);
			inputOrder.quantity = std::stoi(row[3]);
			inputOrder.price = std::stod(row[4]);
			orders.push_back(inputOrder);
		}
	}
	file.close();
	return orders;
}

void io::writeReportsToFile(const std::string& filePath, 
	const std::vector<ExecutionReport>& reports) {

	std::ofstream file(filePath);
	file << 
	"Order ID,Client Order ID,Instrument,Side,Exec Status,Quantity,Price,Reason,Transaction Time\n";
	
	for (const auto& report : reports) {
		file << report.orderId() << ","
			 << report.clientOrderId() << ","
			 << report.instrument() << ","
			 << report.side()  << ","
			 << ExecutionReport::getStatusText(report.status()) << ","
			 << report.quantity() << ","
			 << std::fixed << std::setprecision(2) << report.price() << ","
			 << report.reason() << ","
			 << report.timestamp() << "\n";
	}
	file.close();
}

void io::printOrderBook(const OrderBook& orderBook, const std::string& instrument) {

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

    // Both sides are ordered with their best price first.
    const auto& buyOrders = orderBook.getBuySide().getOrders();
    const auto& sellOrders = orderBook.getSellSide().getOrders();
    auto buyIt = buyOrders.begin();
    auto sellIt = sellOrders.begin();

    // Secondary iterators for the lists at each price level
    auto buyListIt = buyIt != buyOrders.end() ? buyIt->second.begin() : std::list<Order>::const_iterator();
    auto sellListIt = sellIt != sellOrders.end() ? sellIt->second.begin() : std::list<Order>::const_iterator();

    while (buyIt != buyOrders.end() || sellIt != sellOrders.end()) {

        // BUY SIDE
        if (buyIt != buyOrders.end()) {
            std::cout << std::left << std::setw(12) << buyListIt->orderId();
            std::cout << std::right << std::setw(10) << buyListIt->remaining();
            std::cout << std::right << std::setw(12) << std::fixed << std::setprecision(2) << buyListIt->price();

            ++buyListIt;
            if (buyListIt == buyIt->second.end()) {
                ++buyIt;
                if (buyIt != buyOrders.end()) buyListIt = buyIt->second.begin();
            }
        } else {
            std::cout << std::setw(12) << ""
                      << std::setw(10) << ""
                      << std::setw(12) << "";
        }

        std::cout << " | ";

        // SELL SIDE
        if (sellIt != sellOrders.end()) {
            std::cout << std::setfill(' ');
            std::cout << std::right << std::setw(12) << std::fixed << std::setprecision(2) << sellListIt->price();
            std::cout << std::right << std::setw(10) << sellListIt->remaining();
            std::cout << std::left << std::setw(12) << sellListIt->orderId();

            ++sellListIt;
            if (sellListIt == sellIt->second.end()) {
                ++sellIt;
                if (sellIt != sellOrders.end()) sellListIt = sellIt->second.begin();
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