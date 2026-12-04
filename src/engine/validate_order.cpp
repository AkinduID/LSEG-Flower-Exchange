#include <algorithm>
#include <array>

#include "engine/validate_order.h"

namespace {
const std::array<std::string, 5> VALID_INSTRUMENTS = {{
    "Rose", "Lavender", "Lotus", "Tulip", "Orchid"
}};

constexpr int MIN_ORDER_SIZE = 10;
constexpr int MAX_ORDER_SIZE_EXCLUSIVE = 1000;
constexpr int ORDER_SIZE_INCREMENT = 10;
constexpr double MIN_VALID_ORDER_PRICE = 0.0;
}

namespace Utils {

bool validateOrder(const Order& order, std::string& reason) {
    const auto validInstrument = std::find(
        VALID_INSTRUMENTS.begin(),
        VALID_INSTRUMENTS.end(),
        order.instrument()
    );
    if (validInstrument == VALID_INSTRUMENTS.end()) {
        reason = "Invalid Instrument";
        return false;
    }

    if (order.side() != OrderSide::Buy && order.side() != OrderSide::Sell) {
        reason = "Invalid Side";
        return false;
    }

    if (order.remaining() < MIN_ORDER_SIZE ||
        order.remaining() >= MAX_ORDER_SIZE_EXCLUSIVE ||
        order.remaining() % ORDER_SIZE_INCREMENT != 0
    ) {
        reason = "Invalid Size";
        return false;
    }

    if (order.price() <= MIN_VALID_ORDER_PRICE) {
        reason = "Invalid Price";
        return false;
    }

    reason.clear();
    return true;
}

} // namespace Utils