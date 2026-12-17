#ifndef EXPENSERECORD_H
#define EXPENSERECORD_H

#include "Wallet.h"
#include "Transaction.h"
#include "DynamicArray.h"
#include "ExpenseCategory.h"
#include "Date.h"
#include "InputValidator.h"
#include <string>

bool inputExpense(Date &date, int &cateId, double &amount,
                  int &walletId, std::string &desc, DynamicArray<ExpenseCategory>& expenses, DynamicArray<Wallet>& wallets);

bool addExpense(DynamicArray<Wallet>& wallets, DynamicArray<ExpenseCategory>& categories,
                DynamicArray<Transaction>& transactions, const Date& date, int cateId,
                double amount, int walletId, const std::string& desc);
#endif