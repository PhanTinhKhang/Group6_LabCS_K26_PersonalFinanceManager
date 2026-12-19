#include "../include/NavigationFlow.h"
#include "../include/Persistence.h"
#include "../include/IncomeRecord.h"
#include "../include/ExpenseRecord.h"
#include "../include/InputValidator.h"
#include "../include/UITheme.h"
#include "../include/Statistics.h"
#include "../include/WalletTransferUI.h"
#include "../include/EditTransaction.h"
#include "../include/FileStorage.h"
#include <iomanip>
#include <iostream>
using namespace std;
static bool pauseSubmenu() {
    std::string input;
    while(true) {
        std::cout << "\n " << Color::GRAY << " Press [Enter] to continue (or any non-zero number to return): " << Color::RESET;
        if(!std::getline(std::cin, input)) {
            return false;
        }

        if(input.empty()) {
            return true;
        }

        int num = 0;
        if(parseInt(input,num) && num != 0) {
            return false;
        }
        std::cout << "  " << Color::BOLD << Color::RED << "[!]" << Color::RESET 
                  << " Invalid input. Press [Enter] or enter a non-zero number.\n";
    }
}
static int readSubmenuChoice(const std::string &prompt, int minChoice, int maxChoice)
{
    while (true)
    {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
        {
            return (minChoice <= 0) ? 0 : minChoice;
        }
        std::string trimmed = trimInput(line);
        if (trimmed == "0" && minChoice <= 0 && maxChoice >= 0)
        {
            return 0;
        }
        int val = 0;
        if (parseInt(trimmed, val) && val >= minChoice && val <= maxChoice)
        {
            return val;
        }
        std::cout << " " << Color::BOLD << Color::RED << "[!]" << Color::RESET << " Invalid choice. Please enter a number from " << minChoice << " to " << maxChoice << ".\n";
    }
}

static std::string readNonEmptyLine(const std::string &prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
        {
            return "";
        }
        std::string trimmed = trimInput(line);
        if (!trimmed.empty())
        {
            return trimmed;
        }
        std::cout << " " << Color::BOLD << Color::RED << "[!]" << Color::RESET << " Input cannot be empty. Please try again.\n";
    }
}

static double readNonNegativeBalance(const std::string &prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
        {
            return 0.0;
        }
        std::string trimmed = trimInput(line);
        if (!trimmed.empty())
        {
            bool allZeroOrDot = true;
            int sepCount = 0;
            bool hasDigit = false;
            for (size_t i = 0; i < trimmed.size(); ++i)
            {
                char c = trimmed[i];
                if (c == '0')
                {
                    hasDigit = true;
                }
                else if (c == '.' || c == ',')
                {
                    sepCount++;
                }
                else
                {
                    allZeroOrDot = false;
                    break;
                }
            }
            if (allZeroOrDot && hasDigit && sepCount <= 1)
            {
                return 0.0;
            }
        }
        double val = 0.0;
        if (parseDouble(trimmed, val))
        {
            return val;
        }
        std::cout << " " << Color::BOLD << Color::RED << "[!]" << Color::RESET << " Invalid balance. Enter 0 or a positive number.\n";
    }
}

void initializeApp(
    DynamicArray<Wallet> &wallets,
    DynamicArray<ExpenseCategory> &categories,
    DynamicArray<IncomeSource> &sources,
    DynamicArray<Transaction> &transactions,
    DynamicArray<RecurringTransaction> &recurringList,
    bool &hasChange)
{
    initConsole();
    if (!loadDataFromFile(DATA_FILE, wallets, categories, sources, transactions, recurringList))
    {
        if (loadDataFromFile("backup.bin", wallets, categories, sources, transactions, recurringList))
        {
            copy_file("backup.bin", DATA_FILE);
        }
        else
        {
            seedDefaultData(wallets, categories, sources, transactions, recurringList);
        }
    }
    clearScreen();
    bool hadRecurring = (recurringList.getSize() > 0);
    processRecurringTransactions(recurringList, transactions, wallets, categories, sources, hasChange);
    if (hadRecurring)
    {
        pauseScreen();
    }
}

void handleRecordIncome(
    DynamicArray<Wallet> &wallets,
    DynamicArray<IncomeSource> &sources,
    DynamicArray<Transaction> &transactions,
    bool &hasChange)
{
    clearScreen();
    printHeader("RECORD INCOME TRANSACTION");

    if (sources.getSize() == 0 || wallets.getSize() == 0)
    {
        std::cout << " " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " You must have at least one Income Source and one Wallet before recording.\n";
        pauseScreen();
        return;
    }

    std::cout << " " << Color::BOLD << Color::WHITE << "Available Income Sources:" << Color::RESET << "\n";
    view(sources);
    std::cout << "\n " << Color::BOLD << Color::WHITE << "Available Wallets:" << Color::RESET << "\n";
    viewWallets(wallets);
    std::cout << "\n";

    Date date;
    int sourceId = 0;
    double amount = 0.0;
    int walletId = 0;
    std::string desc;

    if (inputIncome(date, sourceId, amount, walletId, desc, sources, wallets))
    {
        if (addIncome(wallets, sources, transactions, date, sourceId, amount, walletId, desc))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Recorded income +" << formatCurrency(amount)
                      << " into '" << getWalletNameById(walletId, wallets) << "' successfully!\n";
            hasChange = true;
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to record income. Please check Source ID, Wallet ID, and Amount.\n";
        }
    }
    pauseScreen();
}

