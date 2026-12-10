#include "BonusCard.h"

BonusCard::BonusCard()
    : TransitCard(), bonusRate(0.0)
{
}

BonusCard::BonusCard(const std::string& owner, double balance, double bonusRate)
    : TransitCard(owner, balance)
{
    if (bonusRate < 0.0)
        this->bonusRate = 0.0;
    else
        this->bonusRate = bonusRate;
}

double BonusCard::getBonusRate() const
{
    return bonusRate;
}

bool BonusCard::setBonusRate(double newRate)
{
    if (newRate < 0.0)
        return false;

    bonusRate = newRate;
    return true;
}

bool BonusCard::addBonus()
{
    double bonus = getBalance() * bonusRate / 100.0;

    if (bonus <= 0.0)
        return false;

    return load(bonus);
}