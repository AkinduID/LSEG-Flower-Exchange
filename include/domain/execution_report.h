    
#pragma once

#include <string>
#include "order.h"
#include "engine/order_book.h"

/** Status of the order */
enum class OrderStatus {
    New = 0,
    Rejected = 1,
    Fill = 2,
    Pfill = 3     // Partially filled
};

/**
 * @class ExecutionReport
 * @brief Represents an execution report for an order, including status and transaction details.
 */
class ExecutionReport {
private:
    std::string order_id_;         // System-generated order ID
    std::string client_order_id_;  // Client-supplied order ID
    std::string instrument_;       // Instrument/flower type
    int side_;                     // Order side (Buy/Sell)
    double price_;                 // Execution price
    int quantity_;                 // Executed quantity
    OrderStatus status_;           // Order status
    std::string reason_;           // Reason for rejection or status
    std::string timestamp_;        // Transaction time

    ExecutionReport() = default;

public:
    const std::string& orderId() const { return order_id_; }
    const std::string& clientOrderId() const { return client_order_id_; }
    const std::string& instrument() const { return instrument_; }
    int side() const { return side_; }
    double price() const { return price_; }
    int quantity() const { return quantity_; }
    OrderStatus status() const { return status_; }
    const std::string& reason() const { return reason_; }
    const std::string& timestamp() const { return timestamp_; }

    /** Create a fill report for a resting order. */
    static ExecutionReport createFillReport(const Order& restingOrder, 
        const std::string& instrument, OrderSide side, double price, int quantity);

    /** Create a fill report for a filled order. */
    static ExecutionReport createFillReport(const FilledOrder& filledOrder, 
        const std::string& instrument, OrderSide side, double price, int quantity);

    /** Create an aggressor report for an incoming order.*/
    static ExecutionReport createAggressorReport(const Order& incomingOrder, 
        const std::string& instrument, double price, int quantity, OrderStatus status);

    /** Create a new order report. */
    static ExecutionReport createNewReport(const Order& order, const std::string& instrument);

    /** Create a reject report for an order. */
    static ExecutionReport createRejectReport(const Order& order,
        const InputOrder& inputOrder, const std::string& instrument, const std::string& reason);

    /** Get the status text for an execution status code. */
    static std::string getStatusText(OrderStatus status);

    /** Get the current timestamp as a string. YYYYMMDD-HHMMSS format. */
    static std::string getTimestamp();
};