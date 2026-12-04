// Converts InputOrder to validated Order (OrderBookOrder)

#pragma once

#include <string>
#include "domain/order.h"
#include "engine/validate_order.h"

/**
 * @namespace Utils
 * @brief Utility functions for order processing, status, and validation.
 */
namespace Utils {

    /**
     * @brief Get the status text for an execution status code.
     * @param status Status code (OrderStatus enum).
     * @return Status as a string.
     */
    std::string getStatusText(OrderStatus status);

    /**
     * @brief Get the current timestamp as a string.
     * @return Timestamp in YYYYMMDD-HHMMSS format.
     */
    std::string getTimestamp();

    /**
     * @brief Generate a unique order ID.
     * @return System-generated order ID string.
     */
    std::string generateOrderId();

    Order convertInputOrderToOrder(const InputOrder& input, std::string orderId);
}
