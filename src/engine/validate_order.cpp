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

std::string validateOrder(const Order& order) {
    const auto validInstrument = std::find(
        VALID_INSTRUMENTS.begin(),
        VALID_INSTRUMENTS.end(),
        order.instrument()
    );
    if (validInstrument == VALID_INSTRUMENTS.end()) {
        return "Invalid Instrument";
    }

    if (order.side() != OrderSide::Buy && order.side() != OrderSide::Sell) {
        return "Invalid Side";
    }

    if (order.remaining() < MIN_ORDER_SIZE ||
        order.remaining() >= MAX_ORDER_SIZE_EXCLUSIVE ||
        order.remaining() % ORDER_SIZE_INCREMENT != 0
    ) {
        return "Invalid Size";
    }

    if (order.price() <= MIN_VALID_ORDER_PRICE) {
        return "Invalid Price";
    }

    return {};
}
