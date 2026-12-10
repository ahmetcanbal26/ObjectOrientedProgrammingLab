/*
 * Nesne Tabanli Programlama I Lab. - Lab04-B : Vector2D testleri
 *
 * Bu dosyayi DEGISTIRMEYINIZ. Yalnizca 4. gorevi (operator*) tamamladiginizda
 * asagidaki CARPMA_TESTLERI degerini 1 yapiniz.
 */

#include <iostream>
#include <sstream>
#include <string>

#include "Vector2D.h"

#define CARPMA_TESTLERI 1

 // =====================================================================
 //   TEST FONKSIYONLARI
 // =====================================================================

bool assertEqualInt(int actual, int expected, const char* name, int testNo) {
    if (actual == expected) {
        std::cout << "Passed Test " << testNo << " (" << name << ")\n";
        return true;
    }
    std::cout << "Failed Test " << testNo << " (" << name << ") "
        << "Expected " << expected << " but got " << actual << "\n";
    return false;
}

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

// =====================================================================
//   YARDIMCI FONKSIYONLAR
// =====================================================================

// Vektoru getX/getY ile "(x, y)" bicimine cevirir (operator<< kullanmaz).
std::string coordsOf(Vector2D v) {
    std::ostringstream os;
    os << "(" << v.getX() << ", " << v.getY() << ")";
    return os.str();
}

// operator<< ile yazdirilan metni dondurur.
std::string printed(Vector2D v) {
    std::ostringstream os;
    os << v;
    return os.str();
}

// Kurucunun tum uyelere deger verip vermedigini her derleyicide yakalamak icin
// iki kez cagrilir; ikinci cagrida yeni nesne ayni bellek alaninda olusur.
// Kurucu deger vermezse onceki cagridan kalan (77, 77) (ya da anlamsiz bir deger) gorunur.
bool newDefaultIsZero() {
    Vector2D v;
    bool zero = (v.getX() == 0 && v.getY() == 0);
    Vector2D mark(77, 77);
    Vector2D none(0, 0);
    v = mark;
    v += none; // degerin bellege yazilmasini garanti eder
    return zero;
}

// =====================================================================
//   TESTLER
// =====================================================================

int main() {
    int t = 1;      // test numarasi
    int passed = 0; // gecen test sayisi

    std::cout << "--- Kurucular ---\n";
    Vector2D a; // (0, 0)
    Vector2D b(3, -4); // (3, -4)
    Vector2D c(-1, 2); // (-1, 2)
    passed += assertEqualInt(a.getX(), 0, "a.getX()", t++);
    passed += assertEqualInt(a.getY(), 0, "a.getY()", t++);
    passed += assertEqualInt(b.getX(), 3, "b.getX()", t++);
    passed += assertEqualInt(b.getY(), -4, "b.getY()", t++);

    // Kurucu tum uyelere deger vermeli (bkz. YARDIMCI FONKSIYONLAR)
    newDefaultIsZero();
    bool zero = newDefaultIsZero();
    passed += assertEqualBool(zero, true, "yeni Vector2D() -> (0, 0)", t++);

    std::cout << "\n--- operator<< ---\n";
    passed += assertEqualString(printed(a), "(0, 0)", "cout << a", t++);
    passed += assertEqualString(printed(b), "(3, -4)", "cout << b", t++);
    std::ostringstream chain;
    chain << b << " " << c;
    passed += assertEqualString(chain.str(), "(3, -4) (-1, 2)", "cout << b << \" \" << c", t++);

    std::cout << "\n--- operator+ ---\n";
    Vector2D s1 = b + c;
    passed += assertEqualString(coordsOf(s1), "(2, -2)", "b + c", t++);
    passed += assertEqualString(coordsOf(b), "(3, -4)", "b degismemeli", t++);

    std::cout << "\n--- operator- (iki islenenli) ---\n";
    Vector2D s2 = b - c;
    passed += assertEqualString(coordsOf(s2), "(4, -6)", "b - c", t++);
    Vector2D s3 = c - b;
    passed += assertEqualString(coordsOf(s3), "(-4, 6)", "c - b", t++);

    std::cout << "\n--- operator- (tek islenenli) ---\n";
    Vector2D n1 = -b;
    passed += assertEqualString(coordsOf(n1), "(-3, 4)", "-b", t++);
    Vector2D n2 = -a;
    passed += assertEqualString(coordsOf(n2), "(0, 0)", "-a", t++);
    passed += assertEqualString(coordsOf(b), "(3, -4)", "b degismemeli", t++);

    std::cout << "\n--- operator* (nokta carpim) ---\n";
    passed += assertEqualInt(b * c, -11, "b * c", t++);
    passed += assertEqualInt(b * b, 25, "b * b", t++);
    passed += assertEqualInt(a * b, 0, "a * b", t++);

    std::cout << "\n--- operator== ---\n";
    Vector2D g(3, -4);
    Vector2D h(3, 4);
    passed += assertEqualBool(b == g, true, "Vector2D(3, -4) == Vector2D(3, -4)", t++);
    passed += assertEqualBool(b == c, false, "b == c", t++);
    passed += assertEqualBool(b == h, false, "Vector2D(3, -4) == Vector2D(3, 4)", t++);

    std::cout << "\n--- operator+= ---\n";
    Vector2D x(1, 1);
    x += b;
    passed += assertEqualString(coordsOf(x), "(4, -3)", "x += b", t++);
    // += nesnenin kendisini (referans) dondurmezse ikinci ekleme x'e yansimaz
    (x += c) += c;
    passed += assertEqualString(coordsOf(x), "(2, 1)", "(x += c) += c", t++);
    passed += assertEqualString(coordsOf(c), "(-1, 2)", "c degismemeli", t++);

#if CARPMA_TESTLERI
    std::cout << "\n--- operator* (int) (4. gorev) ---\n";
    Vector2D r1 = b * 2;
    passed += assertEqualString(coordsOf(r1), "(6, -8)", "b * 2", t++);
    Vector2D r2 = 3 * c;
    passed += assertEqualString(coordsOf(r2), "(-3, 6)", "3 * c", t++);
    Vector2D r3 = b * 0;
    passed += assertEqualString(coordsOf(r3), "(0, 0)", "b * 0", t++);
    passed += assertEqualInt(b * c, -11, "b * c - nokta carpim hala calismali", t++);
    passed += assertEqualString(coordsOf(b), "(3, -4)", "b degismemeli", t++);
#endif

    int total = t - 1;
    std::cout << "\nSonuc: " << passed << " / " << total << " test gecti.\n";
    if (passed == total) {
#if CARPMA_TESTLERI
        std::cout << "Tebrikler, tum testler gecti!\n";
#else
        std::cout << "Tebrikler! 4. gorev icin CARPMA_TESTLERI degerini 1 yapiniz.\n";
#endif
    }
    return 0;
}
