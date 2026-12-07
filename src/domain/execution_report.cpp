//
// Created by Wimukthi Madushan on 3/20/2026.
//

#include "domain/order.h"
#include "util/utils.h"
#include "domain/execution_report.h"


ExecutionReport ExecutionReport::createFillReport(const FilledOrder& filledOrder, 
	const std::string& instrument, OrderSide side, double price, int quantity) {
		
	ExecutionReport r;
	r.order_id = filledOrder.order_id;
	r.client_order_id = filledOrder.client_order_id;
	r.instrument = instrument;
	r.side = side==OrderSide::Buy ? 1 : 2;
	r.price = price;
	r.quantity = quantity;
	r.status = OrderStatus::Fill;
	r.reason = "";
	r.timestamp = Utils::getTimestamp();
	return r;
}


ExecutionReport ExecutionReport::createFillReport(const Order& restingOrder, 
	const std::string& instrument, OrderSide side, double price, int quantity) {

	ExecutionReport r;
	r.order_id = restingOrder.orderId();
	r.client_order_id = restingOrder.clientOrderId();
	r.instrument = instrument;
	r.side = side==OrderSide::Buy ? 1 : 2;
	r.price = price;
	r.quantity = quantity;
	r.status = OrderStatus::Fill;
	r.reason = "";
	r.timestamp = Utils::getTimestamp();
	return r;
}


ExecutionReport ExecutionReport::createAggressorReport(const Order& incomingOrder, 
	const std::string& instrument, double price, int quantity, OrderStatus status) {

	ExecutionReport r;
	r.order_id = incomingOrder.orderId();
	r.client_order_id = incomingOrder.clientOrderId();
	r.instrument = instrument;
	r.side = incomingOrder.side()==OrderSide::Buy ? 1 : 2;
	r.price = price;
	r.quantity = quantity;
	r.status = status;
	r.reason = "";
	r.timestamp = Utils::getTimestamp();
	return r;
}


ExecutionReport ExecutionReport::createNewReport(const Order& order, 
	const std::string& instrument) {

	ExecutionReport r;
	r.order_id = order.orderId();
	r.client_order_id = order.clientOrderId();
	r.instrument = instrument;
	r.side = order.side()==OrderSide::Buy ? 1 : 2;
	r.price = order.price();
	r.quantity = order.remaining();
	r.status = OrderStatus::New;
	r.reason = "";
	r.timestamp = Utils::getTimestamp();
	return r;
}


ExecutionReport ExecutionReport::createRejectReport(const Order& order, 
	const InputOrder& inputOrder, const std::string& instrument, const std::string& reason) {

	ExecutionReport r;
	r.order_id = order.orderId();
	r.client_order_id = order.clientOrderId();
	r.instrument = instrument;
	r.side = inputOrder.side; // Use original side from input
	r.price = order.price();
	r.quantity = order.remaining();
	r.status = OrderStatus::Rejected;
	r.reason = reason;
	r.timestamp = Utils::getTimestamp();
	return r;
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
