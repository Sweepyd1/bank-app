#include "bank_service.hpp"
#include <iostream>

int main() {
    try {
        Database db("host=localhost dbname=bankdb user=postgres password=");
        BankService bank(db);

        char choice;
        do {
            std::cout << "\n🏦 Банк — главное меню\n";
            std::cout << "1. Открыть счёт\n";
            std::cout << "2. Пополнить счёт\n";
            std::cout << "3. Снять деньги\n";
            std::cout << "4. Показать баланс\n";
            std::cout << "5. История транзакций\n";
            std::cout << "6. Найти счёт по имени\n";
            std::cout << "0. Выход\n";
            std::cout << "Выбор: ";
            std::cin >> choice;
            std::cin.ignore();

            switch (choice) {
                case '1': bank.open_account(); break;
                case '2': bank.deposit_money(); break;
                case '3': bank.withdraw_money(); break;
                case '4': bank.show_balance(); break;
                case '5': bank.show_transactions(); break;
                case '6': bank.search_accounts(); break;
                case '0': std::cout << "До свидания!\n"; break;
                default: std::cout << "Неверный выбор.\n";
            }
        } while (choice != '0');

    } catch (const std::exception& e) {
        std::cerr << "💥 ошибка: " << e.what() << "\n";
        return 1;
    }
}