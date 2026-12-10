#include "TouristCard.h"

TouristCard::TouristCard()
    : TransitCard(), extraFee(0.0), rideCount(0)
{
}

TouristCard::TouristCard(const std::string& owner, double balance, double extraFee)
    : TransitCard(owner, balance), rideCount(0)
{
    if (extraFee < 0.0)
        this->extraFee = 0.0;
    else
        this->extraFee = extraFee;
}

double TouristCard::getExtraFee() const
{
    return extraFee;
}

int TouristCard::getRideCount() const
{
    return rideCount;
}

bool TouristCard::pay(double amount)
{
    if (amount <= 0.0)
        return false;

    double totalAmount = amount + extraFee;

    if (totalAmount > getBalance())
        return false;

    if (TransitCard::pay(totalAmount))
    {
        rideCount++;
        return true;
    }

    return false;
}