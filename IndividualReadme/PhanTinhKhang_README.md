# Personal Contribution & Weekly Log

- **Student Name:** Phan Tịnh Khang
- **Role:** Team Leader (Core Architecture, Logic Implementer & Project Coordination)
- **Course:** Introduction to Computer Science (CS160) - APCS - HCMUS
- **Project:** Personal Finance Manager (C++)
- **Repository:** Group6_PersonalFinanceManager

---

## Weekly Activity Logs

### Week 1: Project Initialization, Custom Dynamic Array & Encapsulated Date Class

- **Branch:** `main`

#### Tasks Completed:

- [x] **Project Infrastructure & Setup (Task 1):**
  - Initialized Git repository and configured standard C++ `.gitignore`.
  - Established clean directory hierarchy: `include/`, `src/`, `test/`, `assets/`, `IndividualReadme/`.
  - Added all team members as repository collaborators and set up Git workflow rules.
- [x] **Custom Generic Dynamic Array (Task 2):**
  - Implemented raw pointer template `DynamicArray<T>` (strictly non-STL, manual memory management):
    - Dynamic resizing with doubling capacity factor ($2\times$).
    - Insertion routines: `push(element)`, `insert(element, index)`.
    - Removal routines: `pop()`, `pop(index)`.
    - Accessors & memory maintenance: `operator[](index)`, `getSize()`, `clear()`, `print()`.
  - Built unit test suite in `test/test_dynamicarray01.cpp` to validate memory allocations, edge cases, and reallocations.
- [x] **Core Date Model & Date Arithmetic (Task 3):**
  - Designed encapsulated `Date` class (`private` members: `day`, `month`, `year`) ensuring class invariants against invalid states.
  - Implemented static calendar utilities: `isLeapYear(y)`, `getDaysInMonth(m, y)`.
  - Built robust date validation and safe mutation layer: `setDate(d, m, y)`, `isValid()`.
  - Implemented chronological comparison and range filtering: `isBefore()`, `isEqual()`, `isInRange()` for statistical analysis.
  - Added recurring transaction helper: `isSameMonth(const Date& other)` utilizing `const &` passing.
  - Developed stream parsers and string formatters: `toString()`, `fromString()`, and stream extraction `operator<<`.
  - Built comprehensive test suite (`test/test_date_full.cpp`) covering leap years, edge-case invalid dates, formatting, and seamless integration with `DynamicArray<Date>`.

#### Key Commits / PRs:

- `Init repository tree and .gitignore`
- `Implement DynamicArray template with raw pointers`
- `Add basic unit tests for dynamic array`
- `Implement encapsulated Date class with validation and range logic`
- `Optimize isSameMonth to take const Date reference`
- `Add comprehensive test suite for Date and DynamicArray integration`

---

### Week 2: Wallet Management (CRUD), Header Integration Fixes & Main Entrypoint Setup

- **Branch:** `main`

#### Tasks Completed:

- [x] **Wallet Management CRUD & Balance Aggregation (Task 10):**
  - Declared and implemented `findWalletIndexById()`, `createWallet()`, `editWalletName()`, `deleteWallet()`, `viewWallets()`, `getTotalBalance()`, and `getWalletNameById()` in `include/Wallet.h` and `src/Wallet.cpp`.
  - Enforced input validation on wallet creation and renaming (non-empty ID/name, non-negative initial balance, duplicate ID prevention).
  - Moved `printWallet()` definition from `include/Wallet.h` into `src/Wallet.cpp` to prevent multiple-definition linker errors.
  - Built unit test suite in `test/test_wallet_crud.cpp` verifying empty state, validation rules, renaming, deletion, and total balance calculation.
- [x] **Cross-Module Integration & Header Fixes:**
  - Implemented deep-copy Copy Constructor and Copy Assignment `operator=` in `include/DynamicArray.h` (Rule of Three) to prevent shallow-copy double-free crashes.
  - Resolved `enum TransactionType` redeclaration by removing the duplicate definition in `include/RecurringTransaction.h` and including `Transaction.h`.
  - Separated `printTrans()` definition from `include/Transaction.h` into `src/Transaction.cpp` to eliminate multiple-definition linker errors.
  - Fixed case-sensitive `#include "DynamicArray.h"` across headers and sources (`include/ExpenseCategory.h`, `include/IncomeSource.h`, `include/RecurringTransaction.h`, `src/ExpenseCategory.cpp`, `src/IncomeSource.cpp`, `src/TransactionList.cpp`).
  - Updated `src/main.cpp` to include all core module headers and declare the main `DynamicArray` containers (`wallets`, `categories`, `sources`, `transactions`, `recurringList`).

