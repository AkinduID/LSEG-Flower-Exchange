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
     * @brief Get the current timestamp as a string.
     * @return Timestamp in YYYYMMDD-HHMMSS format.
     */
    std::string getTimestamp();

}
