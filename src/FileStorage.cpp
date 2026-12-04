#include "../include/FileStorage.h"
using namespace std;

void write_string_detail(ofstream &fout, string &str)
{
    int len = str.length();
    fout.write(reinterpret_cast<char *>(str.data()), len);
    return;
}

void write_date(ofstream &fout, Date &D)
{
    fout.write(reinterpret_cast<char *>(&D), sizeof(int) * 3);
    return;
}

Date load_date(ifstream &fin)
{
    int num[3]{};
    fin.read(reinterpret_cast<char *>(num), 3 * sizeof(int));
    return Date(num[0], num[1], num[2]);
}

void write_wallet(ofstream &fout, const Wallet &W) // id balance len offset
{
    int id = W.get_ID();
    double balance = W.get_BALANCE();
    string name = W.get_NAME();
    int len = name.length();
    fout.write(reinterpret_cast<char *>(&id), sizeof(int));
    fout.write(reinterpret_cast<char *>(&balance), sizeof(double));
    fout.write(reinterpret_cast<char *>(&len), sizeof(int));
    return;
}
void write_expense(ofstream &fout, const ExpenseCategory &E)
{
    int id = E.get_id();
    string name = E.get_name();
    int len = name.length();
    fout.write(reinterpret_cast<char *>(&id), sizeof(int));
    fout.write(reinterpret_cast<char *>(&len), sizeof(int));
    return;
}
void write_source(ofstream &fout, const IncomeSource &In)
{
    int id = In.get_id();
    string name = In.get_name();
    int len = name.length();
    fout.write(reinterpret_cast<char *>(&id), sizeof(int));
    fout.write(reinterpret_cast<char *>(&len), sizeof(int));
    return;
}
void write_transaction(ofstream &fout, const Transaction &Tran)
{
    TransactionType type = Tran.get_TYPE();
    Date date = Tran.get_DATE();
    int ID = Tran.get_SOURCE_OR_CATEGORY_ID();
    double amount = Tran.get_AMOUNT();
    int wallet_id = Tran.get_WALLET();
    int len = Tran.get_DESC().length();
    fout.write(reinterpret_cast<char *>(&type), sizeof(TransactionType));
    write_date(fout, date);
    fout.write(reinterpret_cast<char *>(&ID), sizeof(int));
    fout.write(reinterpret_cast<char *>(&amount), sizeof(double));
    fout.write(reinterpret_cast<char *>(&wallet_id), sizeof(int));
    fout.write(reinterpret_cast<char *>(&len), sizeof(int));
    return;
}
void write_recurring(ofstream &fout, const RecurringTransaction &Recur)
{
    int id = Recur.getId();
    TransactionType type = Recur.getType();
    int id2 = Recur.getSourceOrCatId();
    int id3 = Recur.getWalletId();
    double amount = Recur.getAmount();
    Date date1 = Recur.getStartDate(), date2 = Recur.getEndDate();
    bool b1 = Recur.getHasEndDate();
    int len1 = Recur.getLastAppliedMonth().length(), len2 = Recur.getDescription().length();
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
    return;
}

void load_wallet(ifstream &fin, Wallet &target)
{
    int id;
    double balance;
    int len;
    fin.read(reinterpret_cast<char *>(&id), sizeof(int));
    fin.read(reinterpret_cast<char *>(&balance), sizeof(double));
    fin.read(reinterpret_cast<char *>(&len), sizeof(int));
    target = Wallet(id, string(len, '\0'), balance);
    return;
}

void load_expense(ifstream &fin, ExpenseCategory &target)
{
    int id;
    int len;
    fin.read(reinterpret_cast<char *>(&id), sizeof(int));
    fin.read(reinterpret_cast<char *>(&len), sizeof(int));
    target = ExpenseCategory(id, string(len, '\0'));
    return;
}

void load_income(ifstream &fin, IncomeSource &target)
{
    int id;
    int len;
    fin.read(reinterpret_cast<char *>(&id), sizeof(int));
    fin.read(reinterpret_cast<char *>(&len), sizeof(int));
    target = IncomeSource(id, string(len, '\0'));
    return;
}

void load_transaction(ifstream &fin, Transaction &target)
{
    TransactionType type;
    Date date;
    int ID;
    double amount;
    int wallet_id;
    int len;
    fin.read(reinterpret_cast<char *>(&type), sizeof(TransactionType));
    date = load_date(fin);
    fin.read(reinterpret_cast<char *>(&ID), sizeof(int));
    fin.read(reinterpret_cast<char *>(&amount), sizeof(double));
    fin.read(reinterpret_cast<char *>(&wallet_id), sizeof(int));
    fin.read(reinterpret_cast<char *>(&len), sizeof(int));
    target = Transaction(type, date, ID, amount, wallet_id, string(len, '\0'));
    return;
}

