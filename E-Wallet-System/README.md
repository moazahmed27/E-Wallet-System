# E-Wallet System

A desktop digital wallet application with a graphical interface (SFML). You can create accounts, log in, send and request money, view your balance and transaction history, and—as an admin—manage all users and view system-wide data.

---

## What It Does

The app simulates a small “bank” running on your computer. Users have their own wallet with a balance. They can send money to other users, request money from others (which the other user can approve or reject), and see their full transaction history. Passwords are hashed; data is saved to a single file (`wallet_data.dat`) in the folder where you run the app, so it persists between sessions.

There are two roles: **regular users** and **admins**. Admins can manage every user (suspend, activate, adjust balance, delete, add, edit username/password), view any user’s transactions, see all balances, and check system statistics.

---

## User Functionality

| Feature | Description |
|--------|-------------|
| **Register** | Create a new account with username and password. New users receive an initial balance (e.g. $1000). |
| **Login / Logout** | Sign in with your credentials; sign out when done. |
| **Send money** | Transfer money to another user by username. You can add an optional description. |
| **Request money** | Ask another user for a specific amount. They see it as a pending request and can approve or reject it. |
| **View balance** | See your current wallet balance on the dashboard. |
| **Transaction history** | See a list of all your transactions (transfers, requests, etc.) with amount, date, and description. |
| **Pending requests** | See money requests you’ve sent that are still waiting for approval or rejection. |
| **Change password** | Update your password; you must enter your current password first. |
| **Notifications** | In-app notifications about relevant events (e.g. request approved/rejected). |
| **Top recipients** | See who you’ve sent the most money to (e.g. top 3). |

---

## Admin Functionality

| Feature | Description |
|--------|-------------|
| **List users** | View all registered usernames. |
| **Suspend / Activate user** | Disable or re-enable a user’s account (suspended users cannot log in). |
| **Adjust balance** | Set a user’s wallet balance to a specific amount. |
| **Delete user** | Permanently remove a user account. |
| **Add user** | Create a new user (optionally as admin) from the admin panel. |
| **Edit username** | Change a user’s username (admin only). |
| **Edit password** | Set a new password for any user. |
| **View user transactions** | Open the full transaction history of any user. |
| **All users’ balances** | See a list of every user and their current balance. |
| **Check if user is locked** | See whether a user is suspended/locked. |
| **Unlock user** | Reactivate a locked/suspended user. |
| **System bank balance** | View the system’s internal “bank” balance (used for the wallet model). |

---

## Data and Security

- **Storage:** All data (users, balances, transactions) is saved automatically to `wallet_data.dat` in the application’s working directory. No external database is required.
- **Passwords:** Stored as hashes (using the project’s hashing utilities), not plain text.

---

## Build

See **[BUILD.md](BUILD.md)** for step-by-step instructions (Linux, Windows with MinGW, and Visual Studio).

**Requirements:** C++17 compiler, [SFML 2.5+](https://www.sfml-dev.org/) (graphics).

```bash
make
./WalletGUI    # or WalletGUI.exe on Windows
```

On Windows with a custom SFML path: `make SFML_DIR=C:/SFML`.

---

## Font and Run

- The GUI uses **Arial**. It looks for `arial.ttf` in the current directory, then `C:/Windows/Fonts/arial.ttf` on Windows. Copy `arial.ttf` into the folder where you run the executable if needed.
- Run the executable from the directory that contains (or should contain) `wallet_data.dat` and, if needed, `arial.ttf`.

---

## Project Layout

| File                | Role |
|---------------------|------|
| `WalletGUI.cpp`     | Main entry point, SFML UI |
| `WalletSystem.cpp/h` | Core wallet logic, users, transactions, file I/O |
| `User.cpp/h`        | User account and auth |
| `Transaction.cpp/h` | Transaction model |
| `Utils.h`           | Validation and formatting |
| `HashUtils.h`       | Password hashing |

---

## License

Use and modify as you like.
