#pragma once

#include <string>

#include "domain/order.h"

namespace Utils {

/**
 * @brief Validate an order's fields.
 * @param order The order to validate.
 * @param reason Output parameter for the reason if invalid.
 * @return True if the order is valid, false otherwise.
 */
bool validateOrder(const Order& order, std::string& reason);

} // namespace Utils