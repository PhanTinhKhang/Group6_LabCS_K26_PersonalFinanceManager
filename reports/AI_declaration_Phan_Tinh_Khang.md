# AI Declaration

## 1. General Information

* **Group number:** Group6
* **Student Name:** Phan Tịnh Khang
* **Student ID:** 26125034
* **Course:** Introduction to Computer Science (CS160) - APCS26 - HCMUS

## 2. General Statement

Generally, I used AI for learning C++ concepts, resolving issues, and reviewing my code for edge cases and bugs. For all suggestions or explanations provided by AI, I carefully reviewed, understood the underlying logic, and implemented everything myself.

## 3. Details of AI Tools Used

### 1. Project Folder Structure & `.gitignore`
* **Tool:** Gemini (Neon / Hydrogen), Google (`gemini.google.com`)
* **Prompt:** *"How should I organize folders for a multi-file C++ project with my team, and what files should I put in `.gitignore`?"*
* **Purpose:** I asked this to learn how to set up a clean C++ repository structure for team collaboration.
* **AI Response:**
  > Setting up a clean folder structure early will save your team a lot of headaches once everyone starts adding files and merging branches. Here is a standard layout commonly used for small-to-medium C++ projects:
  >
  > **1. Recommended Folder Structure**
  > ```text
  > ProjectRoot/
  > ├── include/          # Header files (.h) with class declarations & function prototypes
  > ├── src/              # Source files (.cpp) with implementations and main.cpp
  > ├── test/             # Standalone unit test files (test_*.cpp)
  > ├── docs/             # Design notes, documentation, or individual logs
  > ├── Makefile          # Build script (optional, or tasks.json)
  > ├── README.md         # Project overview and build instructions
  > └── .gitignore        # Files/folders Git should ignore
  > ```
  >
  > **Why separate `include/` and `src/`?**
  > - Teammates only need to read the `.h` files in `include/` to understand what functions/classes are available without digging through implementation details.
  > - When compiling, you simply pass `-Iinclude` to `g++` (for example: `g++ -std=c++17 -Iinclude src/*.cpp -o app`), so `#include "MyClass.h"` works cleanly from anywhere.
  >
  > **2. Essential Rules for `.gitignore`**
  > A good `.gitignore` prevents teammates from accidentally committing compiled binaries or OS-specific clutter that causes merge conflicts:
  > ```gitignore
  > # Compiled binaries and object files
  > *.exe
  > *.out
  > *.o
  > *.obj
  > build/
  >
  > # Runtime / temporary test data files
  > *.bin
  > *.dat
  >
  > # OS & Editor clutter
  > .DS_Store
  > Thumbs.db
  > .vscode/
  > ```
  > **Tip for team workflow:** Keep `main` always compilable. Have each member work on their own feature branch (or clearly separate module files), and agree on `#include` naming early so you do not run into case-sensitivity issues across Windows and macOS/Linux.

---

### 2. Building a Custom Dynamic Array with Pointers
* **Tool:** Gemini (Neon / Hydrogen), Google (`gemini.google.com`)
* **Prompt:** *"If I have to write my own dynamic array class in C++ using pointers instead of `std::vector`, what things should I be careful about?"*
* **Purpose:** I used AI to understand manual memory management and avoid memory leaks or crashes when writing my own container class.
* **AI Response:**
  > Writing your own `DynamicArray<T>` is a great exercise in manual memory management, because in C++ raw pointers do not clean up or copy themselves automatically like `std::vector` does. Here are the most important things to watch out for:
  >
  > **1. Separate `size` and `capacity` (Doubling Strategy)**
  > - `size` is how many elements are currently stored.
  > - `capacity` is how much memory is currently allocated (`new T[capacity]`).
  > - Start with a small capacity like `4`. Whenever `size == capacity` and you want to `push`, allocate a new block of size `capacity * 2`, copy the existing elements over, `delete[] data;`, and point `data` to the new block. Doubling avoids reallocating on every single `push`.
  >
  > **2. Implement the "Rule of Three" (Critical!)**
  > If a class manages raw dynamic memory (`T* data`), the compiler's default destructor and copy operations will just copy the pointer address (a **shallow copy**). If you pass a `DynamicArray` by value or assign `arr2 = arr1;`, both objects point to the same memory—when one goes out of scope, `delete[]` frees the memory, and the second one crashes with a **double-free**!
  > Always write all three:
  > - **Destructor (`~DynamicArray()`):** calls `delete[] data;`.
  > - **Copy Constructor (`DynamicArray(const DynamicArray& other)`):** allocates a brand new `new T[other.capacity]` and copies elements one by one.
  > - **Copy Assignment (`DynamicArray& operator=(const DynamicArray& other)`):** first checks `if (this == &other) return *this;`, then frees old `data`, allocates new memory, copies elements, and returns `*this`.
  >
  > **3. Bounds Checking & Safe Removal**
  > - In `insert(elem, index)`: check `if (index < 0 || index > size) return;` before shifting elements right from `size` down to `index + 1`.
  > - In `pop(index)`: check `if (index < 0 || index >= size) return T();`, save `data[index]`, shift elements left, decrement `size`, and return the saved copy.
  > - Remember to put the entire template class definition inside the `.h` file, because C++ templates must be visible at compile time wherever they are instantiated.
  >
  > **4. Add `const` Overloads**
  > If a helper function takes `const DynamicArray<T>& arr`, it cannot call non-const methods. Make sure `getSize() const` and `const T& operator[](int index) const` are marked `const`.

