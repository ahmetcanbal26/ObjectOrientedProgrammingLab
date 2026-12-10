#ifndef BONUSCARD_H
#define BONUSCARD_H

#include "TransitCard.h"
#include <string>

class BonusCard : public TransitCard
{
private:
    double bonusRate;

public:
    BonusCard();
    BonusCard(const std::string& owner, double balance, double bonusRate);

    double getBonusRate() const;
    bool setBonusRate(double newRate);
    bool addBonus();
};

#endif