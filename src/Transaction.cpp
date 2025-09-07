#include "Transaction.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <algorithm>

Transaction::Transaction(
    int id_,
    std::chrono::system_clock::time_point date_,
    double amount_,
    std::string vendor_,
    std::vector<std::string> tags_,
    std::optional<std::string> description_)
    : id(id_),
      date(date_),
      amount(amount_),
      vendor(std::move(vendor_)),
      tags(std::move(tags_)),
      description(std::move(description_)) {}


std::string Transaction::formattedDate() const {
    auto tt = std::chrono::system_clock::to_time_t(date);

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &tt);
#else
    localtime_r(&tt, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}

std::string Transaction::toString() const {
    std::ostringstream oss;
    oss << "ID: " << id
        << " | Date: " << formattedDate()
        << " | Amount: " << std::fixed << std::setprecision(2) << amount
        << " | Vendor: " << vendor;

    if (!tags.empty()) {
        oss << " | Tags: ";
        for (size_t i = 0; i < tags.size(); ++i) {
            oss << tags[i];
            if (i + 1 < tags.size()) oss << ",";
        }
    }

    if (description) {
        oss << " | Desc: " << *description;
    }

    return oss.str();
}

bool Transaction::hasTag(const std::string& tag) const {
    return std::find(tags.begin(), tags.end(), tag) != tags.end();
}

bool Transaction::operator<(const Transaction& other) const {
    return date < other.date;
}

bool Transaction::operator==(const Transaction& other) const {
    return id == other.id;
}

void Transaction::print() const {
    auto tt = std::chrono::system_clock::to_time_t(date);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &tt);
#else
    localtime_r(&tt, &tm);
#endif

    std::cout << "ID: " << id
              << " | Date: " << std::put_time(&tm, "%Y-%m-%d")
              << " | Amount: " << amount
              << " | Vendor: " << vendor;

    if (!tags.empty()) {
        std::cout << " | Tags: ";
        for (size_t i = 0; i < tags.size(); ++i) {
            std::cout << tags[i];
            if (i + 1 < tags.size()) std::cout << ",";
        }
    }

    if (description) {
        std::cout << " | Desc: " << *description;
    }

    std::cout << "\n";
}

