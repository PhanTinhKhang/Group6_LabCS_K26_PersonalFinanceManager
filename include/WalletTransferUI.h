#ifndef WALLETSTRANSFER_H
#define WALLETSTRANSFER_H

#include "DynamicArray.h"
#include "Wallet.h"

void handleWalletsTransfer(DynamicArray<Wallet> &wallets, bool& hasChange);

#endif
