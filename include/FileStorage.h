#ifndef FileStorage_H
#define FileStorage_H
#include <fstream>
#include <iostream>
#include <string>

#include "Date.h"
#include "DynamicArray.h"
#include "ExpenseCategory.h"
#include "IncomeSource.h"
#include "Wallet.h"
#include "Transaction.h"
#include "RecurringTransaction.h"

void write_string_detail(std::ofstream &fout, std::string &str);

void write_date(std::ofstream &fout, Date &D);

Date load_date(std::ifstream &fin);

void write_wallet(std::ofstream &fout, const Wallet &W);

void write_expense(std::ofstream &fout, const ExpenseCategory &E);

void write_source(std::ofstream &fout, const IncomeSource &In);

void write_transaction(std::ofstream &fout, const Transaction &Tran);

void write_recurring(std::ofstream &fout, const RecurringTransaction &Recur);

void load_wallet(std::ifstream &fin, Wallet &target);

void load_expense(std::ifstream &fin, ExpenseCategory &target);

void load_income(std::ifstream &fin, IncomeSource &target);

void load_transaction(std::ifstream &fin, Transaction &target);

void load_recur(std::ifstream &fin, RecurringTransaction &target);

void default_data(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
                  DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
                  DynamicArray<RecurringTransaction> &Recur);

bool save(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
          DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
          DynamicArray<RecurringTransaction> &Recur,
          const std::string &filename = "Storage.bin");

bool load(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
          DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
          DynamicArray<RecurringTransaction> &Recur,
          const std::string &filename = "Storage.bin");

bool copy_file(std::string src_file, std::string des_file);

#endif
