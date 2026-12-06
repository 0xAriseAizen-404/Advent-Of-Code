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
    string line;
    if (!file.is_open()) {
        cout << "unable to open the file" << endl;
        return 1;
    }
    unordered_map<int, vector<int>> grid;
    int max_node = 0;
    auto parse_id = [](const string& token, int& value) {
        try {
            size_t pos = 0;
            value = stoll(token, &pos);
            while (pos < size(token) && isspace((unsigned char)token[pos])) pos++;
            return pos == size(token);
        }
        catch (...) {
            return false;
        }
    };

    while (getline(file, line)) {
        if (line.empty()) continue;
        int idx = line.find('-');
        if (idx == string::npos) continue;
        string part1 = line.substr(0, idx);
        string part2 = line.substr(idx + 1);
        int one;
        if (!parse_id(part1, one)) continue;
        grid[one];
        stringstream ss(part2);
        string word;
        while (getline(ss, word, ',')) {
            int two;
            if (!parse_id(word, two)) continue;
            if (one == two) continue;
            grid[two];
            // Avoid duplicate undirected edges
            if (find(all(grid[one]), two) == grid[one].end()) {
                grid[one].pb(two);
                grid[two].pb(one);
            }
            max_node = max({max_node, one, two});
        }
        max_node = max(max_node, one);
    }
    file.close();

    
    // Find a corner
    int start_node = -1;
    for (auto& [node, edges] : grid) {
        if (size(edges) == 2) {
            start_node = node;
            break;
        }
    }
    if (start_node == -1) {
        cout << "No corner found" << endl;
        return 1;
    }

    // BFS helper: returns distances from a starting node
    auto bfs = [&](int source) {
        unordered_map<int, int> dist;
        queue<int> que;
        que.push(source);
        dist[source] = 0;
        while (!que.empty()) {
            int node = que.front(); que.pop();
            for (int edge : grid[node]) {
                if (!dist.count(edge)) { // Not Visited Node
                    dist[edge] = dist[node] + 1;
                    que.push(edge);
                }
            }
        }
        return dist;
    };

    auto dist1 = bfs(1);
    auto dist2 = bfs(2);
    auto dist3 = bfs(3);

    using ll = long long;
    struct Point { ll x, y; };
    auto findPoint = [&](Point A, Point B, Point C, ll dA, ll dB, ll dC) {
        vector<Point> p = {A, B, C};
        vector<ll> dist = {dA, dB, dC};
        vector<ll> U, V;
        for (int i = 0; i < 3; i++) {
            ll u = p[i].x + p[i].y;
            ll v = p[i].x - p[i].y;
            U.push_back(u + dist[i]);
            U.push_back(u - dist[i]);
            V.push_back(v + dist[i]);
            V.push_back(v - dist[i]);
        }
        set<pair<ll, ll>> candidates;
        for (ll u : U) {
            for (ll v : V) {
                bool valid = true;
                for (int i = 0; i < 3; i++) {
                    ll Ui = p[i].x + p[i].y;
                    ll Vi = p[i].x - p[i].y;
                    if (max(abs(u - Ui), abs(v - Vi)) != dist[i]) {
                        valid = false;
                        break;
                    }
                }
                if (!valid) continue;
                if ((u + v) % 2 != 0 || (u - v) % 2 != 0) continue;
                ll x = (u + v) / 2;
                ll y = (u - v) / 2;
                candidates.insert({x, y});
            }
        }
        vector<Point> ans;
        for (auto [x, y] : candidates) {
            ans.push_back({x, y});
        }
        return ans;
    };

    // Point A(11, 20);
    // Point B(10, 22);
    // Point C(12, 20);
    // int id = 7;

    Point A = {47, 30};
    Point B = {29, 59};
    Point C = {56, 35};
    int id = 2026;

    // int n = sqrtl(size(grid));
    ll dA = dist1.at(id), dB = dist2.at(id), dC = dist3.at(id);
    auto answer = findPoint(A, B, C, dA, dB, dC);
    // vector<Point> ok;
    // for (auto& p : answer) if (p.x >= 0 && p.x < n && p.y >= 0 && p.y < n) ok.pb(p);
    // if (size(ok) != 1) cerr << "ambiguous or none: " << size(ok) << endl;
    // for (auto& p : ok) cout << p.x << " " << p.y << endl;
    for (auto& p : answer) cout << p.x << " " << p.y << endl;

    return 0;
}
