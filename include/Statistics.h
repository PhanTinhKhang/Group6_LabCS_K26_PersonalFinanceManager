#ifndef STATISTICS_H
#define STATISTICS_H

#include "DynamicArray.h"
#include "Wallet.h"
#include "ExpenseCategory.h"
#include "IncomeSource.h"
#include "Transaction.h"
#include "InputValidator.h"
#include "Date.h"
#include "RecurringTransaction.h"
#include "Dashboard.h"


bool reportTimeBasedSummary(DynamicArray<Transaction>& transactions);
bool reportWalletBreakdown(
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions
);
bool reportMultiYearOverview(DynamicArray<Transaction>& transactions);
bool reportIncomeBreakdownBySource(
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions
);
bool reportExpenseBreakdownByCategory(
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<Transaction>& transactions
);

#endif