#include "../include/RecurringTransaction.h"
#include "../include/Wallet.h"
#include "../include/Transaction.h"
#include "../include/DynamicArray.h"
#include "../include/Date.h"
#include "../include/IncomeSource.h"
#include "../include/ExpenseCategory.h"
#include <cassert>
#include <cmath>
#include <ctime>
#include <iostream>
#include <string>

static std::string makeCycleString(int month, int year) {
    return std::string(month < 10 ? "0" : "") + std::to_string(month) + "/" + std::to_string(year);
}

int main() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    int currM = ltm->tm_mon + 1;
    int currY = ltm->tm_year + 1900;
    int prevM = (currM == 1) ? 12 : currM - 1;
    int prevY = (currM == 1) ? currY - 1 : currY;
    int nextM = (currM == 12) ? 1 : currM + 1;
    int nextY = (currM == 12) ? currY + 1 : currY;
    
    std::string prevCycle = makeCycleString(prevM, prevY);
    std::string currCycle = makeCycleString(currM, currY);

    DynamicArray<Wallet> wallets;
    wallets.push(Wallet(1, "Techcombank Main", 5000000.0));
    wallets.push(Wallet(2, "Cash Wallet", 100000.0));

    DynamicArray<Transaction> transactions;
    DynamicArray<RecurringTransaction> recurringList;
    DynamicArray<ExpenseCategory> categories;
    DynamicArray<IncomeSource> sources;

    sources.push(IncomeSource(101, "Salary"));
    categories.push(ExpenseCategory(201, "Internet"));
    categories.push(ExpenseCategory(202, "Rent"));
    categories.push(ExpenseCategory(203, "Gym"));
    categories.push(ExpenseCategory(204, "Insurance"));

    Date prevStart(1, prevM, prevY);
    Date nextStart(1, nextM, nextY);
    Date nextEnd(Date::getDaysInMonth(nextM, nextY), nextM, nextY);
    Date prevEnd(Date::getDaysInMonth(prevM, prevY), prevM, prevY);

    recurringList.push(RecurringTransaction(1, Income, 101, 1, 15000000.0, prevStart, Date(), false, prevCycle, "Salary"));
    recurringList.push(RecurringTransaction(2, Expense, 202, 1, 3500000.0, prevStart, nextEnd, true, prevCycle, "Rent"));
    recurringList.push(RecurringTransaction(3, Expense, 201, 2, 250000.0, prevStart, Date(), false, prevCycle, "Internet"));
    recurringList.push(RecurringTransaction(4, Expense, 203, 1, 500000.0, nextStart, Date(), false, "", "Gym"));
    recurringList.push(RecurringTransaction(5, Expense, 204, 1, 200000.0, Date(1, 1, currY - 1), prevEnd, true, prevCycle, "Expired 1"));
    recurringList.push(RecurringTransaction(6, Expense, 204, 1, 200000.0, Date(1, 1, currY - 1), prevEnd, true, prevCycle, "Expired 2"));
    recurringList.push(RecurringTransaction(7, Expense, 201, 1, 100000.0, Date(31, 1, currY - 1), Date(), false, prevCycle, "Day 31 Ongoing"));

    bool hasChange = false;
    processRecurringTransactions(recurringList, transactions, wallets, categories, sources, hasChange);
    assert(hasChange);

    assert(transactions.getSize() == 3);
    assert(std::fabs(wallets[0].get_BALANCE() - 16400000.0) < 1e-6);
    assert(std::fabs(wallets[1].get_BALANCE() - 100000.0) < 1e-6);
    assert(recurringList.getSize() == 5);
    assert(findRecurringTransactionIndexById(5, recurringList) == -1);
    assert(findRecurringTransactionIndexById(6, recurringList) == -1);

    int idx1 = findRecurringTransactionIndexById(1, recurringList);
    int idx2 = findRecurringTransactionIndexById(2, recurringList);
    int idx3 = findRecurringTransactionIndexById(3, recurringList);
    int idx4 = findRecurringTransactionIndexById(4, recurringList);
    int idx7 = findRecurringTransactionIndexById(7, recurringList);
    assert(idx1 != -1 && recurringList[idx1].getLastAppliedMonth() == currCycle);
    assert(idx2 != -1 && recurringList[idx2].getLastAppliedMonth() == currCycle);
    assert(idx3 != -1 && recurringList[idx3].getLastAppliedMonth() == prevCycle);
    assert(idx4 != -1 && recurringList[idx4].getLastAppliedMonth() == "");
    assert(idx7 != -1 && recurringList[idx7].getLastAppliedMonth() == currCycle);

    int expectedDay = (31 > Date::getDaysInMonth(currM, currY)) ? Date::getDaysInMonth(currM, currY) : 31;
    assert(transactions[2].get_DATE().isEqual(Date(expectedDay, currM, currY)));

    hasChange = false;
    processRecurringTransactions(recurringList, transactions, wallets, categories, sources, hasChange);
    assert(!hasChange);
    assert(transactions.getSize() == 3);
    assert(std::fabs(wallets[0].get_BALANCE() - 16400000.0) < 1e-6);

    assert(createRecurringTransaction(recurringList, 8, Expense, 202, 1, 1000000.0, prevStart, nextEnd, true, "New rule", wallets, categories, sources));
    assert(!createRecurringTransaction(recurringList, 8, Expense, 202, 1, 1000000.0, prevStart, nextEnd, true, "Duplicate", wallets, categories, sources));
    assert(!createRecurringTransaction(recurringList, 9, Expense, 202, 99, 1000000.0, prevStart, nextEnd, true, "Bad wallet", wallets, categories, sources));
    assert(editRecurringAmount(recurringList, 8, 1200000.0));
    assert(!editRecurringAmount(recurringList, 8, -10.0));
    assert(editRecurringWallet(recurringList, 8, 2, wallets));
    assert(editRecurringEndDate(recurringList, 8, Date(), false));
    assert(editRecurringDescription(recurringList, 8, "Updated rule"));
    assert(isRecurringActive(recurringList[findRecurringTransactionIndexById(8, recurringList)], Date(15, currM, currY)));
    assert(deleteRecurringTransaction(recurringList, 8));
    assert(!deleteRecurringTransaction(recurringList, 8));

    std::cout << "All RecurringManager unit tests passed!\n";
    return 0;
}
