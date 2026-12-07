#include <gtest/gtest.h>
#include "io/io_handler.h"
#include "domain/order.h"
#include "domain/execution_report.h"
#include <fstream>

TEST(ioTest, ReadOrdersFromFile_EmptyFile) {
    std::ofstream file("test_empty.csv");
    file << "ClientOrderId,Instrument,Side,Quantity,Price\n";
    file.close();
    auto orders = io::readOrdersFromFile("test_empty.csv");
    EXPECT_TRUE(orders.empty());
    std::remove("test_empty.csv");
}

TEST(ioTest, WriteReportsToFile) {
    Order order("ord1", "cl1", "Rose", OrderSide::Buy, 10.0, 10);
    const ExecutionReport r = ExecutionReport::createNewReport(order, "Rose");
    std::vector<ExecutionReport> reports = { r };
    io::writeReportsToFile("test_report.csv", reports);
    std::ifstream file("test_report.csv");
    std::string line;
    std::getline(file, line);
    EXPECT_EQ(line, 
        "Order ID,Client Order ID,Instrument,Side,Exec Status,Quantity,Price,Transaction Time");
    
    std::getline(file, line);
    EXPECT_NE(line.find("ord1"), std::string::npos);
    file.close();
    std::remove("test_report.csv");
}
