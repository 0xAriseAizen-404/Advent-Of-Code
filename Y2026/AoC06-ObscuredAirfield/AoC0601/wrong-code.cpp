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
    // Now that we have built an Adjacent Mapping for the numbers or lamps anything it is
    // Now, what the kind of algorithm we use to find that middle cell or lamp is
    // The idea goes like this
    // We need to use BFS from one of the corner, Be with me for a minute, you will understand hahaha
    // So, first task we need to find four corners, i.e, the numbers which have only two edges (Corners = 2 edges, Borders = 3 edges, Inside = 4 edges)
    // We will start BFS from one corner, remember BFS is a level-order search, So what we are doing here is, we will search the level-order of the grid like 45deg rotated grid way
    // 1 2 3 4 5
    // 6 7 8 9 10
    // 11 12 13 14 15
    // 16 17 18 19 20
    // 21 22 23 24 25
    // 
    // So here, how we search is,
    // 1
    // 6 2
    // 11 7 3
    // 16 12 8 4
    // 21 17 13 9 5
    // 22 18 14 10
    // 23 19 15
    // 24 20
    // 25
    //
    // This is how we gonna search in BFS at each level
    // we have a bonus
    // we might have to search only the half
    // see at first loop, we will have 1 size queue, next 2 size queue, next 3 size queue, like this right
    // If they are asking a EXACTLY the middle, then it must be a OddxOdd Grid, that means we can only find a middle value in the odd level size values right
    // So while traversing, we only consider the Odd Sized level in queue, and we only pick the middle values of that level and save then in a container
    // we don't have to search all the level, because we have a pattern, 1, 2, 3, 4, 5, 4, 3, 2, 1 sizes we are getting
    // so we will consider 1 3 5 sizedd level, and then we also save a varaible which is like Prev_Level_Size, now here it is 5 and then once we check the next 3-odd-sized level, the size is decreased that means, the answer we are search for is in the previous 5 sized level, guess what we already saved it right, just return middles_container.back(); That's it
    
    // Now, edge cases
    // What if the grid size is Odd x Another Odd, meaning not a square, then our algorithm will break, but rest assured, they menitoned "large, square grid of lights", so our algorithm works fine
    // Now, We really have to build an Adjacent Map obviously, that's O(N x N) space and processing also
    // We really have to traverse the grid, either BFS or DFS or any great saying algorithm, thats its own TC
    // SC, we are using BFS right, at most it will store only O(odd) sized level (The level where our answer lies)
    // Remember we won't know what that Odd x Odd value is, I mean what that grid size is.
    // Storing the middle values, O(odd / 4), we only store half middle values and only the odd sized level values

    // Now Let's Start Cooking
    int start_node = -1;
    for (const auto& [key, nodes]: grid) {
        if (size(nodes) == 2) {
            start_node = key;
            break;
        }
    }
    if (start_node == -1) {
        cout << "No valid corner found" << endl;
        return 1;
    }
    vector<int> middles_contianer;
    unordered_set<int> visited;
    int prev_sz = 0;
    queue<int> que;
    que.push(start_node);
    visited.insert(start_node);
    while(!que.empty()) {
        int sz = size(que);
        if (prev_sz > sz) break;
        prev_sz = sz;
        rep(nd, 0, sz) {
            int node = que.front(); que.pop();
            if ((sz&1) && (sz/2 == nd)) middles_contianer.pb(node);
            for (int edge: grid[node]) {
                if (!visited.count(edge)) {
                    visited.insert(edge);
                    que.push(edge);
                }
            }
        }
    }
    if (middles_contianer.empty()) {
        cout << "No middle node found" << endl;
        return 1;
    }
    cout << middles_contianer.back() << endl;
    return 0;
}

// The Queue Level order is not guaranted
we might get
// 21 17 13 9 5
// or
// 17 21 9 13 5
// or
// any other order, based on the order of the edges that were inserted into the Grid Adjacent Mapping
// so the middle is not guaranted in this algorithm, but the algo was good. tbh.