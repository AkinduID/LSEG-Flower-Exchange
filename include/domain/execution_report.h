    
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
public:
    std::string order_id;          // System-generated order ID
    std::string client_order_id;   // Client-supplied order ID
    std::string instrument;        // Instrument/flower type
    int side;                      // Order side (Buy/Sell)
    double price;                  // Execution price
    int quantity;                  // Executed quantity
    OrderStatus status;            // Order status (New, Rejected, Fill, Pfill)
    std::string reason;            // Reason for rejection or status
    std::string timestamp;         // Transaction time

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
};