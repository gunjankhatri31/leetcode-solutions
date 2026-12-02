class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        const long long CAP = 2000000001LL; // any value above 2*10^9 acts as "infinity"
        long long A = a, B = b, C = c;

        long long ab  = lcmCapped(A, B, CAP);
        long long ac  = lcmCapped(A, C, CAP);
        long long bc  = lcmCapped(B, C, CAP);
        long long abc = lcmCapped(ab, C, CAP);

        long long lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            long long cnt = mid / A + mid / B + mid / C
                          - mid / ab - mid / ac - mid / bc
                          + mid / abc;
            if (cnt >= n) hi = mid;
            else          lo = mid + 1;
        }
        return (int)lo;
    }

private:
    long long gcd(long long x, long long y) {
        while (y) {
            long long t = x % y;
            x = y;
            y = t;
        }
        return x;
    }

    // Returns lcm(x, y), or cap if the true lcm exceeds cap.
    long long lcmCapped(long long x, long long y, long long cap) {
        long long l = x / gcd(x, y);
        if (l > cap / y) return cap;
        return l * y;
    }
};