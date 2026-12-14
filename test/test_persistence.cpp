#include "../include/Persistence.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>

int main() {
    const std::string testFile = "test_persist_tmp.bin";

    DynamicArray<Wallet> wallets;
    DynamicArray<ExpenseCategory> categories;
    DynamicArray<IncomeSource> sources;
    DynamicArray<Transaction> transactions;
    DynamicArray<RecurringTransaction> recurringList;

    createWallet(wallets, 1, "Cash", 1500000.50);
    createWallet(wallets, 2, "Bank", 20000000.0);
    add(categories, ExpenseCategory(10, "Food"));
    add(sources, IncomeSource(20, "Salary"));
    transactions.push(Transaction(Income, Date(5, 12, 2026), 20, 500000.0, 1, "Freelance"));
    transactions.push(Transaction(Expense, Date(6, 12, 2026), 10, 45000.25, 2, ""));
    recurringList.push(RecurringTransaction(1, Income, 20, 2, 15000000.0, Date(1, 1, 2026), Date(), false, "12/2026", "Monthly Salary"));
    recurringList.push(RecurringTransaction(2, Expense, 10, 1, 3500000.0, Date(1, 6, 2026), Date(31, 12, 2026), true, "", "Rent"));

    assert(saveDataToFile(testFile, wallets, categories, sources, transactions, recurringList));

    DynamicArray<Wallet> wOut;
    DynamicArray<ExpenseCategory> cOut;
    DynamicArray<IncomeSource> sOut;
    DynamicArray<Transaction> tOut;
    DynamicArray<RecurringTransaction> rOut;

    assert(loadDataFromFile(testFile, wOut, cOut, sOut, tOut, rOut));
    assert(wOut.getSize() == 2);
    assert(wOut[0].get_ID() == 1 && wOut[0].get_NAME() == "Cash" && std::fabs(wOut[0].get_BALANCE() - 1500000.50) < 1e-6);
    assert(cOut.getSize() == 1 && cOut[0].get_id() == 10 && cOut[0].get_name() == "Food");
    assert(sOut.getSize() == 1 && sOut[0].get_id() == 20 && sOut[0].get_name() == "Salary");
    assert(tOut.getSize() == 2);
    assert(tOut[0].get_DESC() == "Freelance" && tOut[1].get_DESC() == "");
    assert(rOut.getSize() == 2);
    assert(rOut[0].getHasEndDate() == false && rOut[0].getLastAppliedMonth() == "12/2026");
    assert(rOut[1].getHasEndDate() == true && rOut[1].getEndDate().isEqual(Date(31, 12, 2026)));

    assert(!loadDataFromFile("missing_persistence_file.bin", wOut, cOut, sOut, tOut, rOut));
    assert(wOut.getSize() == 2);

    std::ofstream badOut(testFile.c_str(), std::ios::binary);
    badOut << "INVALID_FILE";
    badOut.close();
    assert(!loadDataFromFile(testFile, wOut, cOut, sOut, tOut, rOut));
    assert(wOut.getSize() == 2);

    std::remove(testFile.c_str());
    std::cout << "All Persistence unit tests passed!\n";
    return 0;
}
