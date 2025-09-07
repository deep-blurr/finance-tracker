#pragma once

#include <string>
#include <vector>
#include <chrono>
#include <optional>

struct Transaction {
    int id;
    std::chrono::system_clock::time_point date;
    double amount;
    std::string vendor;
    std::vector<std::string> tags;
    std::optional<std::string> description;

    Transaction(
        int id_,
        std::chrono::system_clock::time_point date_,
        double amount_,
        std::string vendor_,
        std::vector<std::string> tags_ = {},
        std::optional<std::string> description_ = std::nullopt);

    std::string formattedDate() const;
    std::string toString() const;
    bool hasTag(const std::string& tag) const;

    bool operator<(const Transaction& other) const;
    bool operator==(const Transaction& other) const;
    void print() const;
};