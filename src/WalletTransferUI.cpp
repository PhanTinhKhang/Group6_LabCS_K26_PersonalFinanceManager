#include "../include/WalletTransferUI.h"
#include "../include/InputValidator.h"
#include "../include/Dashboard.h"
#include "../include/UITheme.h"
#include <iostream>

static void printError(const std::string& msg) {
    std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR] " << Color::RESET << msg << "\n"; 
}

void handleWalletsTransfer(DynamicArray<Wallet>& wallets, bool& hasChange) {
    clearScreen();
    printHeader("TRANSFER BETWEEN WALLETS");

    if (wallets.getSize() < 2) {
        printError("You need at least two wallets to transfer money.");
        pauseScreen();
        return;
    }

    bool hasFundedWallet = false;
    for (int i = 0; i < wallets.getSize(); ++i) {
        if (wallets[i].get_BALANCE() > 0.0) {
            hasFundedWallet = true;
            break;
        }
    }
    if (!hasFundedWallet) {
        printError("All wallets have a zero balance. Record income or fund a wallet before transferring.");
        pauseScreen();
        return;
    }

    std::cout << " " << Color::BOLD << Color::WHITE << "Available Wallets:" << Color::RESET << "\n";
    viewWallets(wallets);
    std::cout << "\n";

    int fromId = 0, toId = 0;
    int from = -1;
    double amount = 0.0;
    bool ok = false;

    do {
        if (!readIntOrCancel("  ▸ Enter source wallet ID (or 0 to cancel): ", fromId)) {
            return;
        }
        from = findWalletIndexById(fromId, wallets);
        ok = false;
        if (from == -1) printError("Wallet not found, try again.");
        else if (wallets[from].get_BALANCE() <= 0) printError("This wallet is empty, choose another.");
        else ok = true;
    } while (!ok);

    do {
        if (!readIntOrCancel("  ▸ Enter destination wallet ID (or 0 to cancel): ", toId)) {
            return;
        }
        ok = false;
        if (!existWallet(wallets, toId)) printError("Wallet not found, try again.");
        else if (toId == fromId) printError("Must be different from source, try again.");
        else ok = true;
    } while (!ok);

    do {
        if (!readDoubleOrCancel("  ▸ Enter amount (VND, or 0 to cancel): ", amount)) {
            return;
        }
        ok = (amount <= wallets[from].get_BALANCE() + 0.0001);
        if (!ok) printError("Insufficient balance. Available: " + formatCurrency(wallets[from].get_BALANCE()));
    } while (!ok);

    TransferResult res = transferBetweenWallets(wallets, fromId, toId, amount);

    switch (res) {
        case TRANSFER_SUCCEEDED:  
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Transferred " << formatCurrency(amount)
                      << " from '" << getWalletNameById(fromId, wallets)
                      << "' to '" << getWalletNameById(toId, wallets) << "' successfully!\n";
            hasChange = true;
            break;

        case TRANSFER_INSUFFICIENT_FUNDS:
            printError("Insufficient balance in source wallet.");
            break;

        case TRANSFER_INVALID_AMOUNT:
            printError("Transferred amount must be positive.");
            break;

        case TRANSFER_SAME_WALLET: 
            printError("Source and Destination wallets must be different.");
            break;

        case TRANSFER_WALLET_NOT_FOUND:
            printError("Either source or destination wallet doesn't exist.");
            break;

        default:
            printError("Unknown transfer error occurred.");
            break;
    }

    pauseScreen();
}
