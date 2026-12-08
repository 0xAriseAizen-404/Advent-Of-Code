#include <bits/stdc++.h>
//#include <atcoder/all>

#pragma GCC optimize "trapv"

using namespace std;
//using namespace atcoder;

#define int long long int
#define double long double

#define vi vector<int>
#define mii map<int, int>
#define pii pair<int, int>
#define v_pii vector<pii>

#define ff first
#define ss second
#define pf push_front
#define pb push_back
#define ppf pop_front()
#define ppb pop_back()
#define in insert
#define lb lower_bound
#define ub upper_bound
#define fr front()
#define bk back()
#define make make_pair
#define size(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define repp(i, a, b, c) for (int i = (a); i < (b); i += (c))
#define bckk(i, a, b, c) for (int i = (a) - 1; i >= (b); i -= (c))
#define rep(i, a, b) repp(i, a, b, 1)
#define bck(i, a, b) bckk(i, a, b, 1)
#define mx(x) *max_element(all(x))
#define mn(x) *min_element(all(x))
#define summ(x) accumulate(all(x), 0LL)
#define mem(x, y) memset(x, y, sizeof(x))
#define count_1(x) __builtin_popcountll(x)
#define lmb(x) __lg(x)
#define rmb(x) (int)log2((x) & -(x))
#define srt(x) is_sorted(all(x))
#define endl '\n'
#define rtn exit(0)

void __print(int x) {cerr << x;}
void __print(double x) {cerr << x;}
void __print(char x) {cerr << '\'' << x << '\'';}
void __print(bool x) {cerr << (x ? "true" : "false");}
void _print() {cerr << "]\n";}

template <typename T1, typename T2> void __print(const pair<T1, T2> &x) {cerr << '{'; __print(x.ff); cerr << ','; __print(x.ss); cerr << '}';}
template <typename T> void __print(const T &x) {int f = 0; cerr << '{'; for (auto &i: x) cerr << (f++ ? "," : ""), __print(i); cerr << '}';}
template <typename T1, typename... T2> void _print(T1 t, T2... v) {__print(t); if (sizeof...(v)) cerr << ", "; _print(v...);}

#ifndef coderdhanraj
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
#else
#define debug(x...)
#endif

const double pi = acos(-1.0);
const double eps = 1e-9;
const int inf = 2e18;
const int INF = 9e18;
const int maxn = 2e5 + 10;
const int maxx = 2e6 + 10;
const int mod = 1e9 + 7;
const int mod2 = 998244353LL;

int testcase;
int iseq(double x, double y) {return abs(x - y) < eps;}
bool isSquare(int x) {int y = sqrtl(x); return x == y * y;}
bool ispow2(int x) {return (x ? !(x & (x - 1)) : 0);}
int ceils(int x, int y) {return (x >= 0 ? (x + y - 1) / y : x / y);}
int gcd(int x, int y) {return (x ? gcd(y % x, x) : y);}
int lcm(int x, int y) {return x / gcd(x, y) * y;}

int power(int x, int y, int m = INF) {
    int res = 1;
    x %= m;
    while (y > 0) {
        if (y & 1) res = (res * x) % m;
        y >>= 1;
        x = (x * x) % m;
    }
    return res;
}

bool isPrime(int n) {
    if (n < 2) return false;
    if (n <= 3) return true;
    if (!(n % 2) || !(n % 3)) return false;
    for (int i = 5; i * i <= n; i += 6)
        if (!(n % i) || !(n % (i + 2))) return false;
    return true;
}

void IOS() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    cout.precision(20);
    cout.setf(ios::fixed);
}

int32_t main() {
    IOS();
    // ifstream file("sample.txt");
    ifstream file("input.txt");
    if (!file.is_open()) { cout << "unable to open the file" << endl; return 1; }
    string line;
    getline(file, line); string seed = line.substr(line.find(":") + 2);
    getline(file, line); long long pass_start = stoll(line.substr(line.find(":") + 2));
    getline(file, line); long long pass_len = stoll(line.substr(line.find(":") + 2));
    file.close();

    // Here pass_start is One-Based, that's why we are converting it Zero-Based to make it convenient for our algorithm.
    pass_start += 100000000000000LL;
    pass_start -= 1;

    // S = abcde
    // L = 5

    // L(1) = L + 1
    // L(2) = L + 1 + 2
    // L(3) = L + 1 + 2 + 3
    // L(N) = L(N-1) + N
    // L(N) = L + N(N+1)/2

    // S(1) = abcde + a
    // S(2) = abcdea + cb
    // S(3) = abcdeacb + edc
    // S(N) = S(N-1) + append_reverse(S(N-1)[N-1...2N-2]) indices
    // let's say we have 1th indices, then starting from Nth index, with N elements, what would be the last element index, it would be 2*N-1 ex. 6, 7, 8, 9, 10, 11 -> 6 ... 2*6-1
    // Now, we are having 0th index, so N-1 index to 2*N-1 - 1 => N-1 ... 2N-2

    // The Ideas goes like this, suppose we have to find Kth index character.
    // We need to find the Length of string which it lies, like
    // L(N-1) | K | L(N)
    // K might be in the N characters, which were append_reversed to L(N-1)
    // we need to find that character in that function of a_r L(N-1) string
    // let's say the offset of K is L(N) - 1 - K. that means this offset index is the character that is taken from S(N-1).
    // S(N-1)[org_K] -> which being reversed and appended to S(N-1) to become S(N)
    // to get the org_K, we need Kth offset from the end index of S(N) which is L(N) - 1 - K.
    // So the org_K will be like org_K = N - 1 + Offset => S[org_K] = S[N - 1 + Offset] = S[N - 2 + L(N) - K]
    // Once we get this org_K index, we can then repeat the function again, now we go fro S(N-2)...S(N-3)... till we go to S itself, then we get the org_K in 'S' which is the character we are looking for in S(N) Kth index


    long long L = seed.length();
    auto _Len = [&](long long N) { return L + N * (N + 1) / 2; };   // L(N)

    // auto getChar = [](auto self, string seed, long long step, long long len, long long k) -> char {
    //     if (k < seed.length()) return seed[k];
    //     while (len <= k) { step += 1; len = len + step; }
        
    //     long long prev_len = len - step;
    //     if (prev_len <= k) {
    //         long long offset = len - 1 - k;
    //         k = step - 1 + offset; // or k = step - 2 - k + len;
    //     }
    //     return self(self, seed, step - 1, prev_len, k);
    // };

    auto getChar = [&](long long k) -> char {
        while (L <= k) {
            // smallest N with L(N) > k, i.e. L(N-1) <= k < L(N)
            long long lo = 1, hi = 2000000000LL;
            while (lo < hi) {
                long long mid = lo + (hi - lo) / 2;
                if (k < _Len(mid)) hi = mid; else lo = mid + 1;
            }
            long long N = lo;
            long long cur_len = _Len(N);
            long long offset = cur_len - 1 - k;
            k = N - 1 + offset; // org_K // or k = N - 2 + _L(N) - k
        }
        return seed[k];
    };

    for (long long k = pass_start; k < pass_start + pass_len; k++) cout << getChar(k);
    cout << endl;
    return 0;
}



