#include "../include/RecurringTransaction.h"
#include <iostream>

using namespace std;

int findRecurringTransactionIndexById(int id, DynamicArray<RecurringTransaction>& list) {
    int sz = list.getSize();
    for (int i = 0; i < sz; ++i) {
        if (list[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

bool createRecurringTransaction(
    DynamicArray<RecurringTransaction>& list,
    int id,
    TransactionType type,
    int srcCatId,
    int walletId,
    double amount,
    const Date& startDate,
    const Date& endDate,
    bool hasEnd,
    const std::string& desc,
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources
) {
    if (id <= 0 || amount <= 0.0) {
        return false;
    }
    if (findRecurringTransactionIndexById(id, list) != -1) {
        return false;
    }
    if (findWalletIndexById(walletId, wallets) == -1) {
        return false;
    }
    if (type == Expense) {
        int dummyIdx = -1;
        if (!search(srcCatId, categories, dummyIdx)) {
            return false;
        }
    } else if (type == Income) {
        int dummyIdx = -1;
        if (!search(srcCatId, sources, dummyIdx)) {
            return false;
        }
    } else {
        return false;
    }
    if (hasEnd && endDate.isBefore(startDate)) {
        return false;
    }

    Date normalizedEnd = hasEnd ? endDate : Date();
    list.push(RecurringTransaction(id, type, srcCatId, walletId, amount, startDate, normalizedEnd, hasEnd, "", desc));
    return true;
}

bool deleteRecurringTransaction(DynamicArray<RecurringTransaction>& list, int id) {
    int idx = findRecurringTransactionIndexById(id, list);
    if (idx == -1) {
        return false;
    }
    list.pop(idx);
    return true;
}

bool editRecurringAmount(DynamicArray<RecurringTransaction>& list, int id, double newAmount) {
    if (newAmount <= 0.0) {
        return false;
    }
    int idx = findRecurringTransactionIndexById(id, list);
    if (idx == -1) {
        return false;
    }
    list[idx].setAmount(newAmount);
    return true;
}

bool editRecurringWallet(DynamicArray<RecurringTransaction>& list, int id, int newWalletId, DynamicArray<Wallet>& wallets) {
    int idx = findRecurringTransactionIndexById(id, list);
    if (idx == -1) {
        return false;
    }
    if (findWalletIndexById(newWalletId, wallets) == -1) {
        return false;
    }
    list[idx].setWalletId(newWalletId);
    return true;
}

bool editRecurringEndDate(DynamicArray<RecurringTransaction>& list, int id, const Date& newEndDate, bool hasEnd) {
    int idx = findRecurringTransactionIndexById(id, list);
    if (idx == -1) {
        return false;
    }
    if (hasEnd && newEndDate.isBefore(list[idx].getStartDate())) {
        return false;
    }
    list[idx].setHasEndDate(hasEnd);
    list[idx].setEndDate(hasEnd ? newEndDate : Date());
    return true;
}

bool editRecurringDescription(DynamicArray<RecurringTransaction>& list, int id, const std::string& newDesc) {
    int idx = findRecurringTransactionIndexById(id, list);
    if (idx == -1) {
        return false;
    }
    list[idx].setDescription(newDesc);
    return true;
}

bool isRecurringActive(const RecurringTransaction& tx, const Date& currentDate) {
    if (currentDate.isBefore(tx.getStartDate())) {
        return false;
    }
    if (tx.getHasEndDate() && tx.getEndDate().isBefore(currentDate)) {
        return false;
    }
    return true;
}

