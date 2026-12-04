#pragma once

#include <string>

#include "domain/order.h"


/**
 * @brief Validate an order's fields.
 * @param order The order to validate.
 * @return An empty string if valid, otherwise the validation failure reason.
 */
std::string validateOrder(const Order& order);
