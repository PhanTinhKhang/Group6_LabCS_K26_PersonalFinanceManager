# Group6_LabCS_K26_PersonalFinanceManager

Personal Finance Manager CLI application in **C++17** — Final Project for **Introduction to Computer Science (CS160)**, APCS K26, Faculty of Information Technology, VNU-HCM University of Science.

Built without external libraries or STL containers (`std::vector`, `std::list`, `std::map`), powered by a custom heap-allocated template container (`DynamicArray<T>`) and binary file persistence (`PFM_FS_2`).

## Team Members
* **Phan Tịnh Khang** — `26125034` (`PhanTinhKhang`)
* **Nguyễn Phương Hoàng Minh** — `26125051` (`mNguyen5508`)
* **Lâm Thanh Phúc** — `26125059` (`LTPhuc1807`)
* **Trương Vĩnh Thọ** — `26125079` (`TruongVinhTho`)
* **Nguyễn Quốc Thịnh** — `25125066` (`thinh-nguyen-007`)

* **GitHub Repository:** https://github.com/PhanTinhKhang/Group6_LabCS_K26_PersonalFinanceManager

---

## Features
* **Dashboard & Categorized Navigation:** 88-column UTF-8 / ANSI CLI displaying total net balance, individual wallet balances, and automatic return to the dashboard after each action.
* **Daily Transactions & Wallet Transfers:** Record Income/Expense transactions with input sanitization, overdraft protection, and atomic inter-wallet transfers (`WalletTransferUI`).
* **Transaction Management:** Filter transactions by wallet, date range, or source/category; edit amounts/dates/descriptions with automatic balance delta adjustments or delete records.
* **Master Data Management:** Create, edit, and safely delete Expense Categories, Income Sources, and Wallets with referential-integrity protection.
* **Automated Monthly Recurring Transactions:** Configure monthly recurring rules (with optional end date / ongoing support) that automatically apply once per calendar cycle on startup.
* **Financial Analytics & Reporting:** Date-range summary, wallet & period breakdown, multi-year overview, annual income breakdown by source, annual expense breakdown by category, and full transaction ledger.
* **Session Persistence & Backup:** Automatically saves and reloads application state using binary files (`finance_data.bin` and `backup.bin`).

---

## How to Build & Run the App

### Prerequisites
* A **C++17** compatible compiler (`g++` via [MSYS2 UCRT64](https://www.msys2.org/) / MinGW-w64 on Windows, or GCC / Clang on Linux/macOS).
* **Recommended Terminal (Windows):** **Windows Terminal** or modern **PowerShell** widened to at least **95–100 columns** so UTF-8 borders and ANSI colors display cleanly without line wrapping.

### 1. Clone the Repository
```bash
git clone https://github.com/PhanTinhKhang/Group6_LabCS_K26_PersonalFinanceManager.git
cd Group6_LabCS_K26_PersonalFinanceManager
```

### 2. Compile & Run

#### Windows (PowerShell / Command Prompt)
```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o app.exe
.\app.exe
```

#### Linux / macOS
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o app
./app
```

---

## Using the Application & Data Persistence

1. **Main Menu Options:**
   * `[1]` **Record Income** — Deposit income into a wallet from an income source.
   * `[2]` **Record Expense** — Record an expense from a wallet under a category.
   * `[3]` **Wallet Management** — View, create, rename, delete wallets, or transfer funds between wallets.
   * `[4]` **Manage Transactions** — Filter, edit, or delete historical transactions.
   * `[5]` **Master Data Management** — Add, edit, or remove expense categories and income sources.
   * `[6]` **Recurring Transactions** — Create, view, run, or delete monthly recurring rules.
   * `[7]` **Financial Analytics** — Generate summary, wallet, multi-year, and breakdown reports.
   * `[8]` **Save & Load Data** — Manually save to `finance_data.bin` (with `backup.bin` sync) or reload from disk (with unsaved-change prompts).
   * `[0]` **Exit Application** — Save data (`finance_data.bin` + `backup.bin`) and exit cleanly.

2. **First Launch & Auto-Save Behavior:**
   * Always launch the executable from the project root directory (where `finance_data.bin` and `backup.bin` are stored).
   * On first launch (when no save file exists yet), the app seeds 3 starter wallets (`Physical Cash`, `Techcombank Debit`, `MoMo E-Wallet` with `0.00 VND`), 5 expense categories, and 3 income sources.
   * Previously saved data is loaded automatically whenever you reopen the app (falling back to `backup.bin` if `finance_data.bin` is missing or corrupted), and any due monthly recurring transactions are processed on startup.
   * **Reset to Default Data:** Delete **both** `finance_data.bin` and `backup.bin` before launching `.\app.exe` (`Remove-Item finance_data.bin, backup.bin -ErrorAction SilentlyContinue` in PowerShell, or `rm -f finance_data.bin backup.bin` on Linux/macOS).
   * **Important:** Exit using **`[0] Exit Application`** (or save manually via `[8]` → `[1]`) so changes are written to disk; terminating with `Ctrl+C` or closing the window skips exit saving.

---

## Running Unit Tests

All standalone unit tests (`<cassert>` and console verification suites) are stored in `test/`. Example commands to compile and run a test (e.g., `test/test_persistence.cpp`):

#### Windows (PowerShell)
```powershell
$src = Get-ChildItem src/*.cpp | Where-Object { $_.Name -ne "main.cpp" } | ForEach-Object { $_.FullName }
g++ -std=c++17 -Wall -Wextra -Iinclude test/test_persistence.cpp $src -o test_runner.exe
.\test_runner.exe
```

#### Linux / macOS
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude test/test_persistence.cpp $(ls src/*.cpp | grep -v 'src/main.cpp') -o test_runner
./test_runner
```

---

## Repository Structure
```text
Group6_LabCS_K26_PersonalFinanceManager/
├── include/           # Modular C++17 header files (.h)
├── src/               # Implementation source files (.cpp) & main.cpp
├── test/              # Standalone unit test suites (.cpp)
├── docs/              # Design mockups, Git guide, specification PDF & rules
├── IndividualReadme/  # Weekly contribution logs for each member
├── reports/           # Archived weekly reports & AI declarations
├── .gitignore         # Git ignore rules for build artifacts and local binaries
├── .mailmap           # Normalized Git contributor identity mapping
└── README.md          # Build, run, and project documentation
```

## Documentation
* [Project Specification (PDF)](docs/Project%20-%20Personal%20Finance%20Manager.pdf)
* [CLI Dashboard Wireframe & Flow](docs/DASHBOARD_CLI_DESIGN.md)
* [Git Rules & Conflict Prevention Guide](docs/GIT_WORKFLOW_GUIDE.md)
* [Weekly Report Submission Rules](docs/submitRule.txt)
