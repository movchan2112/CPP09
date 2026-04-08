#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange {
public:
    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);
    ~BitcoinExchange();

    void loadDatabase(const std::string& filename);
    void evaluate(const std::string& filename) const;

private:
    std::map<std::string, double> _db;

    static bool isValidDate(const std::string& date);
    void        findDate(const std::string& date, double value) const;
};

#endif