void load_recur(ifstream &fin, RecurringTransaction &target)
{
    int id;
    TransactionType type;
    int id2;
    int id3;
    double amount;
    Date date1, date2;
    bool b1;
    int len1, len2;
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
    target = RecurringTransaction(id, type, id2, id3, amount, date1, date2, b1, string(len1, '\n'), string(len2, '\n'));
    return;
}

bool save(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
          DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
          DynamicArray<RecurringTransaction> &Recur)
{
    ofstream fout("../test/Storage.bin", ios::binary);
    if (!fout)
    {
        cerr << "File open error during save.\n";
        return false;
    }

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
        fout.write((W[i].get_NAME().data()), W[i].get_NAME().length());
    }
    for (int i = 0; i < size[1]; i++)
    {
        fout.write((Ex[i].get_name().data()), Ex[i].get_name().length());
    }
    for (int i = 0; i < size[2]; i++)
    {
        fout.write((So[i].get_name().data()), So[i].get_name().length());
    }
    for (int i = 0; i < size[3]; i++)
    {
        fout.write((Tran[i].get_DESC().data()), Tran[i].get_DESC().length());
    }
    for (int i = 0; i < size[4]; i++)
    {
        fout.write((Recur[i].getLastAppliedMonth().data()), Recur[i].getLastAppliedMonth().length());
        fout.write((Recur[i].getDescription().data()), Recur[i].getDescription().length());
    }
    fout.flush();
    bool ok = fout.good();
    return ok;
}

bool load(DynamicArray<Wallet> &W, DynamicArray<ExpenseCategory> &Ex,
          DynamicArray<IncomeSource> &So, DynamicArray<Transaction> &Tran,
          DynamicArray<RecurringTransaction> &Recur)
{
    ifstream fin("../test/Storage.bin", ios::binary);
    if (!fin)
    {
        cerr << "File open error during load.\n";
        return false;
    }
    int size[5]{};
    fin.read(reinterpret_cast<char *>(size), 5 * sizeof(int));
    W.clear();
    Ex.clear();
    So.clear();
    Tran.clear();
    Recur.clear();

    for (int i = 0; i < size[0]; i++)
    {
        Wallet temp;
        load_wallet(fin, temp);
        W.push(temp);
    }
    for (int i = 0; i < size[1]; i++)
    {
        ExpenseCategory temp;
        load_expense(fin, temp);
        Ex.push(temp);
    }
    for (int i = 0; i < size[2]; i++)
    {
        IncomeSource temp;
        load_income(fin, temp);
        So.push(temp);
    }
    for (int i = 0; i < size[3]; i++)
    {
        Transaction temp;
        load_transaction(fin, temp);
        Tran.push(temp);
    }
    for (int i = 0; i < size[4]; i++)
    {
        RecurringTransaction temp;
        load_recur(fin, temp);
        Recur.push(temp);
    }

    for (int i = 0; i < size[0]; i++)
    {
        string temp(W[i].get_NAME().length(), '\0');
        fin.read(temp.data(), W[i].get_NAME().length());
        W[i].set_NAME(temp);
    }
    for (int i = 0; i < size[1]; i++)
    {
        string temp(Ex[i].get_name().length(), '\0');
        fin.read(temp.data(), Ex[i].get_name().length());
        Ex[i].edit_Category(temp);
    }
    for (int i = 0; i < size[2]; i++)
    {
        string temp(So[i].get_name().length(), '\0');
        fin.read(temp.data(), So[i].get_name().length());
        So[i].edit_IncomeSource(temp);
    }
    for (int i = 0; i < size[3]; i++)
    {
        string temp(Tran[i].get_DESC().length(), '\0');
        fin.read(temp.data(), Tran[i].get_DESC().length());
        Tran[i].set_DESC(temp);
    }
    for (int i = 0; i < size[4]; i++)
    {
        string temp1(Recur[i].getLastAppliedMonth().length(), '\0');
        string temp2(Recur[i].getDescription().length(), '\0');
        fin.read(temp1.data(), Recur[i].getLastAppliedMonth().length());
        fin.read(temp2.data(), Recur[i].getDescription().length());
        Recur[i].setLastAppliedMonth(temp1);
        Recur[i].setDescription(temp2);
    }
    bool ok = fin.good();
    return ok;
}