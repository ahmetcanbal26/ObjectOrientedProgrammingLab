#ifndef VECTOR2D_H
#define VECTOR2D_H
#include <ostream>
using namespace std;
class Vector2D {
private:
	int x;
	int y;
public:
	Vector2D();
	Vector2D(int x, int y);
	int getX() const;
	int getY() const;
	Vector2D operator+(const Vector2D& other) const;
	Vector2D operator-(const Vector2D& other) const;
	Vector2D operator-() const;
	int operator*(const Vector2D& other) const;
	bool operator==(const Vector2D& other) const;
	Vector2D& operator+=(const Vector2D& other);

	Vector2D operator*(int k) const;
	friend Vector2D operator*(int k, const Vector2D& v);

	friend ostream& operator<<(ostream& os, const Vector2D& v);
};

#endif