---

### 3. Date Validation & Parsing Strings in C++
* **Tool:** Gemini (Neon / Hydrogen), Google (`gemini.google.com`)
* **Prompt:** *"In C++, how do I check if a date (day, month, year) is valid including leap years, and how can I convert a string like `dd/mm/yyyy` into integers?"*
* **Purpose:** I asked this to refresh my knowledge on calendar rules and string stream parsing before coding a `Date` class.
* **AI Response:**
  > Handling dates cleanly requires both calendar math for validation and careful parsing so bad user input never slips into your objects.
  >
  > **1. Checking if a Date is Valid**
  > Keep `day`, `month`, and `year` as `private` fields and only allow changes through a `setDate(int d, int m, int y)` method that returns `bool`:
  > - **Year & Month:** Reject unrealistic years (for example, `< 1900` or `> 2100`) and check `1 <= m <= 12`.
  > - **Leap Year Rule:** A year is a leap year if it is divisible by 4, **except** century years unless they are also divisible by 400:
  >   ```cpp
  >   bool isLeapYear(int y) {
  >       return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
  >   }
  >   ```
  > - **Days in Month:** Return `31` for Jan/Mar/May/Jul/Aug/Oct/Dec, `30` for Apr/Jun/Sep/Nov, and `isLeapYear(y) ? 29 : 28` for Feb. Then verify `1 <= d && d <= getDaysInMonth(m, y)`.
  >
  > **2. Splitting a `"dd/mm/yyyy"` String with `std::stringstream`**
  > Instead of manually finding `'/'` indices with `.find()` and `.substr()`, `<sstream>` makes parsing much cleaner:
  > ```cpp
  > std::stringstream ss(str);
  > int d, m, y;
  > char sep1, sep2;
  > if (ss >> d >> sep1 >> m >> sep2 >> y) {
  >     if ((sep1 == '/' || sep1 == '-') && (sep2 == '/' || sep2 == '-')) {
  >         // Also check if there is trailing garbage!
  >         char extra;
  >         if (!(ss >> extra) && temp.setDate(d, m, y)) {
  >             return true;
  >         }
  >     }
  > }
  > ```
  > Notice the extra `!(ss >> extra)` check—this stops invalid strings like `"12/05/2026abc"` from partially passing! And for formatting back into `"05/03/2026"`, `std::ostringstream` lets you pad single-digit days/months with a leading `'0'`.

---

### 4. Multi-File Compilation Errors & Header Best Practices
* **Tool:** Gemini (Neon / Hydrogen), Google (`gemini.google.com`)
* **Prompt:** *"Why do I get a 'multiple definition' error when I write function code in a `.h` file and include it in two `.cpp` files? Also, is it bad to put `using namespace std;` in `.h` files?"*
* **Purpose:** I used AI to understand how the C++ compiler and linker work when combining code from multiple teammates.
* **AI Response:**
  > This is one of the most common hurdles when moving from single-file programs to multi-file C++ projects. It comes down to the **One Definition Rule (ODR)**.
  >
  > **1. Why `multiple definition` Happens**
  > When you compile `a.cpp` and `b.cpp`:
  > 1. The preprocessor literally copy-pastes the contents of `#include "helper.h"` into `a.cpp`, and also copy-pastes it into `b.cpp`.
  > 2. Include guards (`#ifndef HELPER_H ... #endif`) only prevent a header from being included **twice inside the same `.cpp` file**—they do NOT stop `a.cpp` and `b.cpp` from each seeing it once!
  > 3. If `helper.h` contains a full function definition like `void printMenu() { ... }`, both `a.o` and `b.o` end up containing compiled machine code for `printMenu()`. When the linker merges `a.o` and `b.o`, it sees two identical functions and fails with `multiple definition of printMenu()`.
  >
  > **How to fix it:**
  > - Put **only declarations** (`void printMenu();`) inside `.h` files.
  > - Put **implementations** (`void printMenu() { ... }`) inside a single corresponding `.cpp` file.
  > - *(Exceptions where code belongs in `.h`: `class` templates, tiny inline getter/setters written inside the `class { ... }` body, or functions explicitly marked `inline`.)*
  >
  > **2. Why `using namespace std;` in `.h` Files is Bad Practice**
  > - Anything in a `.h` file gets injected into every `.cpp` file that includes it (directly or indirectly).
  > - Putting `using namespace std;` in a header dumps hundreds of standard names (`count`, `list`, `search`, `left`, `right`, `data`) into the global namespace for everyone in the team, often leading to mysterious ambiguous-symbol compiler errors.
  > - Always write `std::string`, `std::cout`, etc. inside `.h` files. Keep `using namespace std;` (if used at all) strictly inside `.cpp` files.
  >
  > **Bonus Tip on Portability:** Avoid `<bits/stdc++.h>` (it is GCC-specific and fails on macOS Clang or Visual Studio MSVC) and make sure the capitalization in `#include "FileName.h"` matches the actual filename on disk, because Linux/macOS filesystems are case-sensitive even though Windows is not.

