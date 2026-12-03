#include "../include/Utils.h"
#include "../include/Order.h"
#include <chrono>
#include <ctime>
#include <string>
#include <sstream>
#include <iomanip>
#include <utility>

namespace Utils {

std::string getStatusText(OrderStatus status) {
    switch (status) {
        case OrderStatus::New: return "New";
        case OrderStatus::Rejected: return "Rejected";
        case OrderStatus::Fill: return "Fill";
        case OrderStatus::Pfill: return "Pfill";
        default: return "Unknown";
    }
}
    
std::string getTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    tm* tm_ptr = std::localtime(&time);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y%m%d-%H%M%S", tm_ptr);
    return std::string(buffer);
}

std::string generateOrderId() {
    static int counter = 1;
    return "ord" + std::to_string(counter++);
}

bool validateOrder(const Order& o, std::string& reason) {

    if (o.instrument() != "Rose" &&
        o.instrument() != "Lavender" &&
        o.instrument() != "Lotus" &&
        o.instrument() != "Tulip" &&
        o.instrument() != "Orchid") {
        reason = "Invalid Instrument";
        return false;
    }

    if (o.side() != OrderSide::Buy && o.side() != OrderSide::Sell) {
        reason = "Invalid Side";
        return false;
    }

    if (o.remaining() < 10 || o.remaining() >= 1000 || o.remaining() % 10 != 0) {
        reason = "Invalid Size";
        return false;
    }

    if (o.price() <= 0) {
        reason = "Invalid Price";
        return false;
    }

    return true;
}

Order convertInputOrderToOrder(const InputOrder& input, std::string orderId) {
    OrderSide side = static_cast<OrderSide>(0);
    if (input.side == 1) side = OrderSide::Buy;
    else if (input.side == 2) side = OrderSide::Sell;
    return Order(std::move(orderId), input.client_order_id, input.instrument,
        side, input.price, input.quantity);
}

} // namespace Utils
