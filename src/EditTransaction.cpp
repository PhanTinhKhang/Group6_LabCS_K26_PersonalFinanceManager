#include "../include/EditTransaction.h"
#include "../include/InputValidator.h"
EditTransactionResult editTransaction
(DynamicArray<Transaction> &trans, DynamicArray<IncomeSource> &income,
DynamicArray<ExpenseCategory> &expense, DynamicArray<Wallet> &wallets, int index,
const Date& newDate, int NewSourceID, double newAmount, const std::string& newDesc) {
    if(index < 0 || index >= trans.getSize()) return EDIT_TRANS_INVALID_INDEX;
    if(newAmount <= 0) return EDIT_TRANS_INVALID_AMOUNT;
    Transaction& t = trans[index];
    int w = findWalletIndexById(t.get_WALLET(),wallets);
    if(w == -1) return EDIT_TRANS_WALLET_NOT_FOUND;

    bool Type = 
    (t.get_TYPE() == Income) ? existIncome(income,NewSourceID) : existExpense(expense,NewSourceID);
    if(!Type) return EDIT_TRANS_INVALID_SOURCE;

    double delta = newAmount - t.get_AMOUNT();
    double newBalance = wallets[w].get_BALANCE() + (t.get_TYPE() == Income ? delta : -delta);
    if(newBalance < -0.0001) return EDIT_TRANS_INSUFFICIENT_FUNDS;
    if(newBalance < 0.0) newBalance = 0.0;
    
    wallets[w].set_BALANCE(newBalance);
    t.set_AMOUNT(newAmount);
    t.set_DATE(newDate);
    t.set_DESC(newDesc);
    t.set_SOURCE_OR_CATEGORY_ID(NewSourceID);

    return EDIT_TRANS_SUCCEEDED;
}

DeleteTransactionResult deleteTransaction
(DynamicArray<Transaction> &trans,
DynamicArray<Wallet> &wallets,
int index, bool keepBalance) {
    if(index < 0 || index >= trans.getSize()) return DEL_TRANS_INVALID_INDEX;
    
    if(keepBalance) {
        trans.pop(index);
        return DEL_TRANS_SUCCEEDED;
    }

    Transaction& t = trans[index];
    int w = findWalletIndexById(t.get_WALLET(),wallets);
    if(w == -1) return DEL_TRANS_WALLET_NOT_FOUND;

    if(t.get_TYPE() == Income) {
        if(!wallets[w].Withdrawal(t.get_AMOUNT())) return DEL_TRANS_CANNOT_REVERSE;
    } else {
        wallets[w].Deposit(t.get_AMOUNT());
    }

    trans.pop(index);
    return DEL_TRANS_SUCCEEDED;
}

DynamicArray<int> findByWallet(DynamicArray<Transaction>& t, int walletId) {
    DynamicArray<int> Indices;
    for (int i = 0; i < t.getSize(); i++)
        if (t[i].get_WALLET() == walletId) Indices.push(i);
    return Indices;
}

DynamicArray<int> findByDateRange(DynamicArray<Transaction>& t, const Date& from, const Date& to) {
    DynamicArray<int> Indices;
    for (int i = 0; i < t.getSize(); i++)
        if (t[i].get_DATE().isInRange(from, to)) Indices.push(i);
    return Indices;
}

DynamicArray<int> findBySourceOrCategory(DynamicArray<Transaction>& t, TransactionType type, int id) {
    DynamicArray<int> Indices;
    for (int i = 0; i < t.getSize(); i++)
        if (t[i].get_TYPE() == type && t[i].get_SOURCE_OR_CATEGORY_ID() == id) Indices.push(i);
    return Indices;
}