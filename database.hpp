#pragma once
#include <string>
#include <vector>
#include <pqxx/pqxx>

struct Account {
    long long id;
    std::string owner_name;
    double balance;
    std::string created_at;
};

struct Transaction {
    long long id;
    long long account_id;
    double amount;
    std::string type;
    std::string created_at;
};

class Database {
    pqxx::connection conn;
public:
    explicit Database(const std::string& conn_str);
    long long create_account(const std::string& owner_name);
    void deposit(long long account_id, double amount);
    void withdraw(long long account_id, double amount);
    double get_balance(long long account_id);
    std::vector<Transaction> get_transactions(long long account_id);
    std::vector<Account> search_accounts(const std::string& name_part);
};