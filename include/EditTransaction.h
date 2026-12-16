#ifndef EDITTRANSACTION_H
#define EDITTRANSACTION_H

#include "DynamicArray.h"
#include "Transaction.h"
#include "IncomeSource.h"
#include "ExpenseCategory.h"
#include "Wallet.h"
#include "Date.h"

enum EditTransactionResult 
{EDIT_TRANS_SUCCEEDED, EDIT_TRANS_INVALID_INDEX,
EDIT_TRANS_INVALID_AMOUNT, EDIT_TRANS_WALLET_NOT_FOUND, 
EDIT_TRANS_INVALID_SOURCE, EDIT_TRANS_INSUFFICIENT_FUNDS};

enum DeleteTransactionResult
{DEL_TRANS_SUCCEEDED, DEL_TRANS_INVALID_INDEX,
DEL_TRANS_WALLET_NOT_FOUND, DEL_TRANS_CANNOT_REVERSE};

EditTransactionResult editTransaction
(DynamicArray<Transaction> &trans, DynamicArray<IncomeSource> &income,
DynamicArray<ExpenseCategory> &expense, DynamicArray<Wallet> &wallets, int index,
const Date& newDate, int NewSourceID, double amount, const std::string& Desc);

DeleteTransactionResult deleteTransaction
(DynamicArray<Transaction> &trans,
DynamicArray<Wallet> &wallets,
int index, bool keepBalance = false);

DynamicArray<int> findByWallet(DynamicArray<Transaction>& t, int walletId);
DynamicArray<int> findByDateRange(DynamicArray<Transaction>& t, const Date& from, const Date& to);
DynamicArray<int> findBySourceOrCategory(DynamicArray<Transaction>& t, TransactionType type, int id);
#endif