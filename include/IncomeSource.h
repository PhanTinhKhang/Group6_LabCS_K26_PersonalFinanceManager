#ifndef IncomeSource_H
#define IncomeSource_H
#include "DynamicArray.h"
#include <string>
#include <iostream>

class IncomeSource
{
private:
    int ID;
    std::string NAME;

public:
    IncomeSource() : ID(0), NAME("") {}

    IncomeSource(int ID, std::string NAME);
    int get_id() const;
    std::string get_name() const;
    void edit_IncomeSource(std::string newNAME);
};

void set_name(IncomeSource &item);

bool search(int ID, DynamicArray<IncomeSource> &storage, int &idx);

void print(const IncomeSource &item, std::ostream &fout = std::cout);

bool add(DynamicArray<IncomeSource> &storage, IncomeSource item);

bool del(DynamicArray<IncomeSource> &storage, IncomeSource item);

void view(DynamicArray<IncomeSource> &storage, std::ostream &fout = std::cout);

std::string getSourceNameById(int ID, DynamicArray<IncomeSource> &storage);

#endif