---

### 5. Console Input Skipping (`getline`) & `double` Precision Issues
* **Tool:** Gemini (Neon / Hydrogen), Google (`gemini.google.com`)
* **Prompt:** *"Why does `getline` sometimes get skipped after `cin >>` in C++, and why do `double` numbers sometimes leave tiny decimal errors instead of exact `0`?"*
* **Purpose:** I asked this to learn why console input bugs and tiny decimal inaccuracies happen in C++ programs.
* **AI Response:**
  > Both of these issues trip up almost everyone building interactive C++ console apps!
  >
  > **1. Why `std::getline` Gets Skipped After `cin >>`**
  > When the user types `42` and presses `Enter`, the input stream contains `"42\n"`:
  > - `std::cin >> num;` reads `42` and **stops right before `'\n'`**, leaving `'\n'` sitting in the input buffer.
  > - When you later call `std::getline(std::cin, text);`, `getline` sees that leftover `'\n'` immediately, thinks the user pressed Enter on an empty line, and returns `""` without waiting!
  >
  > **Two ways to fix it:**
  > - **Quick fix:** Call `std::cin.ignore(10000, '\n');` (or `#include <limits>` with `std::numeric_limits<std::streamsize>::max()`) after `cin >>` before switching to `getline`.
  > - **Best fix (much safer):** Never mix `cin >>` and `getline`. Read **every** input line using `std::getline`, trim whitespace, and then parse numbers yourself (using `std::stoi`/`std::stod` or `stringstream` and checking that no trailing letters remain, like `"1abc"`). That way, leftover newlines never happen and bad inputs cannot break `std::cin` into a fail state.
  >
  > **2. Why `double` Leaves Tiny Errors Instead of Exact `0`**
  > Floating-point types (`float`, `double`) store numbers in binary (base 2), not base 10. Just like `1/3` cannot be written cleanly in decimal (`0.3333...`), simple base-10 decimals like `0.1` or `0.2` are infinite repeating fractions in binary.
  > - After several additions and subtractions, a value that should mathematically be `0` can end up as `1.4e-14` or `-2.8e-14`.
  > - That causes two nasty bugs: checking `if (balance < 0)` or `if (amount <= balance)` can fail by `1e-14`, and printing `-2.8e-14` with `std::fixed << std::setprecision(2)` outputs **`-0.00`**!
  > - **How to handle it:** Use a small tolerance (epsilon, e.g., `0.0001` for 2-decimal currency) in comparisons: check `amount <= balance + 0.0001`, clamp tiny negatives to `0.0`, and when formatting for display, snap values in `(-0.005, 0.005)` to `0.0` before checking if it is negative. Also remember that `std::cout << std::fixed << std::setprecision(2)` persists on `std::cout` until you restore default flags (`std::cout.unsetf(std::ios::fixed)`).

---

