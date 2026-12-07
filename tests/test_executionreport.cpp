#include <gtest/gtest.h>
#include "domain/execution_report.h"

TEST(ExecutionReportTest, DefaultConstructor) {
    ExecutionReport er;
    // Add checks for default state
}

TEST(ExecutionReportTest, CreateNewReport) {
    Order order("ord1", "cl1", "Rose", OrderSide::Buy, 10.5, 100);
    auto report = ExecutionReport::createNewReport(order, "Rose");
    EXPECT_EQ(report.order_id, "ord1");
    EXPECT_EQ(report.client_order_id, "cl1");
    EXPECT_EQ(report.instrument, "Rose");
    EXPECT_EQ(report.side, static_cast<int>(OrderSide::Buy));
    EXPECT_EQ(report.price, 10.5);
    EXPECT_EQ(report.quantity, 100);
    EXPECT_EQ(report.status, OrderStatus::New);
}

TEST(ExecutionReportTest, CreateRejectReport) {
    Order order("ord1", "cl1", "Rose", OrderSide::Buy, 10.5, 100);
    InputOrder inputOrder;
    inputOrder.client_order_id = "cl1";
    inputOrder.instrument = "Rose";
    inputOrder.side = 3; // Invalid side for test
    inputOrder.quantity = 100;
    inputOrder.price = 10.5;
    auto report = ExecutionReport::createRejectReport(order, inputOrder, "Rose", "Invalid");
    EXPECT_EQ(report.status, OrderStatus::Rejected);
    EXPECT_EQ(report.reason, "Invalid");
    EXPECT_EQ(static_cast<int>(report.side), 3);
}

TEST(ExecutionReportTest, GetStatusText) {
    EXPECT_EQ(ExecutionReport::getStatusText(OrderStatus::New), "New");
    EXPECT_EQ(ExecutionReport::getStatusText(OrderStatus::Rejected), "Rejected");
    EXPECT_EQ(ExecutionReport::getStatusText(OrderStatus::Fill), "Fill");
    EXPECT_EQ(ExecutionReport::getStatusText(OrderStatus::Pfill), "Pfill");
    EXPECT_EQ(ExecutionReport::getStatusText(static_cast<OrderStatus>(99)), "Unknown");
}

// Add more ExecutionReport tests here
