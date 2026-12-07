/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2000 | CLIST: NaN */
/* Problem ID: CF 1366 D | Problem Link: https://codeforces.com/problemset/problem/1366/D  */
/* Time:  2026-07-27 01:06:05 */
// #pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
#define usi unsigned int
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define prque priority_queue 
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep0(i,l,r) for(int i=l;i<r;i++)
#define rep1(i,l,r) for(int i=l;i<=r;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(type,name) for(auto&type:name)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(auto&x:name) cout<<x<<" ";
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX LLONG_MAX/2
#define MN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

class LinearSieve{//线性质数筛-欧拉筛
private:
    int n;
    vector<bool>isprime;//判断是否是质数
    vector<int>spf;//每个数的最小质因数
    vector<int>prime;//1-n内的质数

public:
    LinearSieve(int maxn):n(maxn){//建立[1,n]内的质数表
        isprime.assign(n+1,true);
        spf.assign(n+1,0);
        build();
    }

    void build(){//欧拉筛: 每个合数只会被它的最小质因数筛掉一次,复杂度O(n)
        if(n>=0) isprime[0]=false;
        if(n>=1) isprime[1]=false;
        for(int i=2;i<=n;i++) {
            if(isprime[i]){
                spf[i]=i;
                prime.push_back(i);
            }
            for(int j=0;j<(int)prime.size();j++) {
                int p=prime[j];
                i64 product=(i64)i*p;
                if(product>n) break;
                isprime[product]=false;
                spf[product]=p;
                if(i%p==0) break;
            }
        }
    }

    bool isPrime(int x){//查询x是否为质数,要求0<=x<=n
        return isprime[x];
    }

    int queryKthPrime(int k){//查询第k个质数,k从1开始计数
        return prime[k-1];
    }

    int queryPrimeCount(){//查询[1,n]内质数的总数
        return prime.size();
    }

    int querySPF(int x){//查询x的最小质因数
        return spf[x];
    }

    vector<int> queryFac(int x){//质因数分解x并返回x的质因数
        vector<int>fac;
        while(x>1){
            int p=spf[x];
            fac.push_back(p);
            while(x%p==0) x/=p;
        }
        return fac;
    }
};

constexpr int N=1e7+10;
LinearSieve shai(N);

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vecin(int,a,n);
    vector<int>ans1;
    vector<int>ans2;
    for(int x:a){
        int t=x;
        int p=shai.querySPF(x);
        // cout<<p<<endl;
        int b=1;
        while(x%p==0){
            b*=p;
            x/=p;
        }
        if(x==1){
            ans1.push_back(-1);
            ans2.push_back(-1);
        }
        else{
            ans1.push_back(b);
            ans2.push_back(t/b);
        }
    }
    vecoutlist(ans1);
    cout<<endl;
    vecoutlist(ans2);
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/