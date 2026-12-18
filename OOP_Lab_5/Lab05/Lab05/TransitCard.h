/*
 * Nesne Tabanli Programlama I Lab. - Lab05-B icin hazir verilen temel sinif.
 * Bu dosyayi DEGISTIRMEYINIZ.
 */
#ifndef TRANSITCARD_H
#define TRANSITCARD_H

#include <string>

class TransitCard {
public:
    TransitCard();
    TransitCard(const std::string& owner, double balance);

    std::string getOwner() const;
    double getBalance() const;
    void setOwner(const std::string& owner);

    bool load(double amount);
    bool pay(double amount);
    bool share(TransitCard& other, double amount);

private:
    std::string owner;
    double balance;
};

#endif