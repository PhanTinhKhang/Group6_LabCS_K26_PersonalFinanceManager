#include "../include/FileStorage.h"
#include <cstring>
using namespace std;

static const char FILE_STORAGE_MAGIC[9] = "PFM_FS_2";

void write_string_detail(ofstream &fout, string &str)
{
    int len = static_cast<int>(str.length());
    if (len > 0)
    {
        fout.write(str.data(), len);
    }
}

void write_date(ofstream &fout, Date &D)
{
    int d = D.getDay();
    int m = D.getMonth();
    int y = D.getYear();
    fout.write(reinterpret_cast<char *>(&d), sizeof(int));
    fout.write(reinterpret_cast<char *>(&m), sizeof(int));
    fout.write(reinterpret_cast<char *>(&y), sizeof(int));
}

Date load_date(ifstream &fin)
{
    int num[3]{};
    fin.read(reinterpret_cast<char *>(num), 3 * sizeof(int));
    return Date(num[0], num[1], num[2]);
}

void write_wallet(ofstream &fout, const Wallet &W)
{
    int id = W.get_ID();
    double balance = W.get_BALANCE();
    string name = W.get_NAME();
    int len = static_cast<int>(name.length());
    fout.write(reinterpret_cast<char *>(&id), sizeof(int));
    fout.write(reinterpret_cast<char *>(&balance), sizeof(double));
    fout.write(reinterpret_cast<char *>(&len), sizeof(int));
}

void write_expense(ofstream &fout, const ExpenseCategory &E)
{
    int id = E.get_id();
    string name = E.get_name();
    int len = static_cast<int>(name.length());
    fout.write(reinterpret_cast<char *>(&id), sizeof(int));
    fout.write(reinterpret_cast<char *>(&len), sizeof(int));
}

void write_source(ofstream &fout, const IncomeSource &In)
{
    int id = In.get_id();
    string name = In.get_name();
    int len = static_cast<int>(name.length());
    fout.write(reinterpret_cast<char *>(&id), sizeof(int));
    fout.write(reinterpret_cast<char *>(&len), sizeof(int));
}

void write_transaction(ofstream &fout, const Transaction &Tran)
{
    TransactionType type = Tran.get_TYPE();
    Date date = Tran.get_DATE();
    int ID = Tran.get_SOURCE_OR_CATEGORY_ID();
    double amount = Tran.get_AMOUNT();
    int wallet_id = Tran.get_WALLET();
    int len = static_cast<int>(Tran.get_DESC().length());
    fout.write(reinterpret_cast<char *>(&type), sizeof(TransactionType));
    write_date(fout, date);
    fout.write(reinterpret_cast<char *>(&ID), sizeof(int));
    fout.write(reinterpret_cast<char *>(&amount), sizeof(double));
    fout.write(reinterpret_cast<char *>(&wallet_id), sizeof(int));
    fout.write(reinterpret_cast<char *>(&len), sizeof(int));
}

void write_recurring(ofstream &fout, const RecurringTransaction &Recur)
{
    int id = Recur.getId();
    TransactionType type = Recur.getType();
    int id2 = Recur.getSourceOrCatId();
    int id3 = Recur.getWalletId();
    double amount = Recur.getAmount();
    Date date1 = Recur.getStartDate();
    Date date2 = Recur.getEndDate();
    bool b1 = Recur.getHasEndDate();
    int len1 = static_cast<int>(Recur.getLastAppliedMonth().length());
    int len2 = static_cast<int>(Recur.getDescription().length());
    fout.write(reinterpret_cast<char *>(&id), sizeof(int));
    fout.write(reinterpret_cast<char *>(&type), sizeof(TransactionType));
    fout.write(reinterpret_cast<char *>(&id2), sizeof(int));
    fout.write(reinterpret_cast<char *>(&id3), sizeof(int));
    fout.write(reinterpret_cast<char *>(&amount), sizeof(amount));
    write_date(fout, date1);
    write_date(fout, date2);
    fout.write(reinterpret_cast<char *>(&b1), sizeof(bool));
    fout.write(reinterpret_cast<char *>(&len1), sizeof(int));
    fout.write(reinterpret_cast<char *>(&len2), sizeof(int));
}

static bool isValidLength(int len)
{
    return len >= 0 && len <= 1000000;
}

void load_wallet(ifstream &fin, Wallet &target)
{
    int id = 0;
    double balance = 0.0;
    int len = 0;
    fin.read(reinterpret_cast<char *>(&id), sizeof(int));
    fin.read(reinterpret_cast<char *>(&balance), sizeof(double));
    fin.read(reinterpret_cast<char *>(&len), sizeof(int));
    if (!fin || !isValidLength(len))
    {
        fin.setstate(ios::failbit);
        return;
    }
    target = Wallet(id, string(len, '\0'), balance);
}

void load_expense(ifstream &fin, ExpenseCategory &target)
{
    int id = 0;
    int len = 0;
    fin.read(reinterpret_cast<char *>(&id), sizeof(int));
    fin.read(reinterpret_cast<char *>(&len), sizeof(int));
    if (!fin || !isValidLength(len))
    {
        fin.setstate(ios::failbit);
        return;
    }
    target = ExpenseCategory(id, string(len, '\0'));
}

