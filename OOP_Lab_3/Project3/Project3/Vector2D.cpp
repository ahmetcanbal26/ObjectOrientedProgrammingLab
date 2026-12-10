/*
  3. Gorev:
  Vector2D sinifinda operator biri tekli (Vector2D operator-() const), digeri ikili
  (Vector2D operator-(const Vector2D& other) const) olmak uzere iki farkli sekilde
  asiri yuklenmistir. Derleyici; gönderilen parametre sayisina ve parametre tipine gore karar verir:
  - "-b" ifadesinde tek bir islenen (b) oldugu icin parametresiz tekli uye operator
  (Vector2D operator-() const) cagrilir.
  - "b - c" ifadesinde b ve c olmak uzere iki islenen oldugu icin ikili uye operator
  (Vector2D operator-(const Vector2D& other) const) cagrilir.
 
 * 4. Gorev:
  "2 * v" ifadesinde sol islenen int (2), sag islenen ise Vector2D (v) turundedir.
  C++'ta ikili bir operator uye fonksiyon olarak tanimlandiginda, ifadenin solundaki
  nesnenin ait oldugu sinifin uyesi gibi cagirilir (sol tarafin sinif turu olmasi lazimdir).
  Sol tarafta int bulundugu icin derleyici bunu 2.operator*(v) seklinde uye cagriye
  ceviremez ve int temel tipine uye fonksiyon ekleyemez. Bu nedenle sol isleneni int,
  sag isleneni const Vector2D& alan serbest/friend operator*(int k, const Vector2D& v)
  fonksiyonu kullanilir.
 */

#include "Vector2D.h"

using namespace std;

Vector2D::Vector2D() : x(0), y(0) {}

Vector2D::Vector2D(int x, int y) : x(x), y(y) {}

int Vector2D::getX() const {
	return x;
}

int Vector2D::getY() const {
	return y;
}

Vector2D Vector2D::operator+(const Vector2D& other) const {
	return Vector2D(x + other.x, y + other.y);
}

Vector2D Vector2D::operator-(const Vector2D& other) const {
	return Vector2D(x - other.x, y - other.y);
}

Vector2D Vector2D::operator-() const {
	return Vector2D(-x, -y);
}

int Vector2D::operator*(const Vector2D& other) const {
	return x * other.x + y * other.y;
}

bool Vector2D::operator==(const Vector2D& other) const {
	return (x == other.x) && (y == other.y);
}

Vector2D& Vector2D::operator+=(const Vector2D& other) {
	x += other.x;
	y += other.y;
	return *this;
}

Vector2D Vector2D::operator*(int k) const {
	return Vector2D(x * k, y * k);
}

Vector2D operator*(int k, const Vector2D& v) {
	return Vector2D(v.x * k, v.y * k);
}

ostream& operator<<(ostream& os, const Vector2D& v) {
	os << "(" << v.x << ", " << v.y << ")";
	return os;
}