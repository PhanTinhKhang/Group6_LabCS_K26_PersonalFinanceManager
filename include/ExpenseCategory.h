#ifndef ExpenseCategory_H
#define ExpenseCategory_H
#include "DynamicArray.h"
#include <string>
#include <iostream>

class ExpenseCategory
{
private:
    int ID;
    std::string NAME;

public:
    ExpenseCategory() : ID(0), NAME("") {}

    ExpenseCategory(int ID, std::string NAME);
    int get_id() const;
    std::string get_name() const;
    void edit_Category(std::string newNAME);
};

void set_name(ExpenseCategory &item);

bool search(int ID, DynamicArray<ExpenseCategory> &storage, int &idx);

void print(ExpenseCategory item, std::ostream &fout = std::cout);

bool add(DynamicArray<ExpenseCategory> &storage, ExpenseCategory item);

bool del(DynamicArray<ExpenseCategory> &storage, ExpenseCategory item);

void view(DynamicArray<ExpenseCategory> &storage, std::ostream &fout = std::cout);

std::string getCategoryNameById(int ID, DynamicArray<ExpenseCategory> &storage);

#endif