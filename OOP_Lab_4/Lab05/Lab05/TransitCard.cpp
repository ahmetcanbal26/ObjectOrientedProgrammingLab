/*
 * Nesne Tabanli Programlama I Lab. - Lab05-B icin hazir verilen temel sinif.
 * Bu dosyayi DEGISTIRMEYINIZ.
 */
#include "TransitCard.h"

TransitCard::TransitCard() : owner("Bilinmiyor"), balance(0.0) {}

TransitCard::TransitCard(const std::string& owner, double balance)
    : owner(owner), balance(balance > 0.0 ? balance : 0.0) {
}

std::string TransitCard::getOwner() const { return owner; }

double TransitCard::getBalance() const { return balance; }

void TransitCard::setOwner(const std::string& newOwner) { owner = newOwner; }

bool TransitCard::load(double amount) {
    if (amount <= 0.0) {
        return false;
    }
    balance += amount;
    return true;
}

bool TransitCard::pay(double amount) {
    if (amount <= 0.0 || amount > balance) {
        return false;
    }
    balance -= amount;
    return true;
}

bool TransitCard::share(TransitCard& other, double amount) {
    if (&other == this || !pay(amount)) {
        return false;
    }
    other.load(amount);
    return true;
}