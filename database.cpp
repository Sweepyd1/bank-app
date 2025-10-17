#include "database.hpp"
#include <stdexcept>
#include <iostream>

Database::Database(const std::string& conn_str)
    : conn(conn_str) {
    if (!conn.is_open()) {
        throw std::runtime_error("Не удалось подключиться к PostgreSQL");
    }
    std::cout << "✅ Подключение к БД успешно!\n";
}

long long Database::create_account(const std::string& owner_name) {
    pqxx::work txn(conn);
    pqxx::result res = txn.exec_params(
        "INSERT INTO accounts (owner_name, balance) VALUES ($1, 0) RETURNING id",
        owner_name
    );
    long long id = res[0][0].as<long long>();
    txn.commit();
    return id;
}

void Database::deposit(long long account_id, double amount) {
    if (amount <= 0) throw std::invalid_argument("Сумма должна быть > 0");
    pqxx::work txn(conn);
    txn.exec_params(
        "UPDATE accounts SET balance = balance + $1 WHERE id = $2",
        amount, account_id
    );
    txn.exec_params(
        "INSERT INTO transactions (account_id, amount, type) VALUES ($1, $2, 'deposit')",
        account_id, amount
    );
    txn.commit();
}

void Database::withdraw(long long account_id, double amount) {
    if (amount <= 0) throw std::invalid_argument("Сумма должна быть > 0");

    pqxx::work txn(conn);
    double balance = txn.query_value<double>(
        "SELECT balance FROM accounts WHERE id = $1", account_id
    );
    if (balance < amount) {
        throw std::runtime_error("Недостаточно средств");
    }

    txn.exec_params(
        "UPDATE accounts SET balance = balance - $1 WHERE id = $2",
        amount, account_id
    );
    txn.exec_params(
        "INSERT INTO transactions (account_id, amount, type) VALUES ($1, $2, 'withdraw')",
        account_id, amount
    );
    txn.commit();
}

double Database::get_balance(long long account_id) {
    pqxx::work txn(conn);
    double balance = txn.query_value<double>(
        "SELECT balance FROM accounts WHERE id = $1", account_id
    );
    return balance;
}

std::vector<Transaction> Database::get_transactions(long long account_id) {
    pqxx::work txn(conn);
    pqxx::result res = txn.exec_params(
        "SELECT id, account_id, amount, type, created_at FROM transactions WHERE account_id = $1 ORDER BY created_at DESC",
        account_id
    );

    std::vector<Transaction> transactions;
    for (const auto& row : res) {
        transactions.push_back({
            row[0].as<long long>(),
            row[1].as<long long>(),
            row[2].as<double>(),
            row[3].as<std::string>(),
            row[4].as<std::string>()
        });
    }
    txn.commit();
    return transactions;
}

std::vector<Account> Database::search_accounts(const std::string& name_part) {
    pqxx::work txn(conn);
    pqxx::result res = txn.exec_params(
        "SELECT id, owner_name, balance FROM accounts WHERE owner_name ILIKE $1",
        "%" + name_part + "%"
    );

    std::vector<Account> accounts;
    for (const auto& row : res) {
        accounts.push_back({
            row[0].as<long long>(),
            row[1].as<std::string>(),
            row[2].as<double>()
        });
    }
    txn.commit();
    return accounts;
}