void handleRecordExpense(
    DynamicArray<Wallet> &wallets,
    DynamicArray<ExpenseCategory> &categories,
    DynamicArray<Transaction> &transactions,
    bool &hasChange)
{
    clearScreen();
    printHeader("RECORD EXPENSE TRANSACTION");

    if (categories.getSize() == 0 || wallets.getSize() == 0)
    {
        std::cout << " " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " You must have at least one Expense Category and one Wallet before recording.\n";
        pauseScreen();
        return;
    }

    std::cout << " " << Color::BOLD << Color::WHITE << "Available Expense Categories:" << Color::RESET << "\n";
    view(categories);
    std::cout << "\n " << Color::BOLD << Color::WHITE << "Available Wallets:" << Color::RESET << "\n";
    viewWallets(wallets);
    std::cout << "\n";

    Date date;
    int cateId = 0;
    double amount = 0.0;
    int walletId = 0;
    std::string desc;

    if (inputExpense(date, cateId, amount, walletId, desc, categories, wallets))
    {
        if (addExpense(wallets, categories, transactions, date, cateId, amount, walletId, desc))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Recorded expense -" << formatCurrency(amount)
                      << " from '" << getWalletNameById(walletId, wallets) << "' successfully!\n";
            hasChange = true;
        }
        else
        {
            int wIdx = findWalletIndexById(walletId, wallets);
            std::string availStr = (wIdx != -1) ? formatCurrency(wallets[wIdx].get_BALANCE()) : "0.00 VND";
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to record expense. Insufficient balance in '"
                      << getWalletNameById(walletId, wallets) << "' (available: " << availStr << ").\n";
        }
    }
    pauseScreen();
}

static bool hasWalletTransactions(int walletId, const DynamicArray<Transaction> &transactions)
{
    for (int i = 0; i < transactions.getSize(); ++i)
    {
        if (transactions[i].get_WALLET() == walletId)
        {
            return true;
        }
    }
    return false;
}

static bool hasMasterTransactions(TransactionType type, int id, const DynamicArray<Transaction> &transactions)
{
    for (int i = 0; i < transactions.getSize(); ++i)
    {
        if (transactions[i].get_TYPE() == type && transactions[i].get_SOURCE_OR_CATEGORY_ID() == id)
        {
            return true;
        }
    }
    return false;
}

static int removeRecurringByWallet(int walletId, DynamicArray<RecurringTransaction> &recurringList)
{
    int removed = 0;
    for (int i = 0; i < recurringList.getSize();)
    {
        if (recurringList[i].getWalletId() == walletId)
        {
            recurringList.pop(i);
            removed++;
        }
        else
        {
            ++i;
        }
    }
    return removed;
}

static int removeRecurringByMaster(TransactionType type, int id, DynamicArray<RecurringTransaction> &recurringList)
{
    int removed = 0;
    for (int i = 0; i < recurringList.getSize();)
    {
        if (recurringList[i].getType() == type && recurringList[i].getSourceOrCatId() == id)
        {
            recurringList.pop(i);
            removed++;
        }
        else
        {
            ++i;
        }
    }
    return removed;
}

void handleWalletManagement(
    DynamicArray<Wallet> &wallets,
    DynamicArray<Transaction> &transactions,
    DynamicArray<RecurringTransaction> &recurringList,
    bool &hasChange)
{
    int choice;
    do {
    clearScreen();
    printHeader("WALLET MANAGEMENT");
    viewWallets(wallets);
    std::cout << "\n  " << Color::CYAN << "[1]" << Color::RESET << " Create New Wallet\n";
    std::cout << "  " << Color::CYAN << "[2]" << Color::RESET << " Edit Wallet Name\n";
    std::cout << "  " << Color::CYAN << "[3]" << Color::RESET << " Delete Wallet\n";
    std::cout << "  " << Color::CYAN << "[4]" << Color::RESET << " Transfer Between Wallets\n";
    std::cout << "  " << Color::BOLD << Color::RED << "[0]" << Color::RESET << " Return to Dashboard\n";
    std::cout << Color::CYAN << "----------------------------------------------------------------------------------------\n"
              << Color::RESET;

    choice = readSubmenuChoice("  ▸ Select option (0 - 4): ", 0, 4);
    if (choice == 0)
    {
        return;
    }

    if (choice == 1)
    {
        int id = 0;
        bool changedID = false;
        do
        {
            if (!readIntOrCancel(" Enter new Wallet ID (positive integer, or 0 to cancel): ", id))
            {
                return;
            }
            if (existWallet(wallets, id))
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[!]" << Color::RESET << " Wallet ID '" << id << "' already exists.\n";
                changedID = false;
            }
            else
                changedID = true;
        } while (!changedID);
        std::string name = readNonEmptyLine(" Enter Wallet Name: ");
        if (name.empty() || std::cin.eof())
        {
            return;
        }
        double balance = readNonNegativeBalance(" Enter Initial Balance (VND): ");
        if (std::cin.eof())
        {
            return;
        }
        if (createWallet(wallets, id, name, balance))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Wallet '" << name << "' (ID: " << id << ") created successfully!\n";
            hasChange = true;
        }
        if(!pauseSubmenu()) return;
    }
    else if (choice == 2)
    {
        int id = 0;
        bool foundID = false;

        do
        {
            if (!readIntOrCancel(" Enter Wallet ID to rename (or 0 to cancel): ", id))
            {
                return;
            }
            if (!existWallet(wallets, id))
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[!]" << Color::RESET << " Wallet ID '" << id << "' does not exist!\n";
                foundID = false;
            }
            else
                foundID = true;
        } while (!foundID);
        std::string newName = readNonEmptyLine(" Enter new Wallet Name: ");
        if (newName.empty() || std::cin.eof())
        {
            return;
        }
        if (editWalletName(wallets, id, newName))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS] " << Color::RESET << " Edit Wallet ID " << id << "'s name successfully!\n";
            hasChange = true;
        }
        if(!pauseSubmenu()) return;
    }
    else if (choice == 3)
    {
        int id = 0;
        bool foundWallet = false;

        do
        {
            if (!readIntOrCancel(" Enter Wallet ID to delete (or 0 to cancel): ", id))
            {
                return;
            }
            if (!existWallet(wallets, id))
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[!]" << Color::RESET << " Wallet ID '" << id << "' does not exist!\n";
                foundWallet = false;
            }
            else
                foundWallet = true;
        } while (!foundWallet);

        if (hasWalletTransactions(id, transactions))
            {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Cannot delete Wallet ID " << id << " because existing transactions reference it.\n";
            }
        else if (deleteWallet(wallets, id))
            {
            int removedRules = removeRecurringByWallet(id, recurringList);
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Wallet ID " << id << " deleted successfully!\n";
            hasChange = true;
            if (removedRules > 0)
                {
                std::cout << " " << Color::YELLOW << "[INFO]" << Color::RESET << " Removed " << removedRules << " linked recurring rule(s).\n";
                }
            }
        if(!pauseSubmenu()) return;
        }
    else if (choice == 4)
        {
        handleWalletsTransfer(wallets, hasChange);
        if(!pauseSubmenu()) return;
        }
    else if (choice == 5) {

        }
    } while (choice != 0);
}

