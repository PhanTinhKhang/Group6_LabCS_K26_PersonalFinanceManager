#include "../include/RecurringTransaction.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>

void processRecurringTransactions(
    DynamicArray<RecurringTransaction>& recurringList,
    DynamicArray<Transaction>& transactions,
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources, bool& hasChange
) {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    int currentMonth = ltm->tm_mon + 1;
    int currentYear = ltm->tm_year + 1900;
    std::ostringstream oss;
    oss << (currentMonth < 10 ? "0" : "") << currentMonth << "/" << currentYear;
    std::string currentCycleStr = oss.str();
    std::string altCycleStr = std::to_string(currentMonth) + "/" + std::to_string(currentYear);

    std::cout << "  -> Periodic transaction review for the cycle: " << currentCycleStr << "...\n";
    for (int i = 0; i < recurringList.getSize(); ) {
        RecurringTransaction& tx = recurringList[i];
        std::string lastApplied = tx.getLastAppliedMonth();
        std::string itemName = (tx.getType() == Income)
                ? getSourceNameById(tx.getSourceOrCatId(), sources)
                : getCategoryNameById(tx.getSourceOrCatId(), categories);
        if (lastApplied == currentCycleStr || lastApplied == altCycleStr) {
            ++i;
            continue;
        }
        Date start = tx.getStartDate();
        if (currentYear < start.getYear() || (currentYear == start.getYear() && currentMonth < start.getMonth())) {
            ++i;
            continue;
        }
        if (tx.getHasEndDate()) {
            Date end = tx.getEndDate();
            if (currentYear > end.getYear() || (currentYear == end.getYear() && currentMonth > end.getMonth())) {
                recurringList.pop(i);
                std::cout << "     [/] Remove #" << itemName
                          << ": Transaction expired\n";
                continue;
            }
        }
        int walletIndex = -1;
        for (int w = 0; w < wallets.getSize(); ++w) {
            if (wallets[w].get_ID() == tx.getWalletId()) {
                walletIndex = w;
                break;
            }
        }
        if (walletIndex == -1) {
            std::cout << "     [!] Skip #" << itemName
                      << ": Wallet ID not found '" << tx.getWalletId() << "'\n";
            ++i;
            continue;
        }
        bool walletUpdated = false;
        if (tx.getType() == Income) {
            wallets[walletIndex].Deposit(tx.getAmount());
            walletUpdated = true;
            hasChange = true;
        } else if (tx.getType() == Expense) {
            if (wallets[walletIndex].Withdrawal(tx.getAmount())) {
                walletUpdated = true;
                hasChange = true;
            } else {
                std::cout << "     [X] Processing #" << itemName
                          << " failed: Wallet '" << wallets[walletIndex].get_NAME()
                          << "' (" << tx.getWalletId() << ") does not have a sufficient balance for the payment "
                          << std::fixed << std::setprecision(0) << tx.getAmount() << " VND!\n";
            }
        }

        if (walletUpdated) {
            int maxDay = Date::getDaysInMonth(currentMonth, currentYear);
            int txDay = (start.getDay() > maxDay) ? maxDay : start.getDay();
            Date txDate(txDay, currentMonth, currentYear);
            transactions.push(Transaction(
                tx.getType(),
                txDate,
                tx.getSourceOrCatId(),
                tx.getAmount(),
                tx.getWalletId(),
                tx.getDescription()
            ));
            tx.setLastAppliedMonth(currentCycleStr);
            std::cout << "     [" << (tx.getType() == Income ? "+" : "-") << "] "
                      << (tx.getType() == Income ? "Income " : "Expense")
                      << " [" << itemName << "] : "
                      << (tx.getType() == Income ? "+" : "-")
                      << std::fixed << std::setprecision(0) << tx.getAmount() << " VND -> Wallet: "
                      << wallets[walletIndex].get_NAME() << " (" << tx.getWalletId() << ")\n";
        }
        ++i;
    }
    std::cout.unsetf(std::ios::fixed);
    std::cout << std::setprecision(6);
}
