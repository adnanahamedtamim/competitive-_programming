
struct Fraction {
    ll num, den;

    Fraction(ll n = 0, ll d = 1) {
        num = n;
        den = d;
        simplify();
    }

    void simplify() {
        if (den < 0) {
            num = -num;
            den = -den;
        }

        ll g = gcd(abs(num), abs(den));
        num /= g;
        den /= g;
    }

    Fraction operator+(const Fraction &other) const {
        return Fraction(
            num * other.den + other.num * den,
            den * other.den
        );
    }

    Fraction operator-(const Fraction &other) const {
        return Fraction(
            num * other.den - other.num * den,
            den * other.den
        );
    }

    Fraction operator*(const Fraction &other) const {
        return Fraction(
            num * other.num,
            den * other.den
        );
    }

    Fraction operator/(const Fraction &other) const {
        return Fraction(
            num * other.den,
            den * other.num
        );
    }
};