void handleMasterDataManagement(
    DynamicArray<ExpenseCategory> &categories,
    DynamicArray<IncomeSource> &sources,
    DynamicArray<Transaction> &transactions,
    DynamicArray<RecurringTransaction> &recurringList,
    bool &hasChange)
{
    clearScreen();
    printHeader("MASTER DATA MANAGEMENT");
    std::cout << " " << Color::BOLD << Color::WHITE << "Expense Categories:" << Color::RESET << "\n";
    view(categories);
    std::cout << "\n " << Color::BOLD << Color::WHITE << "Income Sources:" << Color::RESET << "\n";
    view(sources);
    std::cout << "\n  " << Color::CYAN << "[1]" << Color::RESET << " Add Expense Category       " << Color::CYAN << "[4]" << Color::RESET << " Add Income Source\n";
    std::cout << "  " << Color::CYAN << "[2]" << Color::RESET << " Edit Expense Category      " << Color::CYAN << "[5]" << Color::RESET << " Edit Income Source\n";
    std::cout << "  " << Color::CYAN << "[3]" << Color::RESET << " Delete Expense Category    " << Color::CYAN << "[6]" << Color::RESET << " Delete Income Source\n";
    std::cout << "  " << Color::CYAN << "[7]" << Color::RESET << " View Master Data           " << Color::BOLD << Color::RED << "[0]" << Color::RESET << " Return to Dashboard\n";
    std::cout << Color::CYAN << "----------------------------------------------------------------------------------------\n"
              << Color::RESET;

    int choice = readSubmenuChoice("  ▸ Select option (0 - 7): ", 0, 7);
    if (choice == 0)
    {
        return;
    }

    if (choice == 1)
    {
        int id = 0;
        if (!readIntOrCancel(" Enter Expense Category ID (positive integer, or 0 to cancel): ", id)) return;
        std::string name = readNonEmptyLine(" Enter Category Name: ");
        if (name.empty() || std::cin.eof()) return;
        if (add(categories, ExpenseCategory(id, name)))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Expense Category '" << name << "' added successfully!\n";
            hasChange = true;
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Expense Category ID " << id << " already exists.\n";
        }
        pauseScreen();
    }
    else if (choice == 2)
    {
        int id = 0;
        if (!readIntOrCancel(" Enter Expense Category ID to edit (or 0 to cancel): ", id)) return;
        int idx = -1;
        if (search(id, categories, idx))
        {
            std::string newName = readNonEmptyLine(" Enter new Category Name: ");
            if (newName.empty() || std::cin.eof()) return;
            categories[idx].edit_Category(newName);
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Expense Category ID " << id << " updated to '" << newName << "' successfully!\n";
            hasChange = true;
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Expense Category ID " << id << " not found.\n";
        }
        pauseScreen();
    }
    else if (choice == 3)
    {
        int id = 0;
        if (!readIntOrCancel(" Enter Expense Category ID to delete (or 0 to cancel): ", id)) return;
        if (hasMasterTransactions(Expense, id, transactions))
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Cannot delete Expense Category ID " << id << " because existing transactions reference it.\n";
        }
        else if (del(categories, ExpenseCategory(id, "")))
        {
            int removedRules = removeRecurringByMaster(Expense, id, recurringList);
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Expense Category ID " << id << " deleted successfully!\n";
            hasChange = true;
            if (removedRules > 0)
            {
                std::cout << " " << Color::YELLOW << "[INFO]" << Color::RESET << " Removed " << removedRules << " linked recurring rule(s).\n";
            }
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Expense Category ID " << id << " not found.\n";
        }
        pauseScreen();
    }
    else if (choice == 4)
    {
        int id = 0;
        if (!readIntOrCancel(" Enter Income Source ID (positive integer, or 0 to cancel): ", id)) return;
        std::string name = readNonEmptyLine(" Enter Source Name: ");
        if (name.empty() || std::cin.eof()) return;
        if (add(sources, IncomeSource(id, name)))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Income Source '" << name << "' added successfully!\n";
            hasChange = true;
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Income Source ID " << id << " already exists.\n";
        }
        pauseScreen();
    }
    else if (choice == 5)
    {
        int id = 0;
        if (!readIntOrCancel(" Enter Income Source ID to edit (or 0 to cancel): ", id)) return;
        int idx = -1;
        if (search(id, sources, idx))
        {
            std::string newName = readNonEmptyLine(" Enter new Source Name: ");
            if (newName.empty() || std::cin.eof()) return;
            sources[idx].edit_IncomeSource(newName);
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Income Source ID " << id << " updated to '" << newName << "' successfully!\n";
            hasChange = true;
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Income Source ID " << id << " not found.\n";
        }
        pauseScreen();
    }
    else if (choice == 6)
    {
        int id = 0;
        if (!readIntOrCancel(" Enter Income Source ID to delete (or 0 to cancel): ", id)) return;
        if (hasMasterTransactions(Income, id, transactions))
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Cannot delete Income Source ID " << id << " because existing transactions reference it.\n";
        }
        else if (del(sources, IncomeSource(id, "")))
        {
            int removedRules = removeRecurringByMaster(Income, id, recurringList);
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Income Source ID " << id << " deleted successfully!\n";
            hasChange = true;
            if (removedRules > 0)
            {
                std::cout << " " << Color::YELLOW << "[INFO]" << Color::RESET << " Removed " << removedRules << " linked recurring rule(s).\n";
            }
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Income Source ID " << id << " not found.\n";
        }
        pauseScreen();
    }
    else if (choice == 7)
    {
        clearScreen();
        printHeader("MASTER DATA OVERVIEW");

        std::cout << " " << Color::BOLD << Color::WHITE << "Expense Categories Summary:" << Color::RESET << "\n";
        std::cout << Color::CYAN << "+------+--------------------------+--------------+----------------------+-----------+\n";
        std::cout << "|  ID  | Category Name            | Transactions | Total Amount (VND)   | Recurring |\n";
        std::cout << "+------+--------------------------+--------------+----------------------+-----------+\n" << Color::RESET;
        if (categories.getSize() == 0)
        {
            std::cout << Color::CYAN << "| " << Color::RESET << std::left << std::setw(81) << "No expense categories defined." << Color::CYAN << " |\n" << Color::RESET;
        }
        else
        {
            for (int i = 0; i < categories.getSize(); ++i)
            {
                int cid = categories[i].get_id();
                std::string cname = categories[i].get_name();
                if (cname.size() > 24)
                {
                    cname = cname.substr(0, 21) + "...";
                }
                int txCount = 0;
                double txTotal = 0.0;
                for (int j = 0; j < transactions.getSize(); ++j)
                {
                    if (transactions[j].get_TYPE() == Expense && transactions[j].get_SOURCE_OR_CATEGORY_ID() == cid)
                    {
                        txCount++;
                        txTotal += transactions[j].get_AMOUNT();
                    }
                }
                int recCount = 0;
                for (int j = 0; j < recurringList.getSize(); ++j)
                {
                    if (recurringList[j].getType() == Expense && recurringList[j].getSourceOrCatId() == cid)
                    {
                        recCount++;
                    }
                }
                std::cout << Color::CYAN << "| " << Color::YELLOW << std::right << std::setw(4) << cid << Color::CYAN << " | "
                          << Color::WHITE << std::left << std::setw(24) << cname << Color::CYAN << " | "
                          << Color::WHITE << std::right << std::setw(12) << txCount << Color::CYAN << " | "
                          << Color::RED << std::right << std::setw(20) << formatCurrency(txTotal) << Color::CYAN << " | "
                          << Color::WHITE << std::right << std::setw(9) << recCount << Color::CYAN << " |\n" << Color::RESET;
            }
        }
        std::cout << Color::CYAN << "+------+--------------------------+--------------+----------------------+-----------+\n" << Color::RESET;

        std::cout << "\n " << Color::BOLD << Color::WHITE << "Income Sources Summary:" << Color::RESET << "\n";
        std::cout << Color::CYAN << "+------+--------------------------+--------------+----------------------+-----------+\n";
        std::cout << "|  ID  | Source Name              | Transactions | Total Amount (VND)   | Recurring |\n";
        std::cout << "+------+--------------------------+--------------+----------------------+-----------+\n" << Color::RESET;
        if (sources.getSize() == 0)
        {
            std::cout << Color::CYAN << "| " << Color::RESET << std::left << std::setw(81) << "No income sources defined." << Color::CYAN << " |\n" << Color::RESET;
        }
        else
        {
            for (int i = 0; i < sources.getSize(); ++i)
            {
                int sid = sources[i].get_id();
                std::string sname = sources[i].get_name();
                if (sname.size() > 24)
                {
                    sname = sname.substr(0, 21) + "...";
                }
                int txCount = 0;
                double txTotal = 0.0;
                for (int j = 0; j < transactions.getSize(); ++j)
                {
                    if (transactions[j].get_TYPE() == Income && transactions[j].get_SOURCE_OR_CATEGORY_ID() == sid)
                    {
                        txCount++;
                        txTotal += transactions[j].get_AMOUNT();
                    }
                }
                int recCount = 0;
                for (int j = 0; j < recurringList.getSize(); ++j)
                {
                    if (recurringList[j].getType() == Income && recurringList[j].getSourceOrCatId() == sid)
                    {
                        recCount++;
                    }
                }
                std::cout << Color::CYAN << "| " << Color::YELLOW << std::right << std::setw(4) << sid << Color::CYAN << " | "
                          << Color::WHITE << std::left << std::setw(24) << sname << Color::CYAN << " | "
                          << Color::WHITE << std::right << std::setw(12) << txCount << Color::CYAN << " | "
                          << Color::GREEN << std::right << std::setw(20) << formatCurrency(txTotal) << Color::CYAN << " | "
                          << Color::WHITE << std::right << std::setw(9) << recCount << Color::CYAN << " |\n" << Color::RESET;
            }
        }
        std::cout << Color::CYAN << "+------+--------------------------+--------------+----------------------+-----------+\n" << Color::RESET;
        std::cout << std::left << "\n " << Color::GRAY << "Total Expense Categories: " << Color::WHITE << categories.getSize()
                  << Color::GRAY << " | Total Income Sources: " << Color::WHITE << sources.getSize() << Color::RESET << "\n";
        pauseScreen();
    }
}

void handleRecurringTransactions(
    DynamicArray<RecurringTransaction> &recurringList,
    DynamicArray<Transaction> &transactions,
    DynamicArray<Wallet> &wallets,
    DynamicArray<ExpenseCategory> &categories,
    DynamicArray<IncomeSource> &sources,
    bool &hasChange)
{
    clearScreen();
    printHeader("RECURRING TRANSACTIONS (MONTHLY)");
    printRecurringTransactionsTable(recurringList, wallets, categories, sources);
    std::cout << "\n  " << Color::CYAN << "[1]" << Color::RESET << " Add Recurring Rule\n";
    std::cout << "  " << Color::CYAN << "[2]" << Color::RESET << " Process Recurring Rules for Current Month\n";
    std::cout << "  " << Color::CYAN << "[3]" << Color::RESET << " Delete Recurring Rule\n";
    std::cout << "  " << Color::CYAN << "[4]" << Color::RESET << " View Recurring Rules Table\n";
    std::cout << "  " << Color::BOLD << Color::RED << "[0]" << Color::RESET << " Return to Dashboard\n";
    std::cout << Color::CYAN << "----------------------------------------------------------------------------------------\n"
              << Color::RESET;

    int choice = readSubmenuChoice("  ▸ Select option (0 - 4): ", 0, 4);
    if (choice == 0)
    {
        return;
    }

    if (choice == 1)
    {
        if (wallets.getSize() == 0)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Please create a wallet first.\n";
            pauseScreen();
            return;
        }
        int id = 0;
        readInt(" Enter Recurring Rule ID: ", id);
        bool duplicate = false;
        for (int i = 0; i < recurringList.getSize(); ++i)
        {
            if (recurringList[i].getId() == id)
            {
                duplicate = true;
                break;
            }
        }
        if (duplicate)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Recurring Rule ID already exists.\n";
            pauseScreen();
            return;
        }

        int typeInt = readSubmenuChoice(" Type ([1] Income, [2] Expense): ", 1, 2);
        TransactionType txType = (typeInt == 1) ? Income : Expense;

        int srcOrCatId = 0;
        if (txType == Income)
        {
            if (sources.getSize() == 0)
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " No income sources available.\n";
                pauseScreen();
                return;
            }
            view(sources);
            readInt(" Enter Income Source ID: ", srcOrCatId);
            if (!existIncome(sources, srcOrCatId))
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Income Source ID not found.\n";
                pauseScreen();
                return;
            }
        }
        else
        {
            if (categories.getSize() == 0)
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " No expense categories available.\n";
                pauseScreen();
                return;
            }
            view(categories);
            readInt(" Enter Expense Category ID: ", srcOrCatId);
            if (!existExpense(categories, srcOrCatId))
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Expense Category ID not found.\n";
                pauseScreen();
                return;
            }
        }

        viewWallets(wallets);
        int walletId = 0;
        readInt(" Enter Target Wallet ID: ", walletId);
        if (!existWallet(wallets, walletId))
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Wallet ID not found.\n";
            pauseScreen();
            return;
        }

        double amount = 0.0;
        readDouble(" Enter Amount (VND): ", amount);

        Date startDate;
        readDate(" Enter Start Date (DD/MM/YYYY): ", startDate);

        Date endDate;
        bool hasEnd = false;
        while (true)
        {
            std::cout << " Enter End Date (DD/MM/YYYY) or press [Enter] for ongoing: ";
            std::string line;
            if (!std::getline(std::cin, line))
            {
                return;
            }
            std::string trimmed = trimInput(line);
            if (trimmed.empty())
            {
                break;
            }
            Date parsedEnd;
            if (parseDate(trimmed, parsedEnd) && !parsedEnd.isBefore(startDate))
            {
                endDate = parsedEnd;
                hasEnd = true;
                break;
            }
            std::cout << " " << Color::BOLD << Color::RED << "[!]" << Color::RESET << " Invalid End Date (must be valid and >= Start Date).\n";
        }

        std::string desc = readNonEmptyLine(" Enter Description: ");
        if (desc.empty() || std::cin.eof())
        {
            return;
        }
        if (createRecurringTransaction(recurringList, id, txType, srcOrCatId, walletId, amount, startDate, endDate, hasEnd, desc, wallets, categories, sources))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Recurring rule ID " << id << " added successfully!\n";
            hasChange = true;
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to add recurring rule.\n";
        }
        pauseScreen();
    }
    else if (choice == 2)
    {
        std::cout << "\n";
        processRecurringTransactions(recurringList, transactions, wallets, categories, sources, hasChange);
        std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Recurring transactions cycle processed successfully!\n";
        pauseScreen();
    }
    else if (choice == 3)
    {
        int id = 0;
        readInt(" Enter Recurring Rule ID to delete: ", id);
        if (deleteRecurringTransaction(recurringList, id))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Recurring rule ID " << id << " deleted successfully!\n";
            hasChange = true;
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Recurring Rule ID not found.\n";
        }
        pauseScreen();
    }
    else if (choice == 4)
    {
        if (printRecurringTransactionsTable(recurringList, wallets, categories, sources))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Recurring rules overview displayed successfully.\n";
        }
        pauseScreen();
    }
}

