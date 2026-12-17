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

using namespace std;

void write_string_detail(ofstream &fout, string &str);

void write_date(ofstream &fout, Date &D);

Date load_date(ifstream &fin);

void write_wallet(ofstream &fout, const Wallet &W);

void write_expense(ofstream &fout, const ExpenseCategory &E);

void write_source(ofstream &fout, const IncomeSource &In);

void write_transaction(ofstream &fout, const Transaction &Tran);

void write_recurring(ofstream &fout, const RecurringTransaction &Recur);

void load_wallet(ifstream &fin, Wallet &target);

void load_expense(ifstream &fin, ExpenseCategory &target);

void load_income(ifstream &fin, IncomeSource &target);

void load_transaction(ifstream &fin, Transaction &target);

void load_recur(ifstream &fin, RecurringTransaction &target);

void default_data(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
                  DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
                  DynamicArray<RecurringTransaction> &Recur);

bool save(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
          DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
          DynamicArray<RecurringTransaction> &Recur,
          const string &filename = "Storage.bin");

bool load(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
          DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
          DynamicArray<RecurringTransaction> &Recur,
          const string &filename = "Storage.bin");

bool copy_file(string src_file, string des_file);

#endif