#### Key Commits / PRs:

- `feat: implement Wallet CRUD management and getTotalBalance`
- `fix: resolve header linker errors, DynamicArray Rule of Three, and include casing`
- `docs: update main entrypoint containers and personal weekly log`

---

### Week 3: Cross-Module ID Standardization, Date Migration & Integration Fixes

- **Branch:** `main`

#### Tasks Completed:

- [x] **System-Wide `int` ID Standardization:**
  - Unified all entity identifiers (`Wallet`, `Transaction`, `RecurringTransaction`, `IncomeRecord`, `ExpenseRecord`) to `int` to match `ExpenseCategory` and `IncomeSource` and simplify upcoming binary persistence.
  - Updated `include/Wallet.h` and `src/Wallet.cpp` (`WALLET_ID`, getters/setters, `CheckID()`, and all CRUD functions) to use positive integer IDs.
  - Updated `include/Transaction.h`, `include/RecurringTransaction.h`, `include/IncomeRecord.h`, `src/IncomeRecord.cpp`, `include/ExpenseRecord.h`, and `src/ExpenseRecord.cpp` to use `int` IDs, removing redundant string-to-int parsing loops and `-Wsign-compare` warnings.
  - Updated `src/Dashboard.cpp` (`std::to_string(wallets[i].get_ID())`) and `test/test_WALLET_TRANSACTION.cpp` to align with `int` IDs.
- [x] **`Date` Class Migration & Input/Header Hygiene:**
  - Migrated `Transaction::DATE` in `include/Transaction.h` from `std::string` to `Date`, updating `src/IncomeRecord.cpp`, `src/ExpenseRecord.cpp`, `src/RecurringManager.cpp`, and `test/test_WALLET_TRANSACTION.cpp` accordingly.
  - Fixed input buffer handling (`std::cin.ignore(10000, '\n')`) in `src/IncomeRecord.cpp` and `src/ExpenseRecord.cpp`.
  - Removed duplicate `#include "Transaction.h"` in `include/RecurringTransaction.h` and standardized `#include "DynamicArray.h"` casing in `include/Dashboard.h`, `include/IncomeRecord.h`, and `include/ExpenseRecord.h`.

#### Key Commits / PRs:

- `refactor: standardize all entity IDs to int and migrate Transaction date to Date class`
- `docs: update personal weekly log for Week 3`

---

### Week 4 & 5: Cross-Module Bug Fixes, Portability Standardization & Data Integrity

- **Branch:** `main`

#### Tasks Completed:

- [x] **Portability & Build Hygiene (`fix(build)`):**
  - Renamed `include/dynamicArray.h` to `include/DynamicArray.h` in the Git index and standardized `#include "DynamicArray.h"` casing across `include/ExpenseCategory.h`, `include/IncomeSource.h`, `include/FileStorage.h`, `include/WalletTransferUI.h`, and `test/test_ExpenseCategory_and_IncomeSource.cpp`.
  - Replaced non-standard `<bits/stdc++.h>` with explicit standard C++ headers (`<iostream>`, `<iomanip>`, `<sstream>`, `<ctime>`, `<string>`) across `include/`, `src/`, and `test/`.
  - Removed `using namespace std;` from header files (`DynamicArray.h`, `ExpenseCategory.h`, `IncomeSource.h`) and qualified `std::` symbols.
  - Updated local `.vscode/tasks.json` and added `Makefile` for multi-file project compilation (`-std=c++17 -Wall -Wextra -Iinclude`).
- [x] **Core Safety & Input Synchronization (`fix(core)`):**
  - Added `const` overloads (`operator[] const`, `getSize() const`) and bounds/empty guards (`insert`, `pop`) in `include/DynamicArray.h`.
  - Fixed `pauseScreen()` in `src/Dashboard.cpp` to consume the full line with `std::getline` instead of `std::cin.get()`.
  - Generalized zero-balance acceptance in `readNonNegativeBalance()` (`src/NavigationFlow.cpp`), synchronized `parseDouble()` rounding to 2 decimal places (`src/InputValidator.cpp` and `test/test_validator.cpp`), and added a `readInt` overload with custom error prompts.
- [x] **Recurring Engine & Table Fixes (`fix(recurring)`):**
  - Added explicit `bool hasEndDate` to `RecurringTransaction` (`include/RecurringTransaction.h`, `src/RecurringTransaction.cpp`) to replace ambiguous sentinel dates for ongoing rules, and separated console prints from core logic helpers.
  - Fixed the expired-rule removal loop in `src/RecurringManager.cpp` to avoid out-of-bounds access and skipped entries when calling `pop(i)`, clamped recurring execution days to valid days in the active month, and restored `std::cout` formatting flags.
  - Added the `End Date` column (`Ongoing` / `DD/MM/YYYY`) to `printRecurringTransactionsTable()` in `src/TransactionList.cpp` and synchronized all callers.