void handleStatistics(
    DynamicArray<Wallet> &wallets,
    DynamicArray<ExpenseCategory> &categories,
    DynamicArray<IncomeSource> &sources,
    DynamicArray<Transaction> &transactions)
{
    clearScreen();
    printHeader("STATISTICS & REPORTS");
    std::cout << "  " << Color::CYAN << "[1]" << Color::RESET << " Time-based Summary (From Date A to Date B)\n";
    std::cout << "  " << Color::CYAN << "[2]" << Color::RESET << " Time & Wallet-based Breakdown\n";
    std::cout << "  " << Color::CYAN << "[3]" << Color::RESET << " Annual Income/Expense Overview (Multi-Year)\n";
    std::cout << "  " << Color::CYAN << "[4]" << Color::RESET << " Annual Income Breakdown by Income Source\n";
    std::cout << "  " << Color::CYAN << "[5]" << Color::RESET << " Annual Expense Breakdown by Expense Category\n";
    std::cout << "  " << Color::CYAN << "[6]" << Color::RESET << " View All Transactions History\n";
    std::cout << "  " << Color::BOLD << Color::RED << "[0]" << Color::RESET << " Return to Dashboard\n";
    std::cout << Color::CYAN << "----------------------------------------------------------------------------------------\n"
              << Color::RESET;

    int choice = readSubmenuChoice("  ▸ Select report (0 - 6): ", 0, 6);
    if (choice == 0)
    {
        return;
    }

    if (choice == 1)
    {
        if (reportTimeBasedSummary(transactions))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Time-based summary report generated successfully.\n";
        }
        pauseScreen();
    }
    else if (choice == 2)
    {
        if (reportWalletBreakdown(wallets, categories, sources, transactions))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Time and wallet breakdown report generated successfully.\n";
        }
        pauseScreen();
    }
    else if (choice == 3)
    {
        if (reportMultiYearOverview(transactions))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Multi-year overview report generated successfully.\n";
        }
        pauseScreen();
    }
    else if (choice == 4)
    {
        if (reportIncomeBreakdownBySource(sources, transactions))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Annual income breakdown report generated successfully.\n";
        }
        pauseScreen();
    }
    else if (choice == 5)
    {
        if (reportExpenseBreakdownByCategory(categories, transactions))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Annual expense breakdown report generated successfully.\n";
        }
        pauseScreen();
    }
    else if (choice == 6)
    {
        if (printTransactionTable(transactions, wallets, categories, sources))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Transaction history displayed successfully.\n";
        }
        pauseScreen();
    }
}

