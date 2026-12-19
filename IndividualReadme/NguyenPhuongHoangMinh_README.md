# Personal Contribution & Weekly Log

* **Student Name:** Nguyễn Phương Hoàng Minh
* **Role:** Member (Wallet, Transaction, Income/Expense Record, Input Validation, Wallet Transfer & Transaction Management)
* **Course:** Introduction to Computer Science (CS160) - APCS - HCMUS
* **Project:** Personal Finance Manager (C++)
* **Repository:** Group6_LabCS_K26_PersonalFinanceManager

---

## Weekly Activity Logs

### Week 1: Wallet & Transaction Entities
* **Branch:** `feature/Wallet_Transaction`

#### Tasks Completed:
- [x] **Wallet Entity:**
  - Defined `Wallet` (ID, name, balance) with `private` members, default and full constructors, getters and setters.
  - Implemented balance operations: `Deposit(amount)`, `Withdrawal(amount)` (returns `false` if the balance is insufficient), and `CheckID(id)`.
- [x] **Transaction Entity (Income & Expense):**
  - Defined `Transaction` (type, date, source/category ID, amount, wallet ID, description) with the `TransactionType` enum (`Income = 1`, `Expense = 2`).
  - Provided default and full constructors, getters and setters.
- [x] **Testing:**
  - Built `test/test_WALLET_TRANSACTION.cpp` to verify object creation, printing, and applying transactions to a wallet.

#### Key Commits / PRs:
* `caa653d` Wallet and Transaction headers, Test and Report

---

### Week 2: Income Record & Expense Record
* **Branch:** `feature/Income_Expense_Records`

#### Tasks Completed:
- [x] **Income Record:**
  - `inputIncome()` collects Date, Source ID, Amount, Wallet ID, Description.
  - `addIncome()` validates input, deposits into the wallet, and saves the `Transaction`.
- [x] **Expense Record:**
  - `inputExpense()` and `addExpense()` follow the same flow using Category ID and `Withdrawal()`.
  - A transaction is rejected and not saved when the balance is insufficient.
- [x] **Data Consistency:**
  - All checks run first; the wallet balance changes only after every check passes.

#### Key Commits / PRs:
* `327d9ff` add Income and Expense Record (PR #6)

---

### Week 3: Input Validator & Record Integration
* **Branch:** `feature/InputValidator`

#### Tasks Completed:
- [x] **Input Parsing (string to value, returns `false` on invalid input):**
  - `parseDate()`: accepts `dd/mm/yyyy`, `dd-mm-yyyy`, `dd mm yyyy` and month names (`13-Sep-2026`); both separators must be the same type; extra spaces around separators are allowed; invalid dates (e.g. 31/02, year outside 1900-2100) are rejected.
  - `parseInt()`: positive integer IDs only (digits only, max 9 digits).
  - `parseDouble()`: accepts `.` or `,` as decimal mark, rounds to 3 decimals, rejects letters, negatives and zero.
  - `trimInput()`: removes leading/trailing whitespace.
  - Output parameters are assigned only when the input is valid.
- [x] **Re-prompt Helpers:**
  - `readDate()`, `readInt()`, `readDouble()` read a line with `getline`, parse it, and ask again on invalid input.
- [x] **ID Existence Checks:**
  - `existWallet()`, `existIncome()`, `existExpense()` reuse the existing search functions.
- [x] **Record Integration (Update Date):**
  - Updated `IncomeRecord` and `ExpenseRecord` to take a `Date` object and the validator; removed hand-written date checks and `cin >>`.
  - The team-wide migration of IDs to `int` and dates to the `Date` class was done in commit `standardlize all IDs to int and date to Date class`.
- [x] **Testing:**
  - `test/test_validator.cpp`: 60 cases pass (`parseInt`, `parseDouble`, `parseDate` valid/invalid formats, `existWallet`/`existIncome`/`existExpense`).
  - `test/test_income_expense.cpp`: 12 cases pass (valid income/expense, non-positive amount, missing wallet/source/category, insufficient balance).

#### Key Commits / PRs:
* `94fa074` feat: added input validator, applied it to income & expense records, built tests, update Individual Readme

---

### Week 4: Wallet Transfer
* **Branch:** `feature/WalletTransfer`

#### Tasks Completed:
- [x] **Transfer Logic:**
  - Implemented `transferBetweenWallets(wallets, fromId, toId, amount)` using the existing `Withdrawal()` and `Deposit()`.
  - Returns a `TransferResult` code (`TRANSFER_SUCCEEDED`, `TRANSFER_INVALID_AMOUNT`, `TRANSFER_SAME_WALLET`, `TRANSFER_WALLET_NOT_FOUND`, `TRANSFER_INSUFFICIENT_FUNDS`) instead of printing, so the UI layer decides the message.
  - Balances are changed only after every check passes, so a rejected transfer never alters any wallet.
- [x] **Transfer UI:**
  - Implemented `handleWalletTransfer(wallets)`: reads source wallet ID, destination wallet ID and amount with the validator (`readInt`, `readDouble`), calls the transfer function, and prints a `[SUCCESS]` / `[ERROR]` message matching the result code.
- [x] **Testing:**
  - Added `testTransfer()` to `test/test_wallet_crud.cpp`, covering a valid transfer, transferring the exact balance, insufficient funds, amount ≤ 0, same wallet, missing source/destination wallet, unchanged balances after rejections, and total balance preserved.

#### Key Commits / PRs:
* `04605a9` add: transfer between wallets (PR #11)
* `716b5ff` feat(ui): add handleWalletsTransfer CLI interface (PR #11)
* `e38f2c9` add: update file readme (PR #14)

---

### Week 5: Edit, Delete & Search Transactions
* **Branch:** `feature/EditTransaction`, `Feat/manage-transaction`

#### Tasks Completed:
- [x] **Edit Transaction:**
  - Implemented `editTransaction(trans, income, expense, wallets, index, newDate, newSourceId, newAmount, newDesc)`: updates date, source/category, amount and description of a single transaction.
  - The wallet balance is adjusted by the difference between the new and old amount (added for Income, subtracted for Expense).
  - Returns an `EditTransactionResult` code (`EDIT_TRANS_SUCCEEDED`, `EDIT_TRANS_INVALID_INDEX`, `EDIT_TRANS_INVALID_AMOUNT`, `EDIT_TRANS_WALLET_NOT_FOUND`, `EDIT_TRANS_INVALID_SOURCE`, `EDIT_TRANS_INSUFFICIENT_FUNDS`); a rejected edit changes neither the transaction nor the wallet.
- [x] **Delete Transaction:**
  - Implemented `deleteTransaction(trans, wallets, index)` returning a `DeleteTransactionResult` code (`DEL_TRANS_SUCCEEDED`, `DEL_TRANS_INVALID_INDEX`, `DEL_TRANS_WALLET_NOT_FOUND`, `DEL_TRANS_CANNOT_REVERSE`).
  - The first version reversed the transaction's effect on the wallet (refund for Expense, withdrawal for Income); this behavior was changed in Week 6.
- [x] **Search Transactions:**
  - `findByWallet()`, `findByDateRange()` (uses `Date::isInRange`) and `findBySourceOrCategory()` return the original indices of matching transactions, so edit and delete can use them directly.
- [x] **Manage Transactions UI:**
  - Implemented `handleManageTransactions()`: choose a filter (all, wallet, date range, source/category), view the matching table with original numbering, then edit or delete by number; new values are read with the validator and a `[SUCCESS]` / `[ERROR]` message matches the result code.
  - Integrated into the dashboard menu.
- [x] **Testing:**
  - Built `test/test_edit_transaction.cpp` covering edit (Income/Expense up, balance adjusted by the difference), rejected edits (insufficient funds, invalid index/amount/source, nothing changed), delete, and the three search functions.

#### Key Commits / PRs:
* `eac46e7` Feat: edit and delete transactions, filter by wallet, date, source
* `0919f4e` feat: add manage transactions UI and integrate into dashboard (PR #16)

---

### Week 6: Bug Fixes, Wallet Management Update & AI Declaration
* **Branches:** `debug/promptMenuChoice`, `test/WalletManagement`, `update/WalletTransferUI`, `reports/AI_declaration`, `update/Wallet_Management`

#### Tasks Completed:
- [x] **Wallet Management Bug Fixes (`NavigationFlow.cpp`, `handleWalletManagement`):**
  - Users can re-enter an ID after a validation error instead of being sent back to the menu.
  - Added clear error messages when an ID does not exist or already exists, for creating, editing and deleting a wallet.
- [x] **Wallet Management Update:**
  - Removed the "View Wallets Overview" option.
  - After each action, the user can press Enter to keep managing wallets, or enter any other input to return to the Dashboard.
- [x] **Wallet Transfer UI Update:**
  - Users can re-enter the source and destination wallet IDs on a validation error.
- [x] **Delete Transaction Confirmation (`EditTransaction.cpp`):**
  - Added a confirmation step before a transaction is deleted.
  - Deleting a transaction now removes only the record and does not reverse the wallet balance (changed on user demand).
- [x] **Input Handling Fix:**
  - `promptMenuChoice` now validates the full input line and rejects trailing characters.
- [x] **AI Usage Report:**
  - Added the AI usage declaration for the project.

#### Key Commits / PRs:
* `b8d0048` fix: validate full line input in promptMenuChoice to reject trailing characters (PR #17)
* `af8e11f` feat(UI): allow users to re-enter input on validation error (PR #18)
* `4c9d69e` Feat: allow users to re-enter source & destination ID on validation error; delete transaction without reversing money (PR #20)
* `cfb51b7`, `04542a6` report/AI_declaration (PR #19)
* `5209296` Update: Wallet Management feat (branch `update/Wallet_Management`)

---

## Cumulative Contributions & File Registry

| File / Component | Type | Responsibility / Description |
| :--- | :--- | :--- |
| `include/Wallet.h` | Header | Wallet entity (ID, name, balance, deposit/withdrawal) and `TransferResult` / `transferBetweenWallets` declarations |
| `src/Wallet.cpp` | Source | `transferBetweenWallets()` added alongside the wallet CRUD |
| `include/Transaction.h` | Header | Transaction entity and `TransactionType` enum |
| `src/Transaction.cpp` | Source | `printTrans()` (moved out of header to avoid multiple definitions) |
| `include/IncomeRecord.h`, `src/IncomeRecord.cpp` | Header / Source | Income input and processing |
| `include/ExpenseRecord.h`, `src/ExpenseRecord.cpp` | Header / Source | Expense input and processing |
| `include/InputValidator.h`, `src/InputValidator.cpp` | Header / Source | Parsing, re-prompt helpers, ID existence checks |
| `include/WalletTransferUI.h`, `src/WalletTransferUI.cpp` | Header / Source | Wallet transfer input, result messages, re-enter on invalid ID |
| `include/EditTransaction.h`, `src/EditTransaction.cpp` | Header / Source | Edit, delete (with confirmation) and search logic for transactions |
| `include/ManageTransactionUI.h`, `src/ManageTransactionUI.cpp` | Header / Source | Filter, edit and delete transactions interface |
| `src/NavigationFlow.cpp` | Source | `handleWalletManagement`: re-enter on invalid ID, ID exists / not found errors, continue-or-return flow |
| `test/test_WALLET_TRANSACTION.cpp` | Test Source | Tests for Wallet and Transaction |
| `test/test_income_expense.cpp` | Test Source | Tests for Income/Expense records |
| `test/test_validator.cpp` | Test Source | Tests for InputValidator |
| `test/test_wallet_crud.cpp` | Test Source | Wallet CRUD tests, extended with wallet transfer tests |
| `test/test_edit_transaction.cpp` | Test Source | Tests for edit, delete and search transactions |
| `IndividualReadme/NguyenPhuongHoangMinh_README.md` | Documentation | Personal weekly log and milestone tracker |

---
**Update date: 19/12/2026**