- [x] **Referential Integrity & UI/Statistics Cleanup (`fix(ui,integrity)`):**
  - Updated `handleWalletManagement()` and `handleMasterDataManagement()` (`include/NavigationFlow.h`, `src/NavigationFlow.cpp`, `src/main.cpp`) to block deleting Wallets, Expense Categories, or Income Sources referenced by historical `Transaction` records, and automatically remove linked `RecurringTransaction` rules when deleting unreferenced master items.
  - Checked `bool` return values of `add()` and `del()` in Master Data Management to report accurate `[SUCCESS]` / `[ERROR]` messages, and reused `createRecurringTransaction()` / `deleteRecurringTransaction()` in the recurring UI flow.
  - Updated `src/Statistics.cpp` to display context-specific year input errors, omit the minus sign on zero expenses, align the multi-year overview table to 88 columns, and reset `std::cout` fixed-precision flags.
  - Verified full compilation (`-std=c++17 -Wall -Wextra`), 12/12 unit test suites, and end-to-end CLI smoke tests.

#### Key Commits / PRs:

- `e8b87b4` — `fix(build): normalize DynamicArray.h casing and use standard C++ headers`
- `7e6552d` — `fix(core): harden DynamicArray bounds, fix pauseScreen buffer and sync input validation`
- `c1dae4e` — `fix(recurring): add explicit hasEndDate flag, fix expiration removal loop and day clamping`
- `ddd3b00` — `fix(ui,integrity): guard transaction links on delete, check Master Data results and align Statistics`

---

### Week 6: Startup UX, Floating-Point Precision, Large VND Support & Test Stabilization

- **Branch:** `main`

#### Tasks Completed:

- [x] **Startup & Exit Persistence Flow (`15d1e58`):**
  - Updated `initializeApp()` in `src/NavigationFlow.cpp` to pause with `pauseScreen()` after running `processRecurringTransactions()` when recurring rules exist so users can read the cycle log before clearing to the dashboard.
  - Updated `shutdownApp()` in `src/NavigationFlow.cpp` to check the `bool` return value of `saveDataToFile()` before printing `[SUCCESS]`, reporting an explicit `[ERROR]` if saving fails.
  - Rewrote `test/test_recurring_manager.cpp` with dynamic-month `assert` verification and created `test/test_persistence.cpp` to verify persistence round-trips and missing-file handling.
- [x] **Floating-Point Precision & Large VND Amount Support (`1ef5c1a`):**
  - Added floating-point tolerance (`0.0001`) and zero-clamping in `Wallet::Withdrawal()` (`include/Wallet.h`) and `editTransaction()` (`src/EditTransaction.cpp`) to avoid false insufficient-balance rejections when draining a wallet to zero.
  - Added near-zero snapping (`(-0.005, 0.005)` -> `0.0`) in `formatCurrency()` (`src/Dashboard.cpp`) to prevent `-0.00 VND` display artifacts.
  - Increased the integer-digit limit in `parseDouble()` (`src/InputValidator.cpp`) from 9 to 12 digits (`< 1,000,000,000,000`) to support large VND amounts (1B+ VND).
- [x] **Filtered Transactions Table Alignment, Early Wallet ID Validation & Master Data Overview (`a710d6f`, `9ff2c2f`):**
  - Added `fitText()` truncation helper in `src/NavigationFlow.cpp` and applied it to `Category/Source`, `Wallet`, and `Description` columns in `printFilteredTransactionsTable()` to prevent ASCII border misalignment on long strings.
  - Added an early `existWallet(wallets, id)` check in `handleWalletManagement()` (`src/NavigationFlow.cpp`) immediately after reading the new Wallet ID so duplicate IDs abort before prompting for name and initial balance.
  - Upgraded `handleMasterDataManagement()` option `[7]` (`View Master Data`) in `src/NavigationFlow.cpp` to display detailed Expense Categories and Income Sources summary tables (transaction count, total amount, and linked recurring rule count, with 24-character name truncation).
  - Upgraded `handleMasterDataManagement()` option `[7]` (`View Master Data`) in `src/NavigationFlow.cpp` to display detailed Expense Categories and Income Sources summary tables (transaction count, total amount, and linked recurring rule count, with 24-character name truncation), and added `0`-to-cancel (`readIntOrCancel`) across options `[1]`–`[6]`.
  - Upgraded `handleMasterDataManagement()` option `[7]` (`View Master Data`) in `src/NavigationFlow.cpp` to display detailed Expense Categories and Income Sources summary tables (transaction count, total amount, and linked recurring rule count, with 24-character name truncation), and added `0`-to-cancel (`readIntOrCancel`) across options `[1]`–`[6]`.
  - Fixed the transaction deletion `[SUCCESS]` message in `handleManageTransactions()` (`src/NavigationFlow.cpp`) to report `(wallet balance unchanged)` when deleting a record with `keepBalance = true` instead of claiming the balance was restored.
  - Added `*.bin` to `.gitignore` to ignore generated binary data files (`finance_data.bin`, `backup.bin`).
  - Verified full build (`g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp`) with 0 warnings and all 14/14 unit tests passing after integrating `FileStorage` updates.

#### Key Commits / PRs:

- `15d1e58` — `fix: pause startup recurring log, check exit save and add tests`
- `1ef5c1a` — `fix: handle float precision in balances and allow 12-digit VND amounts`
- `a710d6f` — `fix: truncate long text columns in filtered transactions table`
- `9ff2c2f` — `fix: check duplicate wallet ID before prompting name and balance`

---

## Cumulative Contributions & File Registry

| File / Component                                              | Type              | Responsibility / Description                                                      |
| :------------------------------------------------------------ | :---------------- | :-------------------------------------------------------------------------------- |
| `include/DynamicArray.h`                                      | Header (Template) | Custom generic dynamic array engine (non-STL) with Rule of Three and bounds check |
| `test/test_dynamicarray01.cpp`                                | Test Source       | Unit tests for dynamic array operations                                           |
| `include/Date.h`                                              | Header            | Declaration of encapsulated `Date` class & utilities                              |
| `src/Date.cpp`                                                | Source            | Implementation of calendar logic, validation, comparisons, and parsing            |
| `test/test_date_full.cpp`                                     | Test Source       | Complete test suite for `Date` and `DynamicArray<Date>` integration               |
| `include/Wallet.h`                                            | Header            | Wallet entity (`int` ID), floating-point-safe `Withdrawal()`, and CRUD declarations |
| `src/Wallet.cpp`                                              | Source            | Implementation of Wallet CRUD, `getTotalBalance()`, and table formatting          |
| `test/test_wallet_crud.cpp`                                   | Test Source       | Unit tests for Wallet CRUD operations and edge cases                              |
| `include/Transaction.h` & `src/Transaction.cpp`               | Header / Source   | Transaction entity (`int` IDs, `Date` type) and `printTrans()` implementation     |
| `src/EditTransaction.cpp`                                     | Source            | Floating-point tolerance and zero-clamping when editing transaction balances      |
| `include/RecurringTransaction.h` & `src/RecurringManager.cpp` | Header / Source   | `hasEndDate` flag, safe expiration removal loop, and month-day clamping           |
| `src/RecurringTransaction.cpp` & `src/TransactionList.cpp`    | Source            | Recurring CRUD alignment and `End Date` column rendering                          |
| `test/test_recurring_manager.cpp` & `test/test_persistence.cpp` | Test Source     | Dynamic-month recurring assertions and persistence round-trip/missing-file tests  |
| `include/IncomeRecord.h` & `src/IncomeRecord.cpp`             | Header / Source   | Refactored `int` ID validation, `Date` integration, and buffer handling           |
| `include/ExpenseRecord.h` & `src/ExpenseRecord.cpp`           | Header / Source   | Refactored `int` ID validation, `Date` integration, and buffer handling           |
| `include/Dashboard.h` & `src/Dashboard.cpp`                   | Header / Source   | Fixed include casing, `int` ID formatting, near-zero snap, and `pauseScreen()`    |
| `include/InputValidator.h` & `src/InputValidator.cpp`         | Header / Source   | 2-decimal `parseDouble()` (up to 12 integer digits) and `readInt()` overload      |
| `include/NavigationFlow.h` & `src/NavigationFlow.cpp`         | Header / Source   | Integrity checks, early duplicate-ID guard, startup/exit UX, and table truncation |
| `src/Statistics.cpp`                                          | Source            | Year prompt validation, zero-expense formatting, and 88-column alignment          |
| `src/main.cpp`                                                | Source            | Main entrypoint integrating all modules and primary `DynamicArray` containers     |
| `IndividualReadme/PhanTinhKhang_README.md`                    | Documentation     | Personal weekly log and milestone tracker                                         |
| `reports/AI_declaration_Phan_Tinh_Khang.md`                   | Documentation     | Individual AI usage declaration and learning/review log                           |
