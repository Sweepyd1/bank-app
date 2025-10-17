# 🏦 Console Banking Application (My First C++ Project)

This is my first hands-on C++ project: a **console-based banking system** that simulates core banking operations such as account creation, deposits, withdrawals, and transaction history viewing. The application interacts with a **PostgreSQL database** to persist user data and ensure data integrity through ACID-compliant transactions.

---

## 📋 Project Specification (Task)

> Implement a simple banking system in C++ with the following requirements:
> - Users can **register** by providing a name, which creates a new bank account with zero balance.
> - Users can **log in** by searching for their name (fuzzy match supported).
> - Once authenticated, users can:
>   - Check their **current balance**
>   - View **transaction history** (deposits/withdrawals)
>   - (Future) Perform deposits and withdrawals
> - All data must be stored in a **PostgreSQL database**
> - The application must be **console-based** (no GUI)
> - Use proper **error handling** and **user-friendly messages**
> - Follow **object-oriented principles** (separation of concerns, encapsulation)

---

## ✨ Features

- ✅ Account registration with unique ID generation  
- ✅ Account lookup by partial name match (`ILIKE` in PostgreSQL)  
- ✅ Balance inquiry  
- ✅ Full transaction history (with timestamps)  
- ✅ ACID-compliant database transactions using `pqxx::work`  
- ✅ Protection against invalid inputs (e.g., negative amounts)  
- ✅ Safe SQL execution with **parameterized queries** (no SQL injection)  

---

## 🛠️ Technologies Used

- **Language**: C++17  
- **Database**: PostgreSQL  
- **Database Driver**: [libpqxx](https://github.com/jtv/libpqxx) (C++ client API for PostgreSQL)  
- **Build System**: CMake  
- **Compiler**: GCC or Clang (C++17 compatible)  

