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
    // unordered_map<string, vector<vector<string>>> unknown;

    auto search_word = [&](string sentence, string word) {
        return sentence.find(word) != string::npos;
    };

    // Claude
    struct From { string p, r; int dx, dy; };
    struct Betw { string m, a, b; };
    vector<From> froms;
    vector<Betw> betws;
    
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
                froms.pb({point, from, stoll(num1), stoll(num2)}); // Claude
                // if (known.count(from)) { // We already have it
                //     known[point];
                //     known[point].first = stoll(num1) + known[from].first;
                //     known[point].second = stoll(num2) + known[from].second; 

                // } else { // We don't have it
                //     unknown[point].pb({from, num1, num2});
                //     num1 = to_string(-1 * stoll(num1));
                //     num2 = to_string(-1 * stoll(num2));
                //     unknown[from].pb({point, num1, num2});
                // }
            } else { // "between" candidate
                int word_cnt = 0;
                string point, point1, point2;
                while (ss >> word) {
                    word_cnt += 1;
                    if (word_cnt == 1) point = word;
                    if (word_cnt == 4) point1 = word;
                    if (word_cnt == 6) point2 = word;
                }
                betws.pb({point, point1, point2}); // Claude
                // if (known.count(point1) && known.count(point2)) { // Both Points are known
                //     known[point];
                //     known[point].first = (known[point1].first + known[point2].first) / 2;
                //     known[point].second = (known[point1].second + known[point2].second) / 2;
                // } else { // Or We might know one of them or not any of them
                //     unknown[point].pb({point1, point2});
                // }
            }
        }
    };
    int total_lines = 0;
    while (getline(file, line)) {
         // Advent of Code
         total_lines += 1;
         process_input_line(line);
    }
    cerr << "lines=" << total_lines << " known=" << size(known) << endl;
    //  << " unknown=" << size(unknown) << endl;
    file.close();

    // for (auto &[key, value] : known) std::cout << key << "=" << "{" << value.first << "," << value.second << "}" << endl;
    // cout << "------------------------" << endl;
    // for (auto &[key, vec] : unknown) {
    //     for (auto value: vec) {
    //         if (size(value) == 3) std::cout << key << "=" << "{" << value[0] << "," << value[1] << "," << value[2] << "}" << endl;
    //         else std::cout << key << "=" << "{" << value[0] << "," << value[1] << "}" << endl;
    //     }
    // }


    // // RKBB -> "from" X -> "from" -RKBB -> ... Cycle is there. That's why visited
    // unordered_set<string> visited;
    // auto find_point = [&](auto self, string word, pair<int, int>& out) -> bool {
    //     auto k = known.find(word);
    //     if (k != known.end()) { out = k->second; return true; }
        
    //     if (!visited.insert(word).second) return false; // already explored, so cut the cycle
    //     auto it = unknown.find(word);
    //     if (it == unknown.end()) return false;
    //     for (const auto& vec: it->second) {
    //         // Case 1: "Between"
    //         if (size(vec) == 2) {
    //             pair<int, int> p1, p2;
    //             if (self(self, vec[0], p1) && self(self, vec[1], p2)) {
    //                 out = {(p1.first + p2.first) / 2, (p1.second + p2.second) / 2};
    //                 known[word] = out;                     // cache the result
    //                 return true;
    //             }
    //         }
    //         // Case 2: "From"
    //         if (size(vec) == 3) {
    //             pair<int, int> p;
    //             if (self(self, vec[0], p)) {
    //                 out = {p.first + stoll(vec[1]), p.second + stoll(vec[2])};
    //                 known[word] = out;
    //                 return true;
    //             }
    //         }
    //     }
    //     return false;
    // };
    // pair<int, int> answer;
    // if (!find_point(find_point, "X", answer)) {
    //     cerr << "X can't be resolved" << endl;
    //     return 1;
    // }
    // std::cout << answer.first << "," << answer.second << endl;

    // Claude
    bool changed = true;
    while (changed) {
        changed = false;
        auto learn = [&](const string& n, int x, int y) {
            auto it = known.find(n);
            if (it == known.end()) { known[n] = {x, y}; changed = true; }
            else if (it->second != make_pair(x, y)) cerr << "CONFLICT at " << n << endl;
        };
        for (auto& f : froms) {
            if (known.count(f.r)) { auto q = known[f.r]; learn(f.p, q.first + f.dx, q.second + f.dy); }
            if (known.count(f.p)) { auto q = known[f.p]; learn(f.r, q.first - f.dx, q.second - f.dy); }
        }
        for (auto& b : betws) {
            // I knew this formula, but i think why complicate it, we will only reverse engineer "From", hoping they won't give X which leads to reverse engineer "Between". It was just assumption that's why I wrote the above commented code, but anyway's we have to do it for Between also, claude gave it.
            bool m = known.count(b.m), a = known.count(b.a), c = known.count(b.b);
            if (a && c) { auto p = known[b.a], q = known[b.b]; learn(b.m, (p.first + q.first) / 2, (p.second + q.second) / 2); }
            if (m && a) { auto s = known[b.m], p = known[b.a]; learn(b.b, 2 * s.first - p.first, 2 * s.second - p.second); }
            if (m && c) { auto s = known[b.m], q = known[b.b]; learn(b.a, 2 * s.first - q.first, 2 * s.second - q.second); }
        }
    }
    if (!known.count("X")) { cerr << "X still unknown, known=" << size(known) << endl; return 1; }
    cout << known["X"].first << "," << known["X"].second << endl;

    return 0;
}