void load_income(ifstream &fin, IncomeSource &target)
{
    int id = 0;
    int len = 0;
    fin.read(reinterpret_cast<char *>(&id), sizeof(int));
    fin.read(reinterpret_cast<char *>(&len), sizeof(int));
    if (!fin || !isValidLength(len))
    {
        fin.setstate(ios::failbit);
        return;
    }
    target = IncomeSource(id, string(len, '\0'));
}

void load_transaction(ifstream &fin, Transaction &target)
{
    TransactionType type = Income;
    Date date;
    int ID = 0;
    double amount = 0.0;
    int wallet_id = 0;
    int len = 0;
    fin.read(reinterpret_cast<char *>(&type), sizeof(TransactionType));
    date = load_date(fin);
    fin.read(reinterpret_cast<char *>(&ID), sizeof(int));
    fin.read(reinterpret_cast<char *>(&amount), sizeof(double));
    fin.read(reinterpret_cast<char *>(&wallet_id), sizeof(int));
    fin.read(reinterpret_cast<char *>(&len), sizeof(int));
    if (!fin || !isValidLength(len))
    {
        fin.setstate(ios::failbit);
        return;
    }
    target = Transaction(type, date, ID, amount, wallet_id, string(len, '\0'));
}

void load_recur(ifstream &fin, RecurringTransaction &target)
{
    int id = 0;
    TransactionType type = Expense;
    int id2 = 0;
    int id3 = 0;
    double amount = 0.0;
    Date date1, date2;
    bool b1 = false;
    int len1 = 0, len2 = 0;
    fin.read(reinterpret_cast<char *>(&id), sizeof(int));
    fin.read(reinterpret_cast<char *>(&type), sizeof(TransactionType));
    fin.read(reinterpret_cast<char *>(&id2), sizeof(int));
    fin.read(reinterpret_cast<char *>(&id3), sizeof(int));
    fin.read(reinterpret_cast<char *>(&amount), sizeof(amount));
    date1 = load_date(fin);
    date2 = load_date(fin);
    fin.read(reinterpret_cast<char *>(&b1), sizeof(bool));
    fin.read(reinterpret_cast<char *>(&len1), sizeof(int));
    fin.read(reinterpret_cast<char *>(&len2), sizeof(int));
    if (!fin || !isValidLength(len1) || !isValidLength(len2))
    {
        fin.setstate(ios::failbit);
        return;
    }
    target = RecurringTransaction(id, type, id2, id3, amount, date1, date2, b1, string(len1, '\0'), string(len2, '\0'));
}

void default_data(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
                  DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
                  DynamicArray<RecurringTransaction> &Recur)
{
    W.clear();
    Ex.clear();
    So.clear();
    Tran.clear();
    Recur.clear();

    W.push(Wallet(1, "Physical Cash", 0.0));
    W.push(Wallet(2, "Techcombank Debit", 0.0));
    W.push(Wallet(3, "MoMo E-Wallet", 0.0));

    Ex.push(ExpenseCategory(1, "Food & Dining"));
    Ex.push(ExpenseCategory(2, "Transportation"));
    Ex.push(ExpenseCategory(3, "House Rent"));
    Ex.push(ExpenseCategory(4, "Utilities"));
    Ex.push(ExpenseCategory(5, "Shopping"));

    So.push(IncomeSource(1, "Monthly Salary"));
    So.push(IncomeSource(2, "Project Bonus"));
    So.push(IncomeSource(3, "Freelance"));
    return;
}

bool save(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
          DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
          DynamicArray<RecurringTransaction> &Recur,
          const string &filename)
{
    ofstream fout(filename.c_str(), ios::binary);
    if (!fout)
    {
        return false;
    }

    fout.write(FILE_STORAGE_MAGIC, sizeof(FILE_STORAGE_MAGIC));

    int size[5];
    size[0] = W.getSize();
    size[1] = Ex.getSize();
    size[2] = So.getSize();
    size[3] = Tran.getSize();
    size[4] = Recur.getSize();
    fout.write(reinterpret_cast<char *>(size), 5 * sizeof(int));

    for (int i = 0; i < size[0]; i++)
    {
        write_wallet(fout, W[i]);
    }
    for (int i = 0; i < size[1]; i++)
    {
        write_expense(fout, Ex[i]);
    }
    for (int i = 0; i < size[2]; i++)
    {
        write_source(fout, So[i]);
    }
    for (int i = 0; i < size[3]; i++)
    {
        write_transaction(fout, Tran[i]);
    }
    for (int i = 0; i < size[4]; i++)
    {
        write_recurring(fout, Recur[i]);
    }

    for (int i = 0; i < size[0]; i++)
    {
        fout.write(W[i].get_NAME().data(), W[i].get_NAME().length());
    }
    for (int i = 0; i < size[1]; i++)
    {
        fout.write(Ex[i].get_name().data(), Ex[i].get_name().length());
    }
    for (int i = 0; i < size[2]; i++)
    {
        fout.write(So[i].get_name().data(), So[i].get_name().length());
    }
    for (int i = 0; i < size[3]; i++)
    {
        fout.write(Tran[i].get_DESC().data(), Tran[i].get_DESC().length());
    }
    for (int i = 0; i < size[4]; i++)
    {
        fout.write(Recur[i].getLastAppliedMonth().data(), Recur[i].getLastAppliedMonth().length());
        fout.write(Recur[i].getDescription().data(), Recur[i].getDescription().length());
    }
    fout.flush();
    return fout.good();
}

