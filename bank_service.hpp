#pragma once
#include "database.hpp"
#include <string>

class BankService {
private:
    Database& db;
    long long current_account_id = -1;

public:
    explicit BankService(Database& database);

    void open_account();
    void deposit_money();
    void withdraw_money();
    void show_balance();
    void show_transactions();
    void search_accounts();

    bool is_logged_in() const { return current_account_id != -1; }
};