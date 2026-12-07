#pragma once

#include <vector>
#include <string>
#include "engine/order.h"

/**
 * @class input
 * @brief Reads input orders from CSV files.
 */
class input {
public:
	/**
	 * @brief Read orders from a CSV file.
	 * @param filePath Path to the input CSV file.
	 * @return Vector of orders.
	 */
	static std::vector<InputOrder> readOrdersFromFile(const std::string& filePath);
};
