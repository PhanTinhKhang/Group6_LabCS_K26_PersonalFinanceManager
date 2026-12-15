#include "../include/Persistence.h"
#include "../include/FileStorage.h"

bool saveDataToFile(
    const std::string& filename,
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions,
    DynamicArray<RecurringTransaction>& recurringList
) {
    return save(wallets, categories, sources, transactions, recurringList, filename);
}

bool loadDataFromFile(
    const std::string& filename,
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources,
    DynamicArray<Transaction>& transactions,
    DynamicArray<RecurringTransaction>& recurringList
) {
    return load(wallets, categories, sources, transactions, recurringList, filename);
}

void seedDefaultData(
    DynamicArray<Wallet>& wallets,
    DynamicArray<ExpenseCategory>& categories,
    DynamicArray<IncomeSource>& sources, DynamicArray<Transaction>& trans,
    DynamicArray<RecurringTransaction>& recurs
) {
    default_data(wallets, categories, sources, trans, recurs);
}