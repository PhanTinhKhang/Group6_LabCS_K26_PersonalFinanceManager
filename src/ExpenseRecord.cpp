#include "../include/ExpenseRecord.h"
#include "../include/InputValidator.h"
#include "../include/UITheme.h"

bool inputExpense(Date &date, int &cateId, double &amount, int &walletId, std::string &desc, DynamicArray<ExpenseCategory>& expenses, DynamicArray<Wallet>& wallets) {
    std::cout << "----------Expense Record----------\n";
    readDate("Date: ", date);
    if (std::cin.eof()) return false;
    readInt("CategoryID: ", cateId);
    if (std::cin.eof()) return false;
    bool ok = false;
    int E_size = expenses.getSize();
    for(int i = 0; i < E_size; i++){
        if(cateId == expenses[i].get_id()){
            ok = true;
            break;
        }
    }
    if(!ok){
        std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to record expense. Please check Category ID.\n";
        return false;
    }
    ok = false;
    readDouble("Amount: ", amount);
    if (std::cin.eof()) return false;
    readInt("WalletID: ", walletId);
    if (std::cin.eof()) return false;
    int W_size = wallets.getSize();
    for(int i = 0; i < W_size; i++){
        if(walletId == wallets[i].get_ID()){
            ok = true;
            break;
        }
    }
    if(!ok){
        std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to record expense. Please check Wallet ID.\n";
        return false;
    }
    std::cout << "Description: ";
    std::getline(std::cin, desc);
    return true;
}

bool addExpense(DynamicArray<Wallet>& wallets, DynamicArray<ExpenseCategory>& categories,
                DynamicArray<Transaction>& transactions, const Date& date, int cateId,
                double amount, int walletId, const std::string& desc) {
    if (amount <= 0) return false;
    if (!existExpense(categories, cateId)) return false;
    int idx = findWalletIndexById(walletId, wallets);
    if (idx == -1) return false;

    if (!wallets[idx].Withdrawal(amount)) return false;
    transactions.push(Transaction(Expense, date, cateId, amount, walletId, desc));
    return true;
}