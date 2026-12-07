
# Flower Exchange System (C++)

<a href="https://isocpp.org/"><img src="https://img.shields.io/badge/C++-00599C?style=flat&logo=c%2B%2B&logoColor=white"/></a>
<a href="https://cmake.org/"><img src="https://img.shields.io/badge/CMake-064F8C?style=flat&logo=cmake&logoColor=white"/></a>
<a href="https://github.com/features/actions"><img src="https://img.shields.io/badge/GitHub%20Actions-2088FF?style=flat&logo=githubactions&logoColor=white" alt="GitHub Actions"/></a>
<a href="https://code.visualstudio.com/"><img src="https://custom-icon-badges.demolab.com/badge/Visual%20Studio%20Code-0078d7.svg?logo=visualstudiocode&logoColor=white"/></a>


## Overview

This project implements a simplified **Flower Trading Exchange System**, similar to a stock exchange matching engine.

The system reads buy and sell orders from a CSV file, processes them using an **order matching engine**, and generates execution reports.
> Developed as the finale project of the C++ workshop series conducted by LSEG.
---

## System Architecture

```mermaid
flowchart LR
    subgraph Application["Application"]
        Main["main.cpp"]
    end

    subgraph Adapters["Input / output adapters"]
        Input["input<br/>src/input"]
        Output["output<br/>src/output"]
    end

    subgraph Core["Core exchange<br/>include/core and src/core"]
        Exchange["ExchangeSystem"]
        Order["Order / InputOrder"]
        OrderBook["OrderBook"]
        OrderBookSide["OrderBookSide<br/>buy and sell sides"]
        ExecReport["ExecReport / OrderStatus"]
        FilledOrder["FilledOrder"]
    end

    Main -->|uses| Input
    Main -->|uses| Exchange
    Main -->|uses| Output
    Input -->|creates| Order
    Exchange -->|validates and processes| Order
    Exchange -->|manages| OrderBook
    Exchange -->|creates| ExecReport
    OrderBook -->|matches through| OrderBookSide
    OrderBookSide -->|stores| Order
    OrderBook -->|produces| FilledOrder
    ExecReport -->|reports fills for| FilledOrder
    Output -->|writes| ExecReport
    Output -->|displays| OrderBook
```

* **Input**: `orders.csv`
* **Processing**: Exchange engine (Order Book + Matching engine)
* **Output**: execution report CSV and order-book display

### Project Structure

```text
include/
  core/       Order, execution report, exchange system, and order book interfaces
  input/      CSV input interface
  output/     CSV report and order-book output interfaces
src/
  core/       Core exchange implementation
  input/      CSV input implementation
  output/     CSV report and order-book output implementation
tests/
  unit_tests/
  integration_test/
```

---

## Features

### ✅ Order Validation

Each order is validated before processing. An order is **rejected** if any of the following conditions fail:

* Invalid **Instrument**
  → Allowed: `Rose, Lavender, Lotus, Tulip, Orchid`

* Invalid **Side**
  → `1 = Buy`, `2 = Sell`

* Invalid **Price**
  → Must be **greater than 0**

* Invalid **Quantity**

  * Must be a **multiple of 10**
  * Minimum = **10**
  * Must be less than **1000** (maximum valid quantity: **990**)

---

### 📊 Price-Time Priority

Orders are prioritized based on:

1. **Price priority**
2. **Time priority (FIFO)**

#### Buy Side:

* Higher price → Higher priority

#### Sell Side:

* Lower price → Higher priority

---

### 🔄 Order Matching engine

The system matches incoming orders against existing orders in the order book.

#### Matching Rules:

* **Buy orders** match with the **lowest sell price**
* **Sell orders** match with the **highest buy price**

#### Matching Conditions:

* Buy Price ≥ Sell Price
* Sell Price ≤ Buy Price

---

### 🔹 Order Execution Types

* **New (0)**
  → No match found, order added to order book

* **Rejected (1)**
  → Failed validation

* **Fill (2)**
  → Order completely matched

* **Partial Fill (3)**
  → Order partially matched

---

### ⚡ Matching Scenarios

* Full match (exact quantity)
* Partial match (remaining quantity stays in book)
* Multiple matches (one order matches multiple orders)

---

### 💰 Execution Price Rule

* Trade price is determined by the **existing order in the order book** (passive order), not the incoming order.

---

### 📄 Execution Report Generation

Each processed order generates one or more execution reports with:

* Order ID (system-generated)
* Client Order ID
* Instrument
* Side
* Price
* Quantity
* Execution status (`New`, `Rejected`, `Fill`, or `Pfill`)
* Reason (if rejected)
* Transaction Timestamp

---

### 📁 CSV Input / Output

The input CSV has a header row followed by rows containing these columns:

```text
ClientOrderId,Instrument,Side,Quantity,Price
```

`Side` is `1` for buy and `2` for sell. Rows with fewer than five comma-separated columns are skipped.

The program writes `../data/output/<input-name>_exec_report.csv`, relative to its working directory. The report columns are:

```text
Order ID,Client Order ID,Instrument,Side,Exec Status,Quantity,Price,Reason,Transaction Time
```

`data/input/sample_input.csv` and `data/output/sample_output.csv` are the tracked CSV examples. Other data files are kept locally and ignored by Git.

---

## 🔁 System Flow

```
Read input CSV
      ↓
Validate Order
      ↓
Reject OR Process
      ↓
Select Order Book
      ↓
Match Order
      ↓
Update Order Book
      ↓
Generate Execution Report(s)
      ↓
Write *_exec_report.csv
```

---


---

## 🛠️ How to Compile & Run

### Prerequisites

- **C++ Compiler** (e.g., GCC, Clang, or MSVC)
- **CMake** (version 3.20 or higher)

### Build Steps

1. **Clone or download this repository.**
2. **Open a terminal and navigate to the project root directory.**
3. **Configure the project:**
   ```sh
   cmake -S . -B build
   ```
4. **Build the project:**
   ```sh
   cmake --build build --parallel 2
   ```
5. **Run the tests:**
   ```sh
   ctest --test-dir build --output-on-failure
   ```

### Running the Program


After building, the executable will be created in the build directory (the exact location may vary by CMake generator).

Run the program from the build directory and provide the input CSV path.

On Windows:

```powershell
cd build
.\Release\LSEG_Flower_Exchange.exe ..\data\input\sample_input.csv ..\data\output\sample_input_exec_report.csv
```

On Linux or macOS:

```sh
cd build
./LSEG_Flower_Exchange ../data/input/sample_input.csv ../data/output/sample_input_exec_report.csv
```

When no output path is supplied, the program uses the input file's base name and the suffix `_exec_report.csv`.

For example, if your input is `sample_input.csv`, the output will be:

```
../data/output/sample_input_exec_report.csv
```

---

## 🚀 Key Highlights

* Simulates real-world trading systems
* Implements price-time priority matching
* Handles multiple order books efficiently
* Supports partial and multi-level matching
* Designed for performance and scalability

---

## 👥 Contributors

* [Wimukthi Madushan](https://github.com/WimukthiMadushan)
* [Akindu Delgahagoda](https://github.com/AkinduID)

---
