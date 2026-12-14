#pragma GCC optimize("O3,unroll-loops")
#include<bits/stdc++.h>
#include <unordered_map>
#include <chrono>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;

typedef long long ll;
typedef long double ld;


#define pb push_back
#define all(x) x.begin(), x.end()
#define endl '\n'
#define YES cout<<"YES"<<endl
#define NO cout<<"NO"<<endl
#define Yes cout<<"Yes"<<endl
#define No cout<<"No"<<endl

 
// #define isSet(x, i) ((x>>i)&1)
// #define setbit(x, i) (x | (1LL<<i))
// #define resetbit(x, i) (x & (~(1LL << i)))
// #define toggleBit(x, i) ((x) ^ (1LL << (i)))
// #define clz(x) __builtin_clzll(x)
#define ctz(x) __builtin_ctzll(x)
#define csb(x) __builtin_popcountll(x)
// #define msb(x) (ll)((x) ? (63 - __builtin_clzll((ll)(x))) : -1)
// #define lsb(x) (ll)((x) ? (__builtin_ctzll((ll)(x))) : -1)
typedef long long ll;
typedef vector<ll> vll;
typedef vector<int> vi;
typedef vector<vector<ll>> vvll;
typedef vector<vector<int>> vvi;
/*======================
       ordered set for finding kth element in O(logn)
       usage :: find_by_order(pos),,, return the ref to pos'th element(0 based) in the set
               s.order_of_key(x);;; it returns the pos of x(0 based)-> number of elements smaller than x
=======================*/
// using namespace __gnu_pbds;

// typedef tree<
// int,
// null_type,
// less<int>,
// rb_tree_tag,
// tree_order_statistics_node_update> ordered_set;

/*======================
        CONSTANTS
=======================*/

const ll MOD = 1000000007;
// const ld PI = acos(-1.0L);
// const ld EPS = 1e-12;

// const int MAXN = 2e5 + 5;
// const int MAXSIEVE = 1e6 + 5;

// /*======================
//         FAST HASH
// // =======================*/

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }

    template <typename T1, typename T2>
    size_t operator()(const pair<T1,T2>& p) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();

        return splitmix64(hash<T1>()(p.first)) ^
               splitmix64(hash<T2>()(p.second) + FIXED_RANDOM);
    }

    size_t operator()(const vector<ll>& v) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();

        uint64_t h = v.size();
        for(auto &x : v)
            h ^= splitmix64(x + FIXED_RANDOM);

        return h;
    }
    size_t operator()(const string &s) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(hash<string>()(s) + FIXED_RANDOM);
    }
};

template <class K,class V>
using umap = unordered_map<K,V,custom_hash>;

/*======================
    MODULAR ARITHMETIC
=======================*/

// ll binexp(ll a,ll b){
//     // if(a==0 || b==0) return 1;
//     ll res = 1;
//     a %= MOD;
//     while(b){
//         if(b&1) res = (res*a)%MOD;
//         a = (a*a)%MOD;
//         b >>= 1;
//     }
//     return res;
// }

// ll modinv(ll a){
//     return binexp(a,MOD-2);
// }

/*======================
    COMBINATORICS
=======================*/

// ll fact[MAXN];
// ll invfact[MAXN];
// // vector<ll> primes;

// void build_factorial(){
//     fact[0] = 1;
//     for(int i=1;i<MAXN;i++)
//         fact[i] = (fact[i-1]*i)%MOD;
//     invfact[MAXN-1] = modinv(fact[MAXN-1]);
//     for(int i=MAXN-2;i>=0;i--)
//         invfact[i] = (invfact[i+1]*(i+1))%MOD;
// }

// ll ncr(ll n,ll r){
//     if(r<0 || r>n) return 0;
//     return fact[n]*invfact[r]%MOD*invfact[n-r]%MOD;
// }

// /*======================
//     NUMBER THEORY
// =======================*/

ll gcd_ll(ll a,ll b){
    if(b==0) return a;
    return gcd_ll(b,a%b);
}

// ll lcm_ll(ll a,ll b){
//     return (a/gcd_ll(a,b))*b;
// }

// ll lcm(ll a, ll b, ll m){
//     if(a==0 || b==0) return m+1;

//     ll g = gcd_ll(a,b);
//     ll res = a/g;

//     if(res > m/b) return m+1;

//     return res*b;
// }

ll lcmwithoutmod(ll a,ll b){
    if(a==0) return b;
    if(b==0) return a;
    
    ll g = gcd_ll(a,b);
    ll res = a/g;
    
    return res*b;
}

// /*======================
//     SIEVE + FACTORS
// =======================*/


const int N = 1e6 + 5;

vector<int> spf(N);

void build_spf() {
    for (int i = 1; i < N; i++) spf[i] = i;

    for (int i = 2; i * i < N; i++) {
        if (spf[i] == i) {
            for (int j = i * i; j < N; j += i) {
                if (spf[j] == j)
                    spf[j] = i;
            }
        }
    }
}

vll getFactors(ll p)
{
    vll factors;

    while(p>1)
    {
        ll x=spf[p];
        factors.pb(x);

        while(p%x==0)
            p/=x;
    }

    return factors;
}



// /*======================
//         INPUT
// =======================*/

void get_vector0based(vector<ll>& v){
    for(ll i=0;i<v.size();i++)
        cin>>v[i];
}

void get_vector1based(vector<ll>& v){
    for(ll i=1;i<v.size();i++)
        cin>>v[i];
}


// /*======================
//     random hash
// =======================*/
// // mersenne twister engine, generates a 64-bit random number
mt19937_64 rng(
    chrono::steady_clock::now().time_since_epoch().count());






int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ll t;
  cin >> t;

  for(ll tt=1;tt<=t;tt++){
      cout << "Case " << tt << ": ";
     
  }


    return 0;
}
