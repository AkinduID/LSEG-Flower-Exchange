//
// Created by Wimukthi Madushan on 3/20/2026.
//

#include "domain/order.h"
#include "domain/execution_report.h"

#include <chrono>
#include <ctime>
#include <string>


ExecutionReport ExecutionReport::createFillReport(const FilledOrder& filledOrder, 
	const std::string& instrument, OrderSide side, double price, int quantity) {
		
	ExecutionReport report;
	report.order_id_ = filledOrder.order_id;
	report.client_order_id_ = filledOrder.client_order_id;
	report.instrument_ = instrument;
	report.side_ = side==OrderSide::Buy ? 1 : 2;
	report.price_ = price;
	report.quantity_ = quantity;
	report.status_ = OrderStatus::Fill;
	report.reason_ = "";
	report.timestamp_ = ExecutionReport::getTimestamp();
	return report;
}


ExecutionReport ExecutionReport::createFillReport(const Order& restingOrder, 
	const std::string& instrument, OrderSide side, double price, int quantity) {

	ExecutionReport report;
	report.order_id_ = restingOrder.orderId();
	report.client_order_id_ = restingOrder.clientOrderId();
	report.instrument_ = instrument;
	report.side_ = side==OrderSide::Buy ? 1 : 2;
	report.price_ = price;
	report.quantity_ = quantity;
	report.status_ = OrderStatus::Fill;
	report.reason_ = "";
	report.timestamp_ = ExecutionReport::getTimestamp();
	return report;
}


ExecutionReport ExecutionReport::createAggressorReport(const Order& incomingOrder, 
	const std::string& instrument, double price, int quantity, OrderStatus status) {

	ExecutionReport report;
	report.order_id_ = incomingOrder.orderId();
	report.client_order_id_ = incomingOrder.clientOrderId();
	report.instrument_ = instrument;
	report.side_ = incomingOrder.side()==OrderSide::Buy ? 1 : 2;
	report.price_ = price;
	report.quantity_ = quantity;
	report.status_ = status;
	report.reason_ = "";
	report.timestamp_ = ExecutionReport::getTimestamp();
	return report;
}


ExecutionReport ExecutionReport::createNewReport(const Order& order, 
	const std::string& instrument) {

	ExecutionReport report;
	report.order_id_ = order.orderId();
	report.client_order_id_ = order.clientOrderId();
	report.instrument_ = instrument;
	report.side_ = order.side()==OrderSide::Buy ? 1 : 2;
	report.price_ = order.price();
	report.quantity_ = order.remaining();
	report.status_ = OrderStatus::New;
	report.reason_ = "";
	report.timestamp_ = ExecutionReport::getTimestamp();
	return report;
}


ExecutionReport ExecutionReport::createRejectReport(const Order& order, 
	const InputOrder& inputOrder, const std::string& instrument, const std::string& reason) {

	ExecutionReport report;
	report.order_id_ = order.orderId();
	report.client_order_id_ = order.clientOrderId();
	report.instrument_ = instrument;
	report.side_ = inputOrder.side; // Use original side from input
	report.price_ = order.price();
	report.quantity_ = order.remaining();
	report.status_ = OrderStatus::Rejected;
	report.reason_ = reason;
	report.timestamp_ = ExecutionReport::getTimestamp();
	return report;
}

std::string ExecutionReport::getStatusText(OrderStatus status) {
    switch (status) {
        case OrderStatus::New: return "New";
        case OrderStatus::Rejected: return "Rejected";
        case OrderStatus::Fill: return "Fill";
        case OrderStatus::Pfill: return "Pfill";
        default: return "Unknown";
    }
}

std::string ExecutionReport::getTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    tm* tm_ptr = std::localtime(&time);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y%m%d-%H%M%S", tm_ptr);
    return std::string(buffer);
}