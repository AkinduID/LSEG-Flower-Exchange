#include <gtest/gtest.h>

#include "core/order.h"
#include "output/output.h"

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

TEST(OutputTest, WritesExecutionReportsToFile) {
    Order order("ord1", "cl1", "Rose", OrderSide::Buy, 10.0, 10);
    const ExecReport report = ExecReport::createNewReport(order, "Rose");
    const std::vector<ExecReport> reports = {report};
    const char* fileName = "test_report.csv";

    output::writeReportsToFile(fileName, reports);

    std::ifstream file(fileName);
    std::string line;
    ASSERT_TRUE(std::getline(file, line));
    EXPECT_EQ(line,
              "Order ID,Client Order ID,Instrument,Side,Exec Status,Quantity,Price,Reason,Transaction Time");

    ASSERT_TRUE(std::getline(file, line));
    EXPECT_NE(line.find("ord1"), std::string::npos);
    file.close();
    std::remove(fileName);
}
