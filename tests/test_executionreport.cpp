#include <gtest/gtest.h>
#include "engine/execution_report.h"

TEST(ExecReportTest, CreateNewReport) {
    Order order("ord1", "cl1", "Rose", OrderSide::Buy, 10.5, 100);
    auto report = ExecReport::createNewReport(order, "Rose");
    EXPECT_EQ(report.orderId(), "ord1");
    EXPECT_EQ(report.clientOrderId(), "cl1");
    EXPECT_EQ(report.instrument(), "Rose");
    EXPECT_EQ(report.side(), static_cast<int>(OrderSide::Buy));
    EXPECT_EQ(report.price(), 10.5);
    EXPECT_EQ(report.quantity(), 100);
    EXPECT_EQ(report.status(), OrderStatus::New);
}

TEST(ExecReportTest, CreateRejectReport) {
    Order order("ord1", "cl1", "Rose", OrderSide::Buy, 10.5, 100);
    InputOrder inputOrder;
    inputOrder.client_order_id = "cl1";
    inputOrder.instrument = "Rose";
    inputOrder.side = 3; // Invalid side for test
    inputOrder.quantity = 100;
    inputOrder.price = 10.5;
    auto report = ExecReport::createRejectReport(order, inputOrder, "Rose", "Invalid");
    EXPECT_EQ(report.status(), OrderStatus::Rejected);
    EXPECT_EQ(report.reason(), "Invalid");
    EXPECT_EQ(report.side(), 3);
}

TEST(ExecReportTest, GetStatusText) {
    EXPECT_EQ(ExecReport::getStatusText(OrderStatus::New), "New");
    EXPECT_EQ(ExecReport::getStatusText(OrderStatus::Rejected), "Rejected");
    EXPECT_EQ(ExecReport::getStatusText(OrderStatus::Fill), "Fill");
    EXPECT_EQ(ExecReport::getStatusText(OrderStatus::Pfill), "Pfill");
    EXPECT_EQ(ExecReport::getStatusText(static_cast<OrderStatus>(99)), "Unknown");
}

// Add more ExecReport tests here