bool load(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
          DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
          DynamicArray<RecurringTransaction> &Recur,
          const string &filename)
{
    ifstream fin(filename.c_str(), ios::binary);
    if (!fin)
    {
        return false;
    }

    char magic[sizeof(FILE_STORAGE_MAGIC)]{};
    fin.read(magic, sizeof(magic));
    if (!fin || memcmp(magic, FILE_STORAGE_MAGIC, sizeof(FILE_STORAGE_MAGIC)) != 0)
    {
        return false;
    }

    int size[5]{};
    fin.read(reinterpret_cast<char *>(size), 5 * sizeof(int));
    if (!fin)
    {
        return false;
    }
    for (int i = 0; i < 5; i++)
    {
        if (size[i] < 0 || size[i] > 1000000)
        {
            return false;
        }
    }

    DynamicArray<Wallet> newW;
    DynamicArray<ExpenseCategory> newEx;
    DynamicArray<IncomeSource> newSo;
    DynamicArray<Transaction> newTran;
    DynamicArray<RecurringTransaction> newRecur;

    for (int i = 0; i < size[0]; i++)
    {
        Wallet temp;
        load_wallet(fin, temp);
        if (!fin)
            return false;
        newW.push(temp);
    }
    for (int i = 0; i < size[1]; i++)
    {
        ExpenseCategory temp;
        load_expense(fin, temp);
        if (!fin)
            return false;
        newEx.push(temp);
    }
    for (int i = 0; i < size[2]; i++)
    {
        IncomeSource temp;
        load_income(fin, temp);
        if (!fin)
            return false;
        newSo.push(temp);
    }
    for (int i = 0; i < size[3]; i++)
    {
        Transaction temp;
        load_transaction(fin, temp);
        if (!fin)
            return false;
        newTran.push(temp);
    }
    for (int i = 0; i < size[4]; i++)
    {
        RecurringTransaction temp;
        load_recur(fin, temp);
        if (!fin)
            return false;
        newRecur.push(temp);
    }

    for (int i = 0; i < size[0]; i++)
    {
        int len = static_cast<int>(newW[i].get_NAME().length());
        string temp(len, '\0');
        if (len > 0 && !fin.read(&temp[0], len))
            return false;
        newW[i].set_NAME(temp);
    }
    for (int i = 0; i < size[1]; i++)
    {
        int len = static_cast<int>(newEx[i].get_name().length());
        string temp(len, '\0');
        if (len > 0 && !fin.read(&temp[0], len))
            return false;
        newEx[i].edit_Category(temp);
    }
    for (int i = 0; i < size[2]; i++)
    {
        int len = static_cast<int>(newSo[i].get_name().length());
        string temp(len, '\0');
        if (len > 0 && !fin.read(&temp[0], len))
            return false;
        newSo[i].edit_IncomeSource(temp);
    }
    for (int i = 0; i < size[3]; i++)
    {
        int len = static_cast<int>(newTran[i].get_DESC().length());
        string temp(len, '\0');
        if (len > 0 && !fin.read(&temp[0], len))
            return false;
        newTran[i].set_DESC(temp);
    }
    for (int i = 0; i < size[4]; i++)
    {
        int len1 = static_cast<int>(newRecur[i].getLastAppliedMonth().length());
        int len2 = static_cast<int>(newRecur[i].getDescription().length());
        string temp1(len1, '\0');
        string temp2(len2, '\0');
        if (len1 > 0 && !fin.read(&temp1[0], len1))
            return false;
        if (len2 > 0 && !fin.read(&temp2[0], len2))
            return false;
        newRecur[i].setLastAppliedMonth(temp1);
        newRecur[i].setDescription(temp2);
    }

    W = newW;
    Ex = newEx;
    So = newSo;
    Tran = newTran;
    Recur = newRecur;
    return true;
}

bool copy_file(string src_file, string des_file)
{
    if (src_file == des_file)
    {
        return true;
    }
    ifstream fin(src_file, ios::binary);
    if (!fin)
    {
        return false;
    }
    ofstream fout(des_file, ios::binary);
    if (!fout)
    {
        return false;
    }
    char temp[4096];
    while (fin.read(temp, sizeof(temp)) || fin.gcount() > 0)
    {
        fout.write(temp, fin.gcount());
        if (!fout)
        {
            return false;
        }
    }
    fout.flush();
    return (!fin.bad() && fout.good());
}