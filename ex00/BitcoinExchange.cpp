#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <cstdlib>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : _db(other._db) {}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
    if (this != &other)
        _db = other._db;
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

bool BitcoinExchange::isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }
    int month = (date[5] - '0') * 10 + (date[6] - '0');
    int day   = (date[8] - '0') * 10 + (date[9] - '0');
    if (month < 1 || month > 12) return false;
    if (day   < 1 || day   > 31) return false;
    return true;
}

void BitcoinExchange::loadDatabase(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("Error: could not open database file.");
    std::string line;
    std::getline(file, line); // skip header
    while (std::getline(file, line)) {
        size_t comma = line.find(',');
        if (comma == std::string::npos) continue;
        std::string priceStr = line.substr(comma + 1);
        char* end;
        double price = std::strtod(priceStr.c_str(), &end);
        if (end == priceStr.c_str()) continue;
        _db[line.substr(0, comma)] = price;
    }
}

void BitcoinExchange::findDate(const std::string& date, double value) const {
    std::map<std::string, double>::const_iterator it = _db.lower_bound(date);
    if (it == _db.end() || it->first != date) {
        if (it == _db.begin()) {
            std::cerr << "Error: no data for this date." << std::endl;
            return;
        }
        --it;
    }
    std::cout << date << " => " << value << " = " << value * it->second << std::endl;
}

void BitcoinExchange::evaluate(const std::string& filename) const {
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("Error: could not open file.");
    std::string line;
    std::getline(file, line); // skip header
    while (std::getline(file, line)) {
        size_t sep = line.find('|');
        if (sep == std::string::npos) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::string date = line.substr(0, sep);
        while (!date.empty() && date[date.size() - 1] == ' ')
            date.erase(date.size() - 1);
        if (!isValidDate(date)) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::string valueStr = line.substr(sep + 1);
        size_t start = valueStr.find_first_not_of(' ');
        if (start == std::string::npos) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        valueStr = valueStr.substr(start);
        char* endptr;
        double quantity = std::strtod(valueStr.c_str(), &endptr);
        if (endptr == valueStr.c_str() || *endptr != '\0') {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (quantity < 0) {
            std::cerr << "Error: not a positive number." << std::endl;
            continue;
        }
        if (quantity > 1000) {
            std::cerr << "Error: too large a number." << std::endl;
            continue;
        }
        findDate(date, quantity);
    }
}