void handlePersistence(
    DynamicArray<Wallet> &wallets,
    DynamicArray<ExpenseCategory> &categories,
    DynamicArray<IncomeSource> &sources,
    DynamicArray<Transaction> &transactions,
    DynamicArray<RecurringTransaction> &recurringList,
    bool &hasChange)
{
    clearScreen();
    printHeader("DATA PERSISTENCE & STORAGE");
    std::cout << "  " << Color::GRAY << "Storage File: " << Color::WHITE << DATA_FILE << Color::RESET << "\n\n";
    std::cout << "  " << Color::CYAN << "[1]" << Color::RESET << " Save Current Data to Disk\n";
    std::cout << "  " << Color::CYAN << "[2]" << Color::RESET << " Reload Data from Disk\n";
    std::cout << "  " << Color::BOLD << Color::RED << "[0]" << Color::RESET << " Return to Dashboard\n";
    std::cout << Color::CYAN << "----------------------------------------------------------------------------------------\n"
              << Color::RESET;

    int choice = readSubmenuChoice("  ▸ Select option (0 - 2): ", 0, 2);
    if (choice == 0)
    {
        return;
    }
    if (choice == 1)
    {
        if (saveDataToFile(DATA_FILE, wallets, categories, sources, transactions, recurringList))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " All financial data saved to '" << DATA_FILE << "' successfully!\n";
            copy_file(DATA_FILE, "backup.bin");
            hasChange = false;
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to save financial data to '" << DATA_FILE << "'. Restoring data in file to latest save version.\n";
            copy_file("backup.bin", DATA_FILE);
        }
        pauseScreen();
    }
    else if (choice == 2)
    {
        if (hasChange)
        {
            cout << "\n"
                 << Color::BOLD << Color::RED << "[WARNING]" << Color::RESET << " You have made some changes. Choose an options:\n";
            cout << "  " << Color::CYAN << "[1]" << Color::RESET << " Keep current data and save to Disk\n";
            cout << "  " << Color::CYAN << "[2]" << Color::RESET << " Ignore and keep loading data from disk(memory lost)\n";
            int rechoice = readSubmenuChoice("  ▸ Select option (1 - 2): ", 1, 2);
            if (rechoice == 1)
            {
                if (saveDataToFile(DATA_FILE, wallets, categories, sources, transactions, recurringList))
                {
                    std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " All changed data saved to '" << DATA_FILE << "' successfully!\n";
                    copy_file(DATA_FILE, "backup.bin");
                    hasChange = false;
                }
                else
                {
                    std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to save changed data to '" << DATA_FILE << "'. We will restore data to the latest save version.\n";
                    copy_file("backup.bin", DATA_FILE);
                }
            }
        }

        if (loadDataFromFile(DATA_FILE, wallets, categories, sources, transactions, recurringList))
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " All financial data reloaded from '" << DATA_FILE << "' successfully!\n";
        }
        else
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Could not read '" << DATA_FILE << "' (missing file or invalid format). We will restore data to the latest save version.\n";
            copy_file("backup.bin", DATA_FILE);
            if (loadDataFromFile(DATA_FILE, wallets, categories, sources, transactions, recurringList))
            {
                std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " All financial data reloaded from '" << DATA_FILE << "' successfully!\n";
            }
            else
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Could not read '" << DATA_FILE << "' (missing file or invalid format).\n";
            }
        }
        hasChange = false;
        pauseScreen();
    }
}

static std::string fitText(const std::string &text, int maxLen)
{
    if ((int)text.size() <= maxLen)
        return text;
    if (maxLen <= 3)
        return text.substr(0, maxLen);
    return text.substr(0, maxLen - 3) + "...";
}

static void printFilteredTransactionsTable(
    DynamicArray<int> &idx,
    DynamicArray<Transaction> &tr,
    DynamicArray<Wallet> &wallets,
    DynamicArray<ExpenseCategory> &categories,
    DynamicArray<IncomeSource> &sources)
{
    std::cout << "\n"
              << Color::CYAN << "+------+------------+---------+----------------------+--------------------+----------------------+--------------------------+\n";
    std::cout << "| No.  | Date       | Type    | Category/Source      | Wallet             | Amount               | Description              |\n";
    std::cout << "+------+------------+---------+----------------------+--------------------+----------------------+--------------------------+\n"
              << Color::RESET;

    for (int k = 0; k < idx.getSize(); ++k)
    {
        Transaction &t = tr[idx[k]];
        bool inc = (t.get_TYPE() == Income);
        std::string name = inc ? getSourceNameById(t.get_SOURCE_OR_CATEGORY_ID(), sources)
                               : getCategoryNameById(t.get_SOURCE_OR_CATEGORY_ID(), categories);

        std::string typeColor = inc ? Color::GREEN : Color::RED;
        std::string typeLabel = inc ? "INCOME" : "EXPENSE";

        std::cout << Color::CYAN << "| " << Color::RESET << std::left << std::setw(4) << (idx[k] + 1) << Color::CYAN << " | "
                  << Color::WHITE << std::setw(10) << t.get_DATE().toString() << Color::CYAN << " | "
                  << typeColor << std::setw(7) << typeLabel << Color::CYAN << " | "
                  << Color::WHITE << std::setw(20) << fitText(name, 20) << Color::CYAN << " | "
                  << Color::YELLOW << std::setw(18) << fitText(getWalletNameById(t.get_WALLET(), wallets), 18) << Color::CYAN << " | "
                  << Color::BOLD << typeColor << std::right << std::setw(20) << formatCurrency(t.get_AMOUNT()) << Color::CYAN << " | "
                  << Color::WHITE << std::left << std::setw(24) << fitText(t.get_DESC(), 24) << Color::CYAN << " |\n"
                  << Color::RESET;
    }

    std::cout << Color::CYAN << "+------+------------+---------+----------------------+--------------------+----------------------+--------------------------+\n"
              << Color::RESET;
}

static bool isIndexInList(DynamicArray<int> &idx, int value)
{
    for (int k = 0; k < idx.getSize(); ++k)
    {
        if (idx[k] == value)
        {
            return true;
        }
    }
    return false;
}

