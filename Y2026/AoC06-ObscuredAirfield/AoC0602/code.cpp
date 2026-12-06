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

    // after building `grid` and finding start_node (degree-2 corner), with bfs lambda as before
    auto d1 = bfs(start_node);
    int D = 0; for (auto& [k, v] : d1) D = max(D, v);
    int h = D / 2;
    int c2 = -1;
    for (auto& [k, nb] : grid) if (size(nb) == 2 && d1.at(k) == h) { c2 = k; break; }
    auto d2 = bfs(c2);

    auto intr = [&](int v) -> pair<int,int> {
        int a = d1.at(v), b = d2.at(v);
        int j = (a - b + h) / 2;
        return {a - j, j};
    };

    int ids[3] = {1, 2, 3};
    int tx[3]  = {47, 29, 56}, ty[3] = {30, 59, 35};

    rep(sw, 0, 2) {
        for (int sx : {-1, 1}) {
            for (int sy : {-1, 1}) {
                auto f = [&](int v) -> pair<int,int> {
                    auto [i, j] = intr(v);
                    if (sw) swap(i, j);
                    return {sx * i, sy * j};
                };
                auto [fx, fy] = f(ids[0]);
                int ox = tx[0] - fx, oy = ty[0] - fy;
                bool ok = true;
                rep(k, 1, 3) {
                    auto [px, py] = f(ids[k]);
                    if (px + ox != tx[k] || py + oy != ty[k]) ok = false;
                }
                if (ok) {
                    auto [px, py] = f(2026);
                    cout << px + ox << "," << py + oy << endl;
                    return 0;
                }
            }
        }
    }
    cout << "no orientation fits" << endl;

    return 0;
}

/*
`intr` and `f` do two jobs: the first gives every node a coordinate in the grid's own frame, and the second maps that frame onto the target frame (the one the beacons are given in).

## `intr(v)`: node → its own (i, j) in the grid

The grid has no coordinates, only edges. We invent a frame:

- `start_node` is a corner, call it (0, 0).
- `c2` is an adjacent corner at distance `h = n-1`, so it is (0, h).

In a grid graph, BFS distance is Manhattan distance, so for a node at (i, j):

```
d1 = i + j            (distance from (0,0))
d2 = i + (h - j)      (distance from (0,h))
```

Subtract: `d1 - d2 = 2j - h`, so

```
j = (d1 - d2 + h) / 2
i = d1 - j
```

That is exactly what `intr` does: it reads `d1` and `d2` from the two BFS runs and returns `{i, j}`. After this, every node has a position, but in an arbitrary orientation: which corner you picked as the start and which neighbour as `c2` was arbitrary.

## `f(v)`: intrinsic (i, j) → one candidate orientation

The true placement differs from the intrinsic frame by one of the 8 symmetries of a square (4 rotations × optionally a mirror) plus a translation. `f` applies the rotation/flip part:

```cpp
auto [i, j] = intr(v);
if (sw) swap(i, j);          // transpose: swaps the axes
return {sx * i, sy * j};     // optionally negate each axis
```

The loop `sw ∈ {0,1}`, `sx ∈ {±1}`, `sy ∈ {±1}` gives 2·2·2 = 8 combinations, which is exactly the 8 symmetries (swap + two sign flips generates all rotations and reflections).

## How they combine in the loop

For each of the 8 candidate orientations:

1. Compute `f(1)`, the beacon 1 position under this orientation.
2. Choose the translation `(ox, oy)` so beacon 1 lands exactly on `(47, 30)`.
3. Check that beacons 2 and 3 also land on `(29,59)` and `(56,35)` with that same translation.

Only the correct orientation passes all three. Then `f(2026)` plus the offset is the answer.

Why you need 3 beacons and not 1 or 2: one beacon only fixes translation. Two beacons can be consistent with more than one orientation (a mirror image can land on both). The third breaks the tie, since the 8 orientations differ, and a non-collinear third point separates them.
*/