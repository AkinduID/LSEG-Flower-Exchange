#pragma once

#include <string>

/** Side of the order book */
enum class OrderSide {
    Buy = 1,
    Sell = 2
};

/** Status of the order */
enum class OrderStatus {
    New = 0,
    Rejected = 1,
    Fill = 2,
    Pfill = 3     // Partially filled
};

/**
 * @struct InputOrder
 * @brief Structure to track input orders.
 */
struct InputOrder {
    std::string client_order_id;
    std::string instrument;
    int side; // raw side value from CSV
    int quantity;
    double price;

    InputOrder() = default;
        InputOrder(const std::string& clientOrderId_, const std::string& instrument_, int side_,
            double price_, int quantity_) : client_order_id(clientOrderId_), instrument(instrument_),
            side(side_), quantity(quantity_), price(price_) {}
};

/**
 * @class Order
 * @brief Represents a single order in the exchange.
 */
class Order {
private:
    std::string order_id_;            // System-generated order ID
    std::string client_order_id_;     // Client-supplied order ID
    std::string instrument_;          // Instrument/flower type
    OrderSide side_ = OrderSide::Buy; // Order side (Buy/Sell)
    double price_ = 0.0;              // Order price
    int remaining_ = 0;               // Remaining quantity

public:
    /**
     * @brief Default constructor.
     */
    Order() = default;
    /**
     * @brief Parameterized constructor.
     */
    Order(std::string orderId, std::string clientOrderId, std::string instrument,
        OrderSide side, double price, int quantity);

    /**
     * @brief Equality operator for orders.
     */
    bool operator==(const Order& other) const;

    /**
     * @brief Apply an executed quantity to this order.
     */
    void fill(int quantity);

    // Read-only access: these never change after construction (except remaining()).
    const std::string& orderId() const { return order_id_; }
    const std::string& clientOrderId() const { return client_order_id_; }
    const std::string& instrument() const { return instrument_; }
    OrderSide side() const { return side_; }
    double price() const { return price_; }
    int remaining() const { return remaining_; }
    bool isFilled() const { return remaining_ == 0; }

    static Order InputToOrder(const InputOrder& input, std::string orderId);
};
