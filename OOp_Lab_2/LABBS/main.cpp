
#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
using namespace std;

struct Product {
   string name;
    int stock;
    double price;
};

bool assertEqualInt(int actual, int expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ") Result: " << actual << "\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << expected << " but got " << actual << "\n";
    return false;
}

bool assertNear(double actual, double expected, double eps, const char* name, int testNo) {
    if (std::fabs(actual - expected) <= eps) {
        std::cout << "Passed Test " << testNo << " (" << name << ") Result: " << actual << "\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << expected << " but got " << actual << "\n";
    return false;
}

double stockValue(Product);
double discountedPrice(Product, double);
int remainingStock(Product, int);
int maxAffordable(Product, double);
double orderTotal(Product, int);

int main() {
    std::cout << std::fixed << std::setprecision(6);
    int t = 1;

    Product p1;
    p1.name = "Kalem";
    p1.stock = 100;
    p1.price = 7.5;

    Product p2 = {"Defter", 40, 32.0};
    Product p3 = {"Silgi", 0, 4.25};

    assertNear(stockValue(p1), 750.0, 1e-9, "stockValue(p1)", t++);
    assertNear(stockValue(p2), 1280.0, 1e-9, "stockValue(p2)", t++);
    assertNear(stockValue(p3), 0.0, 1e-9, "stockValue(p3) empty stock", t++);

    assertNear(discountedPrice(p2, 25.0), 24.0, 1e-9, "discountedPrice(p2,25)", t++);
    assertNear(discountedPrice(p1, 10.0), 6.75, 1e-9, "discountedPrice(p1,10)", t++);
    assertNear(discountedPrice(p2, 120.0), 32.0, 1e-9, "discountedPrice(p2,120) invalid rate", t++);
    assertNear(discountedPrice(p2, -5.0), 32.0, 1e-9, "discountedPrice(p2,-5) invalid rate", t++);

    assertEqualInt(remainingStock(p2, 15), 25, "remainingStock(p2,15)", t++);
    assertEqualInt(remainingStock(p1, 1), 99, "remainingStock(p1,1)", t++);
    assertEqualInt(remainingStock(p2, 55), 0, "remainingStock(p2,55) more than stock", t++);

    assertEqualInt(maxAffordable(p1, 50.0), 6, "maxAffordable(p1,50)", t++);
    assertEqualInt(maxAffordable(p2, 100.0), 3, "maxAffordable(p2,100)", t++);
    assertEqualInt(maxAffordable(p1, 1000.0), 100, "maxAffordable(p1,1000) limited by stock", t++);

    assertNear(orderTotal(p1, 4), 30.0, 1e-9, "orderTotal(p1,4)", t++);
    assertNear(orderTotal(p1, 10), 67.5, 1e-9, "orderTotal(p1,10) 10% discount", t++);
    assertNear(orderTotal(p1, 49), 330.75, 1e-9, "orderTotal(p1,49) 10% discount", t++);
    assertNear(orderTotal(p1, 50), 300.0, 1e-9, "orderTotal(p1,50) 20% discount", t++);
    assertNear(orderTotal(p2, 41), 0.0, 1e-9, "orderTotal(p2,41) more than stock", t++);

    return 0;
}

double stockValue(Product p) {
    return p.stock * p.price;
}

double discountedPrice(Product p, double percent) {
    if (percent < 0 || percent > 100) {
        return p.price;
    }

    return p.price * (1.0 - percent / 100.0);
}

int remainingStock(Product p, int sold) {
    if (sold < 0 || sold > p.stock) {
        return 0;
    }

    return p.stock - sold;
}

int maxAffordable(Product p, double budget) {
    if (budget < 0 || p.price <= 0) {
        return 0;
    }

    int quantity =int(budget / p.price);

    if (quantity > p.stock) {
        return p.stock;
    }

    return quantity;
}

double orderTotal(Product p, int quantity) {
    if (quantity <= 0 || quantity > p.stock) {
        return 0;
    }

    double total = quantity * p.price;

    if (quantity >= 50) {
        total *= 0.80;
    }
    else if (quantity >= 10) {
        total *= 0.90;
    }

    return total;
}
