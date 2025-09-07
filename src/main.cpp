#include "TransactionStore.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

void saveToJson(const TransactionStore& store, const std::string& filename) {
    json j;
    j["transactions"] = json::array();
    for (const auto& t : store.getAll()) {
        json jt;
        jt["id"]  = t.id;
        jt["amount"] = t.amount;
        jt["vendor"] = t.vendor;
        jt["tags"] = t.tags;
        jt["description"] = t.description.value_or("");
        jt["date"] = std::chrono::duration_cast<std::chrono::seconds>(
            t.date.time_since_epoch()).count();
        j["transactions"].push_back(jt);
    }
    std::ofstream out(filename);
    out << j.dump(2);   
}

TransactionStore loadFromJson(const std::string& filename) {
    TransactionStore store;
    std::ifstream in(filename);
    if (!in) return store;

    json j;
    in >> j;

    if (!j.contains("transactions")) return store;

    for (const auto& jt : j["transactions"]) {
        int id = jt["id"];
        double amount = jt["amount"];
        std::string vendor = jt["vendor"];
        std::vector<std::string> tags = jt["tags"].get<std::vector<std::string>>();
        std::string desc = jt["description"];
        auto date = std::chrono::system_clock::time_point(
            std::chrono::seconds(jt["date"].get<long long>()));
        
        Transaction t(id, date, amount, vendor, tags, desc.empty() ? std::nullopt : std::make_optional(desc));
        store.addLoadedTransaction(std::move(t));
    }

    return store;
}

void printHelp() {
    std::cout << "Commands:\n"
              << "  add <amount> <vendor> <tags comma-separated> [description]\n"
              << "  search vendor <name>\n"
              << "  search tag <tag>\n"
              << "  report <year> <month>\n"
              << "  exit\n";
}

int main() {
    const std::string filename = "storage.json";
    TransactionStore store = loadFromJson(filename);

    std::cout << "Personal FInance Trancker CLI\n";
    printHelp();

    std::string line;
    while(true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if (cmd == "add") {
            double amount; std::string vendor, tagsStr;
            iss >> amount >> vendor >> tagsStr;
            std::vector<std::string> tags;
            std::istringstream tagsStream(tagsStr);
            std::string tag;
            while(std::getline(tagsStream, tag, ',')) tags.push_back(tag);
            
            std::string desc;
            std::getline(iss, desc);
            if (!desc.empty() && desc[0] == ' ') desc.erase(0,1);

            store.addTransaction(amount, vendor, tags, desc.empty() ? std::nullopt : std::make_optional(desc));
            std::cout << "Transaction added.\n";
        }
        else if (cmd == "search") {
            std::string type, value;
            iss >> type >> value;
            if (type == "vendor") {
                auto results = store.searchByVendor(value);
                for (const auto& t :results) t.print();
            } else if (type == "tag") {
                auto results = store.searchByTag(value);
                for (const auto& t : results) t.print();
            } else {
                std::cout << "Unknown search type.\n";
            }
        }
        else if (cmd == "report") {
            int year , month;
            iss >> year >> month;
            double total = store.monthlyTotal(year, month);
            std::cout << "Total spend " << year << "-" << month << ": " << total << "\n";

            auto breakdown = store.tagBreakdown(year, month);
            for (const auto& [tag, sum] : breakdown) {
                std::cout << " " << tag << ": " << sum << "\n";
            }
        }
        else if (cmd == "help") {
            printHelp();
        }
        else if (cmd == "exit") {
            break;
        }
        else {
            std::cout << "Unknown command. Type 'help' for options.\n";
        }
    }

    saveToJson(store, filename);
    return 0;
}