### 6. Handling Deletion of Linked Records in a Management App
* **Tool:** Gemini (Neon / Hydrogen), Google (`gemini.google.com`)
* **Prompt:** *"In a management app, if the user wants to delete an item like a category or account, but old records still use its ID, how should I handle it?"*
* **Purpose:** I asked this to decide on a safe design approach for deleting items without breaking existing records.
* **AI Response:**
  > This is a classic **referential integrity** problem in software design. Suppose a transaction record stores `walletId = 2` or `categoryId = 3`. If you simply delete Wallet #2 from the wallets array without checking, every transaction referencing ID `2` becomes orphaned—your reports and tables will either crash or show `"Unknown"`.
  >
  > There are three standard strategies to handle this safely:
  > 1. **Restrict (Block Deletion — Safest for Financial History):**
  >    Before deleting a wallet or category, scan your historical records array. If any record references that ID, refuse the deletion and print a clear message explaining why (e.g., *"Cannot delete because existing transactions use this ID"*). This guarantees old reports remain 100% accurate.
  > 2. **Cascade Delete (Good for Scheduled / Future Rules):**
  >    If no historical records exist, or if you have automatic recurring templates tied to that wallet/category, you can automatically remove those dependent templates when the parent is deleted so they do not try to run on a missing ID later.
  > 3. **Soft Delete (`isActive` flag):**
  >    Instead of removing the object from memory, add a `bool isActive` field and set it to `false`. Old records can still look up its name, while dropdown menus hide it from new entries.
  >
  > **Recommendation for your project:** A hybrid of **(1) + (2)** works very well without complicating your data model: block deleting any item referenced by past records, and if it is safe to delete, automatically clean up any linked recurring rules and inform the user how many rules were removed.

---

### 7. Code Review & Testing Suggestions
* **Tool:** Antigravity (AI Code Review Assistant)
* **Prompt:** *"Can you review my C++ project code to see if there are any bugs, messy formatting, or edge cases I missed, and suggest what tests I should write?"*
* **Purpose:** After finishing and integrating our modules, I used Antigravity as a reviewer to catch hidden bugs, verify edge cases, and suggest unit test coverage.
* **AI Response:**
  > I reviewed your integrated codebase across all modules (`include/`, `src/`, `test/`). The overall structure is clean, compiles cleanly without STL containers, and separates responsibilities well. Here are the specific bugs, edge cases, and test improvements I noticed during the review:
  >
  > **1. Potential Logic & Precision Bugs**
  > - **Floating-point edge cases in balances:** Direct comparisons like `amount <= BALANCE` in `Wallet::Withdrawal()` and `newBalance < 0` in `editTransaction()` can reject valid operations when `double` arithmetic leaves a tiny `1e-13` error. Add a small `0.0001` epsilon tolerance and clamp small negative values to `0.0`. Likewise, in `formatCurrency()`, snap values in `(-0.005, 0.005)` to `0.0` before checking `< 0.0` so you never display `-0.00 VND`.
  > - **Recurring expiration removal loop:** In `processRecurringTransactions()`, deleting expired rules via `pop(i)` inside a forward `for` loop with `++i` skips the next element and can trigger out-of-bounds reads when `getSize()` shrinks. Only increment `i` when you do *not* `pop(i)`. Also consider using an explicit `bool hasEndDate` flag instead of relying on a magic sentinel date.
  > - **Missing-file contract in persistence:** Ensure your binary `load()` function returns `false` without mutating caller arrays when the file cannot be opened (`!fin`). Otherwise, reloading from disk when no file exists will unexpectedly overwrite unsaved in-memory data with defaults.
  >
  > **2. Input Validation & Console UX**
  > - **`pauseScreen()` buffer leftover:** Using `std::cin.get()` after prior `cin` operations can skip pauses; read a full line with `std::getline` instead.
  > - **Large VND amounts:** `parseDouble()` currently caps the integer part at 9 digits (`< 1,000,000,000`), which rejects entries of 1 billion VND or more. Raising the limit to 12 digits still fits safely inside `long long` and `double` precision.
  > - **Early duplicate ID check:** In wallet creation, checking `existWallet(wallets, id)` right after reading the ID saves the user from typing the name and balance before seeing an `"already exists"` error.
  > - **Table alignment & `cout` state:** Truncate long names/descriptions with `"..."` in `printFilteredTransactionsTable()` so wide text does not break ASCII table borders, and reset `std::cout` `fixed`/`setprecision` flags after printing statistics reports.
  >
  > **3. Suggested Unit Test Cases (`<cassert>`)**
  > Make sure your test suite verifies these scenarios automatically:
  > - `DynamicArray`: reallocation beyond initial capacity, `pop`/`insert` out-of-bounds safety, and deep copying via Copy Constructor / `operator=`.
  > - `Date`: leap years (e.g., `29/02/2024` valid vs `29/02/2023` invalid), month boundaries, `isInRange`, and `fromString` error handling.
  > - `RecurringTransaction` & `RecurringManager`: dynamic current-month triggers, end-of-month day clamping (e.g., day `31` in a 30-day or 28-day month), and safe expired-rule cleanup.
  > - `Persistence`: returning `false` on a missing file without altering existing arrays, plus a full save -> clear -> load round-trip check.

## 4. Statement of Responsibility

I hereby confirm that:

1. No confidential, proprietary, or unauthorized personal data was uploaded to public AI platforms.
2. I bear full responsibility for the accuracy, originality, and integrity of the final submitted content, including any potential errors or omissions.
