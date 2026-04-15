#pragma GCC optimize("O2")
// #pragma GCC optimize("O1","O2","O3","Ofast","unroll-loops")
// #pragma GCC target("sse","sse2","sse3","sse4.1","sse4.2","avx","avx2","fma")

#include <iostream>
#include <algorithm> // for sort, mainly
#include <vector>
#include <map>
#include <set>
#include <cmath>
#include <array>
#include <string>
#include <cstdio>
#include <iterator>
#include <unordered_set>
#include <cstdint> // for int64_t, int32_t, etc
#include <queue>
#include <stack>
#include <deque>
#include <numeric> // gcd, lcm
#include <fstream>
#include <bitset> // for bitset
#include <iomanip>
#include <cassert> // for set with custom ordering
#include <type_traits> // for set with custom ordering
#include <utility> // for swap, forward, etc
#include <functional>
#include <chrono>
using namespace std;
using namespace chrono;

template<typename A, typename B> ostream& operator<<(ostream& os, const pair<A, B>& p) { return os << '(' << p.first << ", " << p.second << ')'; }
template<typename T_container, typename T = typename enable_if<!is_same<T_container, string>::value, typename T_container::value_type>::type> ostream& operator<<(ostream& os, const T_container& v) { os << '{'; string sep; for (const T& x : v) os << sep << x, sep = ", "; return os << '}'; }
void dbg_out() { cout << endl; }
template<typename Head, typename... Tail> void dbg_out(Head H, Tail... T) { cout << ' ' << H; dbg_out(T...); }
#ifdef LOCAL
#define dbg(...) cout << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)
#else
#define dbg(...)
#endif

/*

notes:

int64_t
stoi(string s) -> string to int
to_string() -> int (or else) to string

vector declaration:
vector<ll> v(n, 0)
vector<vector<ll>> v(n, vector<ll>(n, 0));

{if statement} ? {truth value} : {false value}

#ifdef LOCAL
	freopen("in.txt","r",stdin);
	freopen("out.txt","w",stdout);
#endif

std::lcm(ll a, ll b), std::gcd(int a, int b)

cout << fixed << setprecision(n);

set with custom ordering
set<ll, decltype(&cmp)> qu(cmp);

*/

typedef int8_t smol;
typedef int64_t ll;

smol mx;
vector<smol> bst;
double cnt;
double nfact;

smol mex(set<smol> s)
{

	s.erase(0);
	smol c = 1;
	for (const auto& x : s)
	{
		if (x == c)
		{
			c++;
		}
		else
		{
			return c;
		}
	}

	return c;
}

void fill(smol n, vector<smol>& steps, vector<vector<smol>>& h)
{
	for (const auto& step : steps)
	{

		smol row = step / n;
		smol col = step % n;

		set<smol> get;

		for (ll i = 0; i < n; i++)
		{
			get.insert({ h[row][i] });
			get.insert({ h[i][col] });
		}

		h[row][col] = mex(get);

		if (h[row][col] > mx)
		{
			mx = h[row][col];
			bst = steps;
		}
	}
}

void check(ll lim, smol n, vector<smol>& curr, vector<bool>& used)
{
	cerr << "\ncurrent=" << cnt  /* << "		percent=" << cnt / nfact */ << "		mx=" << +mx;
	cnt++;

	ll limc = lim;
	for (ll i = 0; i < n * n; i++)
	{
		if (used[i] == false)
		{
			curr[limc] = i;
			limc++;
		}
	}

	vector<vector<smol>> h(n, vector<smol>(n, 0));
	fill(n, curr, h);
}

void rec(smol k, smol klim, smol n, vector<smol>& curr, vector<bool>& used)
{
	
	if (k == klim)
	{
		check(klim, n, curr, used);
		return;
	}

	for (ll i = 0; i < n * n; i++)
	{
		if (used[i])
		{
			continue;
		}

		curr[k] = i;
		used[i] = true;
		rec(k + 1, klim, n, curr, used);
		used[i] = false;
	}

}

void solve()
{

	auto start = high_resolution_clock::now();

	smol n = 4;

	cnt = 1;
	nfact = 1;

	vector<smol> v;
	for (ll i = 0; i < n * n; i++)
	{
		v.push_back(i);
		nfact *= (i + 1);
	}

	mx = 0;
	
	ll lim = n+1;
	vector<smol> curr(n * n, 0);
	vector<bool> used(n * n, false);
	rec(0, lim, n, curr, used);

	/*

	double curr = 1;

	// pure permutations
	
	do
	{	
		cerr << "\ncurrent=" << curr << "		percent=" << curr / nfact << "		mx=" << +mx;
		curr++;

		vector<vector<smol>> h(n, vector<smol>(n, 0));

		fill(n, v, h, mx, bst);

		
		cerr << "\nv=";
		for (ll i = 0; i < n * n; i++)
		{
			cerr << +v[i] << " ";
		}
		cerr << "\nh=\n";
		for (ll i = 0; i < n; i++)
		{
			for (ll j = 0; j < n; j++)
			{
				cerr << +h[i][j] << " ";
			}
			cerr << "\n";
		}
		

	} while (next_permutation(v.begin(), v.end()));
	*/

	auto end = high_resolution_clock::now();

	cout << "\n\n\nDURATIION (seconds) =" << duration_cast<seconds>(end - start).count() << "\n";
	cout << "\nFINAL ANSWER=" << +mx;
	cout << "\n\n";
	cout << "\nAchieved through steps= ";
	for (const auto& x : bst)
	{
		cout << +x << " ";
	}
	vector<vector<smol>> h(n, vector<smol>(n, 0));
	fill(n, bst, h);
	cerr << "\nGrid=\n";
	for (ll i = 0; i < n; i++)
	{
		for (ll j = 0; j < n; j++)
		{
			cerr << +h[i][j] << " ";
		}
		cerr << "\n";
	}

}

int main()
{
	std::ios_base::sync_with_stdio(false);
	//cin.tie(nullptr);
	//cout.tie(nullptr);

	solve();

	return 0;
}
