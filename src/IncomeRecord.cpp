#include "../include/IncomeRecord.h"
#include "../include/InputValidator.h"
#include "../include/UITheme.h"
#include <iostream>
#include <string>

bool inputIncome(Date &date, int &sourceId, double &amount, int &walletId, std::string &desc, DynamicArray<IncomeSource>& sources, DynamicArray<Wallet>& wallets) {
    std::cout << "-------------Income Record-------------\n";
    bool ok = false;
    readDate("Date: ", date);
    if (std::cin.eof()) return false;
    readInt("SourceID: ", sourceId);
    if (std::cin.eof()) return false;
    int S_size = sources.getSize();
    for(int i = 0; i < S_size; i++){
        if(sourceId == sources[i].get_id()){
            ok = true;
            break;
        }
    }
    if(!ok){
        std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to record income. Please check Source ID.\n";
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
        std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to record income. Please check Wallet ID.\n";
        return false;
    }
    std::cout << "Description: ";
    std::getline(std::cin, desc);
    return true;
}

bool addIncome(DynamicArray<Wallet>& wallets, DynamicArray<IncomeSource>& sources,
               DynamicArray<Transaction>& transactions, const Date& date, int sourceId,
               double amount, int walletId, const std::string& desc) {
    if (amount <= 0) return false;
    if (!existIncome(sources, sourceId)) return false;
    int idx = findWalletIndexById(walletId, wallets);
    if (idx == -1) return false;
    wallets[idx].Deposit(amount);
    transactions.push(Transaction(Income, date, sourceId, amount, walletId, desc));
    return true;
}