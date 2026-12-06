#include "../include/EditTransaction.h"
#include "../include/InputValidator.h"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    DynamicArray<Wallet> w;
    DynamicArray<IncomeSource> src;
    DynamicArray<ExpenseCategory> cat;
    DynamicArray<Transaction> tr;

    createWallet(w, 1, "Cash", 500.0);
    createWallet(w, 2, "Empty", 0.0);
    add(src, IncomeSource(1, "Salary"));
    add(cat, ExpenseCategory(1, "Food"));
    add(cat, ExpenseCategory(2, "Rent"));
    Date d(13, 11, 2026), later(14, 11, 2026);

    tr.push(Transaction(Income, d, 1, 200.0, 1, "Salary"));  w[0].Deposit(200.0);    // ví 1 = 700
    tr.push(Transaction(Expense, d, 1, 50.0, 1, "Lunch"));   w[0].Withdrawal(50.0);  // ví 1 = 650
    tr.push(Transaction(Income, d, 1, 100.0, 2, "Gift"));                            // ví 2 = 0 (đã tiêu hết)

    // ---- tìm kiếm ----
    DynamicArray<int> r = findByWallet(tr, 1);
    assert(r.getSize() == 2 && r[0] == 0 && r[1] == 1);
    assert(findByWallet(tr, 99).getSize() == 0);
    assert(findByDateRange(tr, d, d).getSize() == 3);
    assert(findByDateRange(tr, later, later).getSize() == 0);
    assert(findBySourceOrCategory(tr, Income, 1).getSize() == 2);
    assert(findBySourceOrCategory(tr, Expense, 1).getSize() == 1);
    assert(findBySourceOrCategory(tr, Expense, 2).getSize() == 0);

    // ---- sửa thành công, số dư theo chênh lệch ----
    assert(editTransaction(tr, src, cat, w, 0, d, 1, 300.0, "a") == EDIT_TRANS_SUCCEEDED);
    assert(std::fabs(w[0].get_BALANCE() - 750.0) < 1e-6);
    assert(std::fabs(tr[0].get_AMOUNT() - 300.0) < 1e-6);      // giao dịch trong mảng đã đổi
    assert(editTransaction(tr, src, cat, w, 1, later, 2, 80.0, "b") == EDIT_TRANS_SUCCEEDED);
    assert(std::fabs(w[0].get_BALANCE() - 720.0) < 1e-6);
    assert(tr[1].get_SOURCE_OR_CATEGORY_ID() == 2 && tr[1].get_DATE().isEqual(later));

    // ---- bị từ chối thì không đổi gì ----
    assert(editTransaction(tr, src, cat, w, 1, d, 2, 5000.0, "x") == EDIT_TRANS_INSUFFICIENT_FUNDS);
    assert(std::fabs(w[0].get_BALANCE() - 720.0) < 1e-6);
    assert(std::fabs(tr[1].get_AMOUNT() - 80.0) < 1e-6);
    assert(editTransaction(tr, src, cat, w, 2, d, 1, 50.0, "x") == EDIT_TRANS_INSUFFICIENT_FUNDS);
    assert(std::fabs(w[1].get_BALANCE() - 0.0) < 1e-6);

    // ---- dữ liệu vào sai ----
    assert(editTransaction(tr, src, cat, w, -1, d, 1, 10.0, "x") == EDIT_TRANS_INVALID_INDEX);
    assert(editTransaction(tr, src, cat, w, 3, d, 1, 10.0, "x") == EDIT_TRANS_INVALID_INDEX);
    assert(editTransaction(tr, src, cat, w, 0, d, 1, 0.0, "x") == EDIT_TRANS_INVALID_AMOUNT);
    assert(editTransaction(tr, src, cat, w, 0, d, 1, -5.0, "x") == EDIT_TRANS_INVALID_AMOUNT);
    assert(editTransaction(tr, src, cat, w, 0, d, 99, 10.0, "x") == EDIT_TRANS_INVALID_SOURCE);
    assert(editTransaction(tr, src, cat, w, 1, d, 99, 10.0, "x") == EDIT_TRANS_INVALID_SOURCE);
    assert(tr.getSize() == 3);

    // ---- xóa ----
    assert(deleteTransaction(tr, w, 5) == DEL_TRANS_INVALID_INDEX);
    assert(deleteTransaction(tr, w, -1) == DEL_TRANS_INVALID_INDEX);

    // xóa Expense 80: hoàn tiền, ví 1 = 800
    assert(deleteTransaction(tr, w, 1) == DEL_TRANS_SUCCEEDED);
    assert(std::fabs(w[0].get_BALANCE() - 800.0) < 1e-6);
    assert(tr.getSize() == 2);

    // giờ tr[1] là Income 100 của ví 2 (đang 0): không đảo được
    assert(deleteTransaction(tr, w, 1) == DEL_TRANS_CANNOT_REVERSE);
    assert(tr.getSize() == 2 && std::fabs(w[1].get_BALANCE() - 0.0) < 1e-6);

    // xóa Income 300 của ví 1: trừ lại, ví 1 = 500
    assert(deleteTransaction(tr, w, 0) == DEL_TRANS_SUCCEEDED);
    assert(std::fabs(w[0].get_BALANCE() - 500.0) < 1e-6);
    assert(tr.getSize() == 1);

    // ví của giao dịch đã bị xóa
    createWallet(w, 3, "Temp", 100.0);
    tr.push(Transaction(Expense, d, 1, 10.0, 3, "x"));
    deleteWallet(w, 3);
    assert(deleteTransaction(tr, w, 1) == DEL_TRANS_WALLET_NOT_FOUND);
    assert(editTransaction(tr, src, cat, w, 1, d, 1, 20.0, "x") == EDIT_TRANS_WALLET_NOT_FOUND);
    assert(tr.getSize() == 2);

    std::cout << "All edit/delete/search transaction tests passed!\n";
    return 0;
}
//All edit/delete/search transaction tests passed!
/*
g++ test/test_edit_transaction.cpp src/EditTransaction.cpp src/Wallet.cpp src/InputValidator.cpp 
src/Date.cpp src/IncomeSource.cpp src/ExpenseCategory.cpp -Iinclude -o test_edit.exe

./test_edit.exe
*/