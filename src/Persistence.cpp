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
    DynamicArray<IncomeSource>& sources
) {
    createWallet(wallets, 1, "Physical Cash", 3450000.0);
    createWallet(wallets, 2, "Techcombank Debit", 18500000.0);
    createWallet(wallets, 3, "MoMo E-Wallet", 1500000.0);

    categories.push(ExpenseCategory(1, "Food & Dining"));
    categories.push(ExpenseCategory(2, "Transportation"));
    categories.push(ExpenseCategory(3, "House Rent"));
    categories.push(ExpenseCategory(4, "Utilities"));
    categories.push(ExpenseCategory(5, "Shopping"));

    sources.push(IncomeSource(1, "Monthly Salary"));
    sources.push(IncomeSource(2, "Project Bonus"));
    sources.push(IncomeSource(3, "Freelance"));
}
