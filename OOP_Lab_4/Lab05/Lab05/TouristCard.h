#ifndef TOURISTCARD_H
#define TOURISTCARD_H

#include "TransitCard.h"
#include <string>

class TouristCard : public TransitCard
{
private:
    double extraFee;
    int rideCount;

public:
    TouristCard();
    TouristCard(const std::string& owner, double balance, double extraFee);

    double getExtraFee() const;
    int getRideCount() const;

    bool pay(double amount);
};

#endif