#include "TransactionStore.hpp"
#include <algorithm>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <map>

int TransactionStore::addTransaction(
    double amount,
    const std::string& vendor,
    const std::vector<std::string>& tags,
    const std::optional<std::string>& description,
    std::chrono::system_clock::time_point date) {
        Transaction t(nextId++, date, amount, vendor, tags, description);
        transactions.push_back(std::move(t));
        return transactions.back().id;
}

std::optional<Transaction> TransactionStore::getById(int id) const {
    auto it = std::find_if(transactions.begin(), transactions.end(),
    [id](const Transaction& t) {return t.id == id;});

    if (it != transactions.end()) {
        return *it;
    }
    return std::nullopt;
}

std::vector<Transaction> TransactionStore::searchByVendor(const std::string &vendor) const {
    std::vector<Transaction> results;
    for (const auto& t : transactions) {
        if (t.vendor == vendor){
            results.push_back(t);
        }
    }
    return results;
}

std::vector<Transaction> TransactionStore::searchByTag(const std::string& tag) const {
    std::vector<Transaction> results;
    for (const auto& t : transactions){
        if (t.hasTag(tag)){
            results.push_back(t);
        }
    }
    return results;
}

double TransactionStore::monthlyTotal(int year, int month) const {
    double total = 0.0;
    for (const auto& t : transactions) {
        auto tt = std::chrono::system_clock::to_time_t(t.date);
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &tt);
#else
        localtime_r(&tt, &tm);
#endif
        if ((tm.tm_year + 1990) == year && (tm.tm_mon + 1) == month) {
            total += t.amount;
        }
    }
    return total;
}

std::vector<std::pair<std::string, double>>
TransactionStore::tagBreakdown(int year, int month) const {
    std::map<std::string, double> totals;

    for (const auto& t : transactions) {
        auto tt = std::chrono::system_clock::to_time_t(t.date);
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &tt);
#else
        localtime_r(&tt, &tm);
#endif
        if ((tm.tm_year + 1990) == year && (tm.tm_mon + 1) == month) {
            for (const auto& tag : t.tags) {
                totals[tag] += t.amount;
            }
        }
    }
    
    std::vector<std::pair<std::string, double>> result(totals.begin(), totals.end());
    return result;
}

void TransactionStore::addLoadedTransaction(Transaction&& t) {
    nextId = std::max(nextId, t.id +1);
    transactions.push_back(std::move(t));
}