void handleManageTransactions(
    DynamicArray<Wallet> &wallets,
    DynamicArray<ExpenseCategory> &categories,
    DynamicArray<IncomeSource> &sources,
    DynamicArray<Transaction> &transactions,
    bool &hasChange)
{
    clearScreen();
    printHeader("MANAGE TRANSACTIONS (EDIT / DELETE)");

    if (transactions.getSize() == 0)
    {
        std::cout << " " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " There are no transactions recorded yet.\n";
        pauseScreen();
        return;
    }

    std::cout << "  " << Color::CYAN << "[1]" << Color::RESET << " Show All Transactions\n";
    std::cout << "  " << Color::CYAN << "[2]" << Color::RESET << " Filter by Wallet\n";
    std::cout << "  " << Color::CYAN << "[3]" << Color::RESET << " Filter by Date Range\n";
    std::cout << "  " << Color::CYAN << "[4]" << Color::RESET << " Filter by Income Source / Expense Category\n";
    std::cout << "  " << Color::BOLD << Color::RED << "[0]" << Color::RESET << " Return to Dashboard\n";
    std::cout << Color::CYAN << "----------------------------------------------------------------------------------------\n"
              << Color::RESET;

    int mode = readSubmenuChoice("  ▸ Select filter option (0 - 4): ", 0, 4);
    if (mode == 0)
    {
        return;
    }

    DynamicArray<int> idx;
    if (mode == 1)
    {
        for (int i = 0; i < transactions.getSize(); ++i)
        {
            idx.push(i);
        }
    }
    else if (mode == 2)
    {
        viewWallets(wallets);
        int id = 0;
        readInt(" Enter Wallet ID: ", id);
        idx = findByWallet(transactions, id);
    }
    else if (mode == 3)
    {
        Date from, to;
        readDate(" Enter From Date (DD/MM/YYYY): ", from);
        readDate(" Enter To Date (DD/MM/YYYY): ", to);
        if (to.isBefore(from))
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " 'To' date cannot be earlier than 'From' date.\n";
            pauseScreen();
            return;
        }
        idx = findByDateRange(transactions, from, to);
    }
    else
    {
        int type = readSubmenuChoice(" Type ([1] Income, [2] Expense): ", 1, 2);
        if (std::cin.eof())
        {
            return;
        }
        if (type == 1)
        {
            if (sources.getSize() == 0)
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " No income sources available.\n";
                pauseScreen();
                return;
            }
            view(sources);
        }
        else
        {
            if (categories.getSize() == 0)
            {
                std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " No expense categories available.\n";
                pauseScreen();
                return;
            }
            view(categories);
        }
        int id = 0;
        if (!readIntOrCancel(" Enter Source / Category ID (or 0 to cancel): ", id))
        {
            return;
        }
        idx = findBySourceOrCategory(transactions, type == 1 ? Income : Expense, id);
    }

    if (idx.getSize() == 0)
    {
        std::cout << "\n " << Color::YELLOW << "[INFO]" << Color::RESET << " No matching transactions found.\n";
        pauseScreen();
        return;
    }

    printFilteredTransactionsTable(idx, transactions, wallets, categories, sources);

    std::cout << "\n  " << Color::CYAN << "[1]" << Color::RESET << " Edit a Transaction\n";
    std::cout << "  " << Color::CYAN << "[2]" << Color::RESET << " Delete a Transaction\n";
    std::cout << "  " << Color::BOLD << Color::RED << "[0]" << Color::RESET << " Return to Dashboard\n";
    std::cout << Color::CYAN << "----------------------------------------------------------------------------------------\n"
              << Color::RESET;

    int action = readSubmenuChoice("  ▸ Select action (0 - 2): ", 0, 2);
    if (action == 0)
    {
        return;
    }

    int no = 0;
    if (!readIntOrCancel(" Enter Transaction No. from the table (or 0 to cancel): ", no))
    {
        return;
    }
    if (!isIndexInList(idx, no - 1))
    {
        std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " That transaction number is not listed in the table above.\n";
        pauseScreen();
        return;
    }
    int index = no - 1;

    if (action == 1)
    {
        Transaction &t = transactions[index];
        Date newDate;
        int newCat = 0;
        double newAmount = 0.0;

        readDate(" Enter New Date (DD/MM/YYYY): ", newDate);
        if (t.get_TYPE() == Income)
        {
            view(sources);
            readInt(" Enter New Income Source ID: ", newCat);
        }
        else
        {
            view(categories);
            readInt(" Enter New Expense Category ID: ", newCat);
        }
        readDouble(" Enter New Amount (VND): ", newAmount);

        std::cout << " Enter New Description (or press [Enter] to keep current): ";
        std::string desc;
        std::getline(std::cin, desc);
        desc = trimInput(desc);
        if (desc.empty())
        {
            desc = t.get_DESC();
        }

        EditTransactionResult r = editTransaction(transactions, sources, categories, wallets,
                                                  index, newDate, newCat, newAmount, desc);
        if (r == EDIT_TRANS_SUCCEEDED)
        {
            std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Transaction updated successfully!\n";
            hasChange = true;
        }
        else if (r == EDIT_TRANS_INVALID_INDEX)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Invalid transaction number.\n";
        }
        else if (r == EDIT_TRANS_INVALID_AMOUNT)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Amount must be a positive number.\n";
        }
        else if (r == EDIT_TRANS_WALLET_NOT_FOUND)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Wallet of this transaction no longer exists.\n";
        }
        else if (r == EDIT_TRANS_INVALID_SOURCE)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Source or Category ID not found.\n";
        }
        else if (r == EDIT_TRANS_INSUFFICIENT_FUNDS)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Wallet balance would become negative.\n";
        }
    }
    else
    {
        int sure = readSubmenuChoice(" Are you sure you want to delete this transaction? ([1] Yes, [0] No): ", 0, 1);
        if (sure == 0)
        {
            return;
        }
        bool balanceKept = false;
        DeleteTransactionResult r = deleteTransaction(transactions, wallets, index);

        if (r == DEL_TRANS_CANNOT_REVERSE || r == DEL_TRANS_WALLET_NOT_FOUND)
        {
            std::cout << Color::BOLD << Color::RED << "[!!] " << Color::RESET << Color::YELLOW
                      << "The balance cannot be reversed. Remove the record only? "
                         "The wallet balance will not change.\n"
                      << Color::RESET;
            if (readSubmenuChoice(" ([1] Yes, [0] No): ", 0, 1) == 1)
            {
                r = deleteTransaction(transactions, wallets, index, true);
                balanceKept = (r == DEL_TRANS_SUCCEEDED);
            }
        }

        if (r == DEL_TRANS_SUCCEEDED)
        {
            if (balanceKept)
            {
                std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Transaction record deleted (wallet balance unchanged)!\n";
            }
            else
            {
                std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " Transaction deleted and wallet balance restored!\n";
            }
            hasChange = true;
        }
        else if (r == DEL_TRANS_INVALID_INDEX)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Invalid transaction number.\n";
        }
        else if (r == DEL_TRANS_WALLET_NOT_FOUND)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Wallet of this transaction no longer exists.\n";
        }
        else if (r == DEL_TRANS_CANNOT_REVERSE)
        {
            std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Cannot delete: the wallet no longer has enough balance to reverse this income.\n";
        }
    }
    pauseScreen();
}

void shutdownApp(
    DynamicArray<Wallet> &wallets,
    DynamicArray<ExpenseCategory> &categories,
    DynamicArray<IncomeSource> &sources,
    DynamicArray<Transaction> &transactions,
    DynamicArray<RecurringTransaction> &recurringList)
{
    if (saveDataToFile(DATA_FILE, wallets, categories, sources, transactions, recurringList))
    {
        std::cout << "\n " << Color::BOLD << Color::GREEN << "[SUCCESS]" << Color::RESET << " All financial data saved. Exiting Personal Finance Manager. Goodbye!\n";
        copy_file(DATA_FILE, "backup.bin");
    }
    else
    {
        std::cout << "\n " << Color::BOLD << Color::RED << "[ERROR]" << Color::RESET << " Failed to save financial data to '" << DATA_FILE << "'.\n";
        copy_file("backup.bin", DATA_FILE);
    }
}

void handleInvalidChoice()
{
    std::cout << "\n " << Color::BOLD << Color::RED << "[!]" << Color::RESET << " Invalid selection. Please enter a valid number from 0 to 8.\n";
    pauseScreen();
}
