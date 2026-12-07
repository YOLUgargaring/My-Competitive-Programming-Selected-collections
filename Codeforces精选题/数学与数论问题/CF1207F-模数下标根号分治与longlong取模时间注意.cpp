/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: CF 1207 F | Problem Link: https://codeforces.com/problemset/problem/1207/F  */
/* Frist Meet Time:  2026-11-16 15:16:37 */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
// #define int long long int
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
#define rep(i,l,r,d) for(int i=l;i<=r;i+=d)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(member,from) for(const auto&member:from)
#define vecgrid(type,name,n,m) vector<vector<type>>name(n,vector<type>(m))
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define quit(content) {cout<<content<<endl;return;}
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int q;
    cin>>q;
    static int N=500000;
    int lim=sqrt(N);
    vector<int>a(N+1);
    vecgrid(int,sum,lim+1,lim+1);//sum[x][y]:模数为x时,下标余数为y的数之和
    // rep1(i,1,n) cin>>a[i];
    // rep1(i,1,n){
    //     rep1(j,1,lim) sum[j][i%j]+=a[i];
    // }
    rep1(i,1,q){
        int op,x,y;
        cin>>op>>x>>y;
        if(op==2){
            if(x<=lim) cout<<sum[x][y]<<endl;
            else{
                int res=0;
                for(int i=y;i<=N;i+=x) res+=a[i];
                cout<<res<<endl;
            }
        }
        else if(op==1){
            rep1(i,1,lim) sum[i][x%i]+=y;
            a[x]+=y;
        }
    }
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(TCASE) cin>>T;
    // init();
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/