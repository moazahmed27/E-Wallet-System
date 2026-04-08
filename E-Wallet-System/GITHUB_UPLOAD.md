# Uploading this project to GitHub (using GitHub website)

Follow these steps to put the E-Wallet System on GitHub using the web interface.

---

## 1. Create a new repository on GitHub

1. Go to **https://github.com** and sign in.
2. Click the **+** icon (top right) → **New repository**.
3. **Repository name:** e.g. `E-Wallet-System` (or any name you like).
4. **Description:** paste this short description:
   ```text
   Desktop digital wallet with SFML GUI. Register, login, send/request money, transaction history; admin user management and system stats. C++17, Makefile.
   ```
5. Choose **Public**.
6. **Do not** check "Add a README", "Add .gitignore", or "Choose a license" (you already have these in your project).
7. Click **Create repository**.

---

## 2. Push your local project to GitHub

GitHub will show you commands. Use these from your project folder (where `README.md` and `Makefile` are).

**If this folder is not a Git repo yet:**

```bash
cd "d:\My Projects For GitHub\E-Wallet-System-main"
git init
git add .
git commit -m "Initial commit: E-Wallet System with SFML GUI"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPO_NAME.git
git push -u origin main
```

Replace `YOUR_USERNAME` with your GitHub username and `YOUR_REPO_NAME` with the repository name you chose (e.g. `E-Wallet-System`).

**If it is already a Git repo:**

```bash
cd "d:\My Projects For GitHub\E-Wallet-System-main"
git add .
git commit -m "Initial commit: E-Wallet System with SFML GUI"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPO_NAME.git
git push -u origin main
```

Use the same replacements for `YOUR_USERNAME` and `YOUR_REPO_NAME`.

---

## 3. Optional: set description on GitHub

After the first push, on the repo page you can click the **⚙️** next to "About" and set:

- **Description:**  
  `Desktop digital wallet with SFML GUI. Register, login, send/request money, transaction history; admin user management and system stats. C++17, Makefile.`

- **Topics (tags):** e.g. `cpp`, `sfml`, `wallet`, `gui`

---

## Notes

- The included `.gitignore` prevents build folders (e.g. `out/`, `build/`), Visual Studio files (`.vs/`), and `wallet_data.dat` from being committed.
- If you use **GitHub Desktop** or **VS Code Git**, you can create the repo on the website as above, then add the remote and push from the app instead of the command line.
