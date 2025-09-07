# 📊 Finance Tracker CLI (C++17)

A lightweight **command-line personal finance tracker** built in **C++17**.  
Track your expenses, search by vendor or tags, and generate simple monthly spending reports with **JSON persistence**.

---

## ✨ Features

- ➕ **Add transactions** with:
  - Amount  
  - Vendor  
  - Tags (comma-separated)  
  - Optional description  
  - Auto-generated date  

- 🔍 **Search** transactions:
  - By vendor  
  - By tag  

- 📅 **Reports**:
  - Monthly total spend  
  - Breakdown by tags  

- 💾 **Persistent storage** in `storage.json`

---

## 📂 Project Structure

finance-tracker/  
│
├── include/  
│ ├── Transaction.hpp  
│ └── TransactionStore.hpp  
│
├── src/  
│ ├── Transaction.cpp  
│ ├── TransactionStore.cpp  
│ └── main.cpp  
│
├── third_party/  
│  └── nlohmann/  
│    └── json.hpp  
│   
├── storage.json # created at runtime  
├── Makefile  
└── README.md  

---

## 🛠️ Build & Run

### Prerequisites
- **g++ 9+** (with C++17 support)  
- **make**  

### Build
```bash
make
```

## Run
```
./finance-traker

```

## Example Usage
```
Personal Finance Tracker CLI
Commands:
  add <amount> <vendor> <tags comma-separated> [description]
  search vendor <name>
  search tag <tag>
  report <year> <month>
  exit

> add 250 Amazon shopping,online Laptop bag
Transaction added.

> add 100 Starbucks coffee
Transaction added.

> search vendor Amazon
ID: 1 | Date: 2025-09-06 | Amount: 250 | Vendor: Amazon | Tags: shopping,online | Desc: Laptop bag

> report 2025 9
Total spend 2025-9: 350
  shopping: 250
  online: 250
  coffee: 100
```

## 📦 Dependencies
-  C++17 standard library
- nlohmann/json

## Roadmap
- Pretty table style output reports
- Export to CSV/Markdown
- Unit tests
- More analytics (e.g. top vendor, year summary)

