#ifndef NAVIGATIONFLOW_H
#define NAVIGATIONFLOW_H

#include "DynamicArray.h"
#include "Wallet.h"
#include "ExpenseCategory.h"
#include "IncomeSource.h"
#include "Transaction.h"
#include "RecurringTransaction.h"
#include "Dashboard.h"

void initializeApp(
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions,
    DynamicArray<RecurringTransaction>& recurringList,
    bool& hasChange
);

void handleRecordIncome(
    DynamicArray<Wallet>& wallets,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions,
    bool& hasChange
);

void handleRecordExpense(
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<Transaction>& transactions,
    bool& hasChange
);

void handleWalletManagement(
    DynamicArray<Wallet>& wallets,
    DynamicArray<Transaction>& transactions,
    DynamicArray<RecurringTransaction>& recurringList,
    bool& hasChange
);
//Add transaction management
void handleManageTransactions(
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions,
    bool& hasChange
);

void handleMasterDataManagement(
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions,
    DynamicArray<RecurringTransaction>& recurringList,
    bool& hasChange
);

void handleRecurringTransactions(
    DynamicArray<RecurringTransaction>& recurringList,
    DynamicArray<Transaction>& transactions,
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    bool& hasChange
);

void handleStatistics(
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions
);

void handlePersistence(
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions,
    DynamicArray<RecurringTransaction>& recurringList,
    bool& hasChange
);

void shutdownApp(
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions,
    DynamicArray<RecurringTransaction>& recurringList

);

void handleInvalidChoice();

#endif
