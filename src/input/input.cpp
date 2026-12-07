#include "input/input.h"

#include <fstream>
#include <sstream>
#include <vector>
#include <string>

std::vector<InputOrder> input::readOrdersFromFile(const std::string& filePath) {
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