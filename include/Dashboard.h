#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <string>
#include "Wallet.h"
#include "DynamicArray.h"

enum class MenuAction {
    EXIT = 0,
    RECORD_INCOME = 1,
    RECORD_EXPENSE = 2,
    MANAGE_WALLETS = 3,
    MANAGE_TRANSACTIONS = 4,
    MANAGE_MASTER_DATA = 5,
    RECURRING_TRANSACTIONS = 6,
    STATISTICS_REPORTS = 7,
    PERSISTENCE_SETTINGS = 8,
    INVALID = -1
};

std::string formatCurrency(double amount);
double calculateTotalBalance(DynamicArray<Wallet>& wallets);
void renderDashboard(DynamicArray<Wallet>& wallets);
MenuAction promptMenuChoice();
void clearScreen();
void pauseScreen();

#endif
