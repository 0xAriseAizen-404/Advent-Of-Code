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
    std::cout.tie(nullptr);
    std::cout.precision(20);
    std::cout.setf(ios::fixed);
}

int32_t main() {
    IOS();

    // ifstream file("sample.txt");
    ifstream file("input.txt");
    string line;
    if (!file.is_open()) {
        std::cout << "unable to open the file" << endl;
        return 1;
    }

    unordered_map<string, pair<int, int>> known;
    unordered_map<string, vector<string>> unknown;

    auto search_word = [&](string sentence, string word) {
        return sentence.find(word) != string::npos;
    };
    
    auto process_input_line = [&](string line) {
        stringstream ss(line);
        string word;
        if (search_word(line, "at")) { // Found a Known Point i.e, "at"
            int word_cnt = 0;
            string point;
            while (ss >> word) {
                word_cnt += 1;
                if (word_cnt == 1) { known[word]; point = word; }
                if (word_cnt == 4) {
                    int comma_idx = word.find(",");
                    known[point].first = stoll(word.substr(0, comma_idx));
                    known[point].second = stoll(word.substr(comma_idx + 1));
                }
            }
        } else { // Found a Unknown Point i.e, "from" or "between"
            if (search_word(line, "from")) { // "from candidate"
                int word_cnt = 0;
                string point, from;
                string num1, num2;
                while (ss >> word) {
                    word_cnt += 1;
                    if (word_cnt == 1) point = word;
                    if (word_cnt == 3) {
                        int comma_idx = word.find(",");
                        num1 = word.substr(0, comma_idx);
                        num2 = word.substr(comma_idx + 1);
                    }
                    if (word_cnt == 5) from = word;
                }
                if (known.count(from)) { // We already have it
                    known[point];
                    known[point].first = stoll(num1) + known[from].first;
                    known[point].second = stoll(num2) + known[from].second; 

                } else { // We don't have it
                    unknown[point] = {from, num1, num2};
                }
            } else { // "between" candidate
                int word_cnt = 0;
                string point, point1, point2;
                while (ss >> word) {
                    word_cnt += 1;
                    if (word_cnt == 1) point = word;
                    if (word_cnt == 4) point1 = word;
                    if (word_cnt == 6) point2 = word;
                }
                if (known.count(point1) && known.count(point2)) { // Both Points are known
                    known[point];
                    known[point].first = (known[point1].first + known[point2].first) / 2;
                    known[point].second = (known[point1].second + known[point2].second) / 2;
                } else { // Or We might know one of them or not any of them
                    unknown[point] = {point1, point2};
                }
            }
        }
    };
    while (getline(file, line)) {
         // Advent of Code
         process_input_line(line);
    }
    file.close();

    auto find_point = [&](auto self, string word) -> pair<int, int> {
        if (known.count(word)) return known[word];
        // Case 1: "Between"
        auto it = unknown.find(word);
        if (it == unknown.end()) return {0, 0};
        auto vec = it->second;
        if (size(vec) == 2) {
            auto point1 = self(self, vec[0]);
            auto point2 = self(self, vec[1]);
            return {(point1.first + point2.first) / 2, (point1.second + point2.second) / 2};
        }
        // Case 2: "From"
        if (size(vec) == 3) {
            auto point = self(self, vec[0]);
            int num1 = stoll(vec[1]);
            int num2 = stoll(vec[2]);
            return {(point.first + num1), (point.second + num2)};
        }
        return {-1, -1};
    };
    auto answer = find_point(find_point, "SHOVEL");
    std::cout << answer.first << "," << answer.second << endl;
    return 0;
}