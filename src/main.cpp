#include <iostream>
#include <chrono>
#include "core/exchange_system.h"
#include "input/input.h"
#include "output/output.h"

int main(int argc, char* argv[]) {

    std::cout << "Flower Exchange System Started" << std::endl;
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_csv_file> [output_csv_file]" << std::endl;
        return 1;
    }

    std::string input_path = argv[1];
    // Extract filename from input_path
    size_t last_slash = input_path.find_last_of("/\\");
    std::string filename = (last_slash == std::string::npos) ? input_path : 
        input_path.substr(last_slash + 1);

    // Remove .csv extension if present
    size_t dot = filename.rfind(".csv");
    if (dot != std::string::npos)
        filename = filename.substr(0, dot);
    std::string output_path;
    if (argc >= 3) {
        output_path = argv[2];
    } else {
        // Default to the existing path relative to the working directory.
        output_path = "../data/output/" + filename + "_exec_report.csv";
    }

    ExchangeSystem exchange;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    std::vector<InputOrder> orders = input::readOrdersFromFile(input_path);
    exchange.processOrders(orders);
    output::writeReportsToFile(output_path, exchange.reports());
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();

    for (auto it = exchange.books().begin(); it != exchange.books().end(); ++it) {
        output::printOrderBook(it->second, it->first);
    }

    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "\n Processing Completed in " << duration.count() << " us\n";
    std::cout << "Execution report saved to: " << output_path << std::endl;
    return 0;
}
