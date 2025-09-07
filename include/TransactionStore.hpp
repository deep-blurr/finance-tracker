#pragma once
#include "Transaction.hpp"
#include <optional>
#include <string>
#include <vector>

class TransactionStore {
private:
  std::vector<Transaction> transactions;
  int nextId = 1;

public:
  int addTransaction(
      double amount, const std::string &vendor,
      const std::vector<std::string> &tags = {},
      const std::optional<std::string> &description = std::nullopt,
      std::chrono::system_clock::time_point date =
          std::chrono::system_clock::now());

  std::optional<Transaction> getById(int id) const;
  std::vector<Transaction> searchByVendor(const std::string &vendor) const;
  std::vector<Transaction> searchByTag(const std::string &tag) const;

  double monthlyTotal(int year, int month) const;
  std::vector<std::pair<std::string, double>> tagBreakdown(int year,
                                                           int month) const;

  void addLoadedTransaction(Transaction &&t);
  const std::vector<Transaction> &getAll() const { return transactions; }
};
