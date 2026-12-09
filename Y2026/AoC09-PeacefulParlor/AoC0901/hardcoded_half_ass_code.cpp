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
    ifstream file("sample.txt");
    // ifstream file("input.txt");
    if (!file.is_open()) {
        cout << "unable to open the file" << endl;
        return 1;
    }
    vector<string> board;
    string line;
    while (getline(file, line)) board.push_back(line);

    int row_n = size(board);
    int col_n = size(board[0]);

    auto get_trace = [](int top, int left, int right, int bottom) {
      if (top & !left & !right & bottom) return '|';
      if (!top & left & right & !bottom) return '-';
      if (!top & !left & right & bottom) return 'F';
      if (!top & left & !right & bottom) return '7';
      if (top & !left & right & !bottom) return 'L';
      if (top & left & !right & !bottom) return 'J';
      return '.';
    };

    auto solve = [](vector<string>& board, int row, int col, auto get_trace) {
      int top = 0, left = 0, right = 0, bottom = 0;

      int tr = row - 1;
      int tc = col;
      if (0 <= tr && tr < size(board)) {
        if (board[tr][tc] == '#') top = 0;
        else if (board[tr][tc] == '.') top = 1;
        else if (board[tr][tc] == '|') top = 1;
        else if (board[tr][tc] == '-') top = 0;
        else if (board[tr][tc] == 'F') top = 1;
        else if (board[tr][tc] == '7') top = 1;
        else if (board[tr][tc] == 'L') top = 0;
        else if (board[tr][tc] == 'J') top = 0;
      } else top = 0;

      int lr = row;
      int lc = col - 1;
      if (0 <= lc && lc < size(board[0])) {
        if (board[lr][lc] == '#') left = 0;
        else if (board[lr][lc] == '.') left = 1;
        else if (board[lr][lc] == '|') left = 0;
        else if (board[lr][lc] == '-') left = 1;
        else if (board[lr][lc] == 'F') left = 1;
        else if (board[lr][lc] == '7') left = 0;
        else if (board[lr][lc] == 'L') left = 1;
        else if (board[lr][lc] == 'J') left = 0;
        else left = 0;
      }

      int rr = row;
      int rc = col + 1;
      if (0 <= rc && rc < size(board[0])) {
        if (board[rr][rc] == '#') right = 0;
        else if (board[rr][rc] == '.') right = 1;
        else if (board[rr][rc] == '|') right = 0;
        else if (board[rr][rc] == '-') right = 1;
        else if (board[rr][rc] == 'F') right = 0;
        else if (board[rr][rc] == '7') right = 1;
        else if (board[rr][rc] == 'L') right = 0;
        else if (board[rr][rc] == 'J') right = 1;
        else right = 0;
      }

      int br = row + 1;
      int bc = col;
      if (0 <= br && br < size(board)) {
        if (board[br][bc] == '#') bottom = 0;
        else if (board[br][bc] == '.') bottom = 1;
        else if (board[br][bc] == '|') bottom = 1;
        else if (board[br][bc] == '-') bottom = 0;
        else if (board[br][bc] == 'F') bottom = 0;
        else if (board[br][bc] == '7') bottom = 0;
        else if (board[br][bc] == 'L') bottom = 1;
        else if (board[br][bc] == 'J') bottom = 1;
        else bottom = 0;
      }

      auto helper = [](vector<string>& board, int &var1, int &var2, int &var3, int r1, int c1, int r2, int c2, int r3, int c3) {
        if (board[r1][c1] == '.' && board[r2][c2] == '.' && board[r3][c3] == '.') {
            var1 = 0; var2 = 0; var3 = 0;
        } else if (board[r1][c1] == '.' && board[r2][c2] == '.') {
            var1 = 0; var2 = 0;
        } else if (board[r1][c1] == '.' && board[r3][c3] == '.') {
            var1 = 0; var3 = 0;
        } else if (board[r2][c2] == '.' && board[r3][c3] == '.') {
            var2 = 0; var3 = 0;
        } else {
            if (board[r1][c1] == '.') var1 = 0;
            else if (board[r2][c2] == '.') var2 = 0;
            else var3 = 0;
        }
        // return true;
      };

      if (top & left & right & bottom) board[row][col] = '.'; // just a pass like statement
      else if (top & left & right) {
        helper(board, top, left, right, tr, tc, lr, lc, rr, rc);
      } else if (top & left & bottom) {
        helper(board, top, left, bottom, tr, tc, lr, lc, br, bc);
      } else if (top & right & bottom) {
        helper(board, top, right, bottom, tr, tc, rr, rc, br, bc);
      } else if (left & right & bottom) {
        helper(board, left, right, bottom, lr, lc, rr, rc, br, bc);
      }

      char ch = get_trace(top, left, right, bottom);
      if (ch == '.') return false;
      board[row][col] = ch;
      return true;
    };

    // Quickly modifying the corners
    board[0][0] = 'F';
    board[0][col_n - 1] = '7';
    board[row_n - 1][0] = 'L';
    board[row_n - 1][col_n - 1] = 'J';
    
    while (true) {
        bool changed = false;
        for (int r = 0; r < row_n; r++) {
            for (int c = 0; c < col_n; c++) {
                if (board[r][c] == '.' && solve(board, r, c, get_trace)) { changed = true; continue; }
            }
        }
        if (!changed) break;
    }

    for (const auto& line: board) cout << line << endl;
    return 0;
}