/* Önemli notlar :
*
*header(.h) ve.cpp dosyaları oluşturmanız gerekmektedir.
* TransitCard.h ve TransitCard.cpp hazır verilmiştir; bu dosyaları değiştirmeyiniz.
* main.cpp dosyası içinde bir değişiklik yapılmayacaktır(föyde belirtilen durum hariç).
* Oluşturduğunuz dosyaları(main.cpp, .h.cpp).zip formatında yüklemeniz yeterlidir.
*/

/*
 * Nesne Tabanli Programlama I Lab. - Lab05-B : BonusCard / TouristCard testleri
 *
 * Bu dosyayi DEGISTIRMEYINIZ. Yalnizca foyde istenen yorumlari
 * dosyanin sonuna ekleyiniz.
 */

#include <iostream>
#include <iomanip>
#include <string>

#include "BonusCard.h"
#include "TouristCard.h"

 // =====================================================================
 //   TEST FONKSIYONLARI
 // =====================================================================

    bool assertEqualBool(bool actual, bool expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << (expected ? "true" : "false")
        << " but got " << (actual ? "true" : "false") << "\n";
    return false;
}

bool assertEqualString(const std::string& actual, const std::string& expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected \"" << expected << "\" but got \"" << actual << "\"\n";
    return false;
}

bool assertEqualInt(int actual, int expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << expected << " but got " << actual << "\n";
    return false;
}

bool assertNear(double actual, double expected, double eps, const char* name, int testNo) {
    double diff = actual - expected;
    if (diff < 0) {
        diff = -diff; // mutlak deger
    }
    if (diff <= eps) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << expected << " but got " << actual << "\n";
    return false;
}

// =====================================================================
//   YARDIMCI FONKSIYONLAR
// =====================================================================

// Kurucunun bonus oranina deger verip vermedigini cogu derleyicide yakalamak icin
// iki kez cagrilir; ikinci cagrida yeni nesne genellikle ayni bellek alaninda olusur.
// Kurucu deger vermezse onceki cagridan kalan 77 (ya da anlamsiz bir sayi) gorunur.
double newDefaultBonusRate() {
    BonusCard card;
    double rate = card.getBonusRate();
    card.setBonusRate(77.0);
    return rate;
}

// Kurucunun yolculuk sayisina deger verip vermedigini yakalamak icin iki kez
// cagrilir (yukaridaki fonksiyonla ayni yontem). Kurucu deger vermezse onceki
// cagridan kalan 3 (ya da anlamsiz bir sayi) gorunur.
int newRideCount() {
    TouristCard card;
    int count = card.getRideCount();
    card.load(10.0);
    card.pay(1.0);
    card.pay(1.0);
    card.pay(1.0);
    return count;
}

// Taban sinif turunden (const TransitCard&) parametre alir.
std::string ownerOf(const TransitCard& card) {
    return card.getOwner();
}

// =====================================================================
//   TESTLER
// =====================================================================

int main() {
    std::cout << std::fixed << std::setprecision(2);
    int t = 1;      // test numarasi
    int passed = 0; // gecen test sayisi
    const double EPS = 1e-6;

    std::cout << "--- BonusCard: kurucular ---\n";
    BonusCard b0;                               // varsayilan kurucu
    BonusCard b("Zeynep Ak", 200.0, 10.0);      // parametreli kurucu
    BonusCard bn("Mert Can", -50.0, -2.0);      // negatif bakiye ve oran
    passed += assertEqualString(b0.getOwner(), "Bilinmiyor", "b0.getOwner()", t++);
    passed += assertNear(b0.getBalance(), 0.0, EPS, "b0.getBalance()", t++);
    passed += assertNear(b0.getBonusRate(), 0.0, EPS, "b0.getBonusRate()", t++);
    passed += assertEqualString(b.getOwner(), "Zeynep Ak", "b.getOwner() - taban sinif kurucusu cagrilmali", t++);
    passed += assertNear(b.getBalance(), 200.0, EPS, "b.getBalance()", t++);
    passed += assertNear(b.getBonusRate(), 10.0, EPS, "b.getBonusRate()", t++);
    passed += assertNear(bn.getBalance(), 0.0, EPS, "bn.getBalance() - negatif bakiye", t++);
    passed += assertNear(bn.getBonusRate(), 0.0, EPS, "bn.getBonusRate() - negatif oran", t++);
    newDefaultBonusRate();
    double rate = newDefaultBonusRate();
    passed += assertNear(rate, 0.0, EPS, "yeni BonusCard() -> oran 0", t++);

    std::cout << "\n--- BonusCard: setBonusRate ---\n";
    passed += assertEqualBool(b.setBonusRate(-1.0), false, "b.setBonusRate(-1)", t++);
    passed += assertNear(b.getBonusRate(), 10.0, EPS, "b.getBonusRate() degismemeli", t++);
    passed += assertEqualBool(b.setBonusRate(20.0), true, "b.setBonusRate(20)", t++);
    passed += assertNear(b.getBonusRate(), 20.0, EPS, "b.getBonusRate() -> 20", t++);
    passed += assertEqualBool(b.setBonusRate(0.0), true, "b.setBonusRate(0) - sifir oran gecerli", t++);
    passed += assertNear(b.getBonusRate(), 0.0, EPS, "b.getBonusRate() -> 0", t++);
    passed += assertEqualBool(b.setBonusRate(10.0), true, "b.setBonusRate(10)", t++);

    std::cout << "\n--- BonusCard: addBonus ---\n";
    passed += assertEqualBool(b.addBonus(), true, "b.addBonus()", t++);
    passed += assertNear(b.getBalance(), 220.0, EPS, "b.getBalance() -> 220", t++);
    passed += assertEqualBool(b.addBonus(), true, "b.addBonus() ikinci kez", t++);
    passed += assertNear(b.getBalance(), 242.0, EPS, "b.getBalance() -> 242", t++);
    passed += assertEqualBool(bn.addBonus(), false, "bn.addBonus() - bakiye 0", t++);
    passed += assertNear(bn.getBalance(), 0.0, EPS, "bn.getBalance() degismemeli", t++);

    std::cout << "\n--- BonusCard: miras alinan fonksiyonlar ---\n";
    passed += assertEqualBool(b.load(58.0), true, "b.load(58)", t++);
    passed += assertNear(b.getBalance(), 300.0, EPS, "b.getBalance() -> 300", t++);
    passed += assertEqualBool(b.pay(100.0), true, "b.pay(100)", t++);
    passed += assertNear(b.getBalance(), 200.0, EPS, "b.getBalance() -> 200", t++);
    b.setOwner("Zeynep Yildiz");
    passed += assertEqualString(b.getOwner(), "Zeynep Yildiz", "b.setOwner(\"Zeynep Yildiz\")", t++);

    std::cout << "\n--- TouristCard: kurucular ---\n";
    TouristCard c0;                             // varsayilan kurucu
    TouristCard c("Deniz Kara", 100.0, 1.5);    // parametreli kurucu
    TouristCard cn("Burak Ay", 40.0, -2.0);     // negatif ek ucret
    passed += assertEqualString(c0.getOwner(), "Bilinmiyor", "c0.getOwner()", t++);
    passed += assertNear(c0.getBalance(), 0.0, EPS, "c0.getBalance()", t++);
    passed += assertNear(c0.getExtraFee(), 0.0, EPS, "c0.getExtraFee()", t++);
    passed += assertEqualInt(c0.getRideCount(), 0, "c0.getRideCount()", t++);
    passed += assertEqualString(c.getOwner(), "Deniz Kara", "c.getOwner() - taban sinif kurucusu cagrilmali", t++);
    passed += assertNear(c.getBalance(), 100.0, EPS, "c.getBalance()", t++);
    passed += assertNear(c.getExtraFee(), 1.5, EPS, "c.getExtraFee()", t++);
    passed += assertEqualInt(c.getRideCount(), 0, "c.getRideCount() - baslangicta 0", t++);
    newRideCount();
    int rides = newRideCount();
    passed += assertEqualInt(rides, 0, "yeni TouristCard() -> yolculuk 0", t++);
    passed += assertNear(cn.getExtraFee(), 0.0, EPS, "cn.getExtraFee() - negatif ek ucret", t++);

    std::cout << "\n--- TouristCard: ek ucretli pay ---\n";
    passed += assertEqualBool(c.pay(10.0), true, "c.pay(10)", t++);
    passed += assertNear(c.getBalance(), 88.5, EPS, "c.getBalance() -> 88.5 (10 + 1.5 ek ucret)", t++);
    passed += assertEqualInt(c.getRideCount(), 1, "c.getRideCount() -> 1", t++);
    passed += assertEqualBool(c.pay(0.0), false, "c.pay(0)", t++);
    passed += assertEqualBool(c.pay(-4.0), false, "c.pay(-4)", t++);
    passed += assertNear(c.getBalance(), 88.5, EPS, "c.getBalance() degismemeli", t++);
    passed += assertEqualBool(c.pay(87.01), false, "c.pay(87.01) - ek ucretle birlikte yetersiz", t++);
    passed += assertNear(c.getBalance(), 88.5, EPS, "c.getBalance() degismemeli", t++);
    passed += assertEqualInt(c.getRideCount(), 1, "c.getRideCount() -> 1 (basarisiz odemeler sayilmaz)", t++);
    passed += assertEqualBool(c.pay(87.0), true, "c.pay(87) - ek ucretle birlikte bakiyenin tamami", t++);
    passed += assertNear(c.getBalance(), 0.0, EPS, "c.getBalance() -> 0", t++);
    passed += assertEqualInt(c.getRideCount(), 2, "c.getRideCount() -> 2", t++);
    passed += assertEqualBool(cn.pay(40.0), true, "cn.pay(40) - ek ucret 0", t++);
    passed += assertNear(cn.getBalance(), 0.0, EPS, "cn.getBalance() -> 0", t++);
    passed += assertEqualBool(c.load(20.0), true, "c.load(20) - miras alinan", t++);
    passed += assertNear(c.getBalance(), 20.0, EPS, "c.getBalance() -> 20", t++);

    std::cout << "\n--- Taban sinif referansi (4. gorev) ---\n";
    TouristCard k("Selim Er", 100.0, 1.5);
    TransitCard& r = k;
    passed += assertEqualBool(r.pay(10.0), true, "r.pay(10) - TransitCard& uzerinden", t++);
    passed += assertNear(k.getBalance(), 90.0, EPS, "k.getBalance() -> 90 (ek ucret kesilmez!)", t++);
    passed += assertEqualInt(k.getRideCount(), 0, "k.getRideCount() -> 0 (TransitCard& uzerinden sayilmaz!)", t++);
    passed += assertEqualBool(k.pay(10.0), true, "k.pay(10) - TouristCard uzerinden", t++);
    passed += assertNear(k.getBalance(), 78.5, EPS, "k.getBalance() -> 78.5", t++);
    passed += assertEqualInt(k.getRideCount(), 1, "k.getRideCount() -> 1", t++);
    TransitCard x("Nil Su", 0.0);
    passed += assertEqualBool(k.share(x, 10.0), true, "k.share(x, 10)", t++);
    passed += assertNear(k.getBalance(), 68.5, EPS, "k.getBalance() -> 68.5 (share'de ek ucret yok)", t++);
    passed += assertEqualInt(k.getRideCount(), 1, "k.getRideCount() -> 1 (share sayilmaz)", t++);
    passed += assertNear(x.getBalance(), 10.0, EPS, "x.getBalance() -> 10", t++);
    passed += assertEqualString(ownerOf(k), "Selim Er", "ownerOf(k) - TouristCard -> const TransitCard&", t++);
    passed += assertEqualString(ownerOf(b), "Zeynep Yildiz", "ownerOf(b) - BonusCard -> const TransitCard&", t++);

    int total = t - 1;
    std::cout << "\nSonuc: " << passed << " / " << total << " test gecti.\n";
    if (passed == total) {
        std::cout << "Tebrikler, tum testler gecti!\n";
    }
    return 0;
}
/*
3. TASK:

If we don't call the base class constructor, its default constructor
will be called automatically.

In this case, the owner will be "Bilinmiyor" and the balance will be 0.
The values given when creating a BonusCard or TouristCard object
will not be passed to the TransitCard class.

Because of this, the tests checking the owner and balance of
objects created with parameterized constructors will fail.
*/


/*
4. TASK:

When we use a TouristCard object through a TransitCard reference,
the pay() function of TransitCard is called instead of the one
defined in TouristCard. This happens because pay() is not virtual.

So, only the given payment amount is deducted from the balance.
The extra fee is not charged and rideCount does not increase.

The same thing happens with share(). Since share() is a function
of TransitCard and pay() is not virtual, it calls TransitCard's
pay() function. That's why no extra fee is charged and the ride
count stays the same.
*/