#include "bank_service.hpp"
#include <iostream>
#include <string>
#include <limits>
#include <iomanip> 

BankService::BankService(Database& database) 
    : db(database) {}

void BankService::open_account() {
    std::cout << "\n📝 Открытие нового счёта\n";
    std::cout << "Введите имя владельца: ";
    std::string name;
    std::getline(std::cin, name);

    if (name.empty()) {
        std::cout << "❌ Имя не может быть пустым.\n";
        return;
    }

    try {
        current_account_id = db.create_account(name);
        std::cout << "✅ Счёт успешно открыт!\n";
        std::cout << "Ваш ID счёта: " << current_account_id << "\n";
    } catch (const std::exception& e) {
        std::cerr << "❌ Ошибка при создании счёта: " << e.what() << "\n";
    }
}

void BankService::deposit_money() {
    if (!is_logged_in()) {
        std::cout << "❌ У вас нет активного счёта. Сначала откройте счёт или найдите существующий.\n";
        return;
    }

    std::cout << "\n💰 Пополнение счёта (ID: " << current_account_id << ")\n";
    std::cout << "Введите сумму: ";
    double amount;
    if (!(std::cin >> amount)) {
        std::cout << "❌ Неверный формат суммы.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера

    if (amount <= 0) {
        std::cout << "❌ Сумма должна быть больше нуля.\n";
        return;
    }

    try {
        db.deposit(current_account_id, amount);
        std::cout << "✅ Счёт пополнен на " << std::fixed << std::setprecision(2) << amount << "\n";
    } catch (const std::exception& e) {
        std::cerr << "❌ Ошибка при пополнении: " << e.what() << "\n";
    }
}

void BankService::withdraw_money() {
    if (!is_logged_in()) {
        std::cout << "❌ У вас нет активного счёта. Сначала откройте счёт или найдите существующий.\n";
        return;
    }

    std::cout << "\n💸 Снятие средств (ID: " << current_account_id << ")\n";
    std::cout << "Введите сумму: ";
    double amount;
    if (!(std::cin >> amount)) {
        std::cout << "❌ Неверный формат суммы.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (amount <= 0) {
        std::cout << "❌ Сумма должна быть больше нуля.\n";
        return;
    }

    try {
        db.withdraw(current_account_id, amount);
        std::cout << "✅ Снято " << std::fixed << std::setprecision(2) << amount << " с вашего счёта.\n";
    } catch (const std::exception& e) {
        std::cerr << "❌ Ошибка при снятии: " << e.what() << "\n";
    }
}

void BankService::show_balance() {
    if (!is_logged_in()) {
        std::cout << "❌ У вас нет активного счёта.\n";
        return;
    }

    try {
        double balance = db.get_balance(current_account_id);
        std::cout << "\n💰 Текущий баланс счёта " << current_account_id << ": "
                  << std::fixed << std::setprecision(2) << balance << "\n";
    } catch (const std::exception& e) {
        std::cerr << "❌ Ошибка при получении баланса: " << e.what() << "\n";
    }
}

void BankService::show_transactions() {
    if (!is_logged_in()) {
        std::cout << "❌ У вас нет активного счёта.\n";
        return;
    }

    try {
        auto transactions = db.get_transactions(current_account_id);
        std::cout << "\n📜 История транзакций для счёта " << current_account_id << ":\n";
        if (transactions.empty()) {
            std::cout << "📭 Нет транзакций.\n";
            return;
        }

        std::cout << std::left << std::setw(5) << "ID"
                  << std::setw(10) << "Сумма"
                  << std::setw(10) << "Тип"
                  << "Дата и время\n";
        std::cout << std::string(50, '-') << "\n";

        for (const auto& t : transactions) {
            std::cout << std::left
                      << std::setw(5) << t.id
                      << std::setw(10) << std::fixed << std::setprecision(2) << t.amount
                      << std::setw(10) << t.type
                      << t.created_at << "\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "❌ Ошибка при получении транзакций: " << e.what() << "\n";
    }
}

void BankService::search_accounts() {
    std::cout << "\n🔍 Поиск счёта по имени владельца\n";
    std::cout << "Введите часть имени: ";
    std::string name_part;
    std::getline(std::cin, name_part);

    if (name_part.empty()) {
        std::cout << "❌ Запрос не может быть пустым.\n";
        return;
    }

    try {
        auto accounts = db.search_accounts(name_part);
        if (accounts.empty()) {
            std::cout << "❌ Счета с таким именем не найдены.\n";
            return;
        }

        std::cout << "\nНайдено " << accounts.size() << " счёт(ов):\n";
        std::cout << std::left << std::setw(10) << "ID"
                  << std::setw(20) << "Имя"
                  << "Баланс\n";
        std::cout << std::string(40, '-') << "\n";

        for (size_t i = 0; i < accounts.size(); ++i) {
            std::cout << std::left
                      << std::setw(10) << accounts[i].id
                      << std::setw(20) << accounts[i].owner_name
                      << std::fixed << std::setprecision(2) << accounts[i].balance << "\n";
        }

        std::cout << "\nВведите ID счёта, чтобы выбрать его: ";
        long long selected_id;
        if (!(std::cin >> selected_id)) {
            std::cout << "❌ Неверный формат ID.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        bool found = false;
        for (const auto& acc : accounts) {
            if (acc.id == selected_id) {
                current_account_id = selected_id;
                std::cout << "✅ Счёт " << selected_id << " выбран как активный.\n";
                found = true;
                break;
            }
        }

        if (!found) {
            std::cout << "❌ Выбранный ID не найден в результатах поиска.\n";
            current_account_id = -1;
        }

    } catch (const std::exception& e) {
        std::cerr << "❌ Ошибка при поиске счетов: " << e.what() << "\n";
    }
}