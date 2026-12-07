// Problem ID: Luogu P3870
// Problem Link: https://www.luogu.com.cn/problem/P3870
//KTN code
// #pragma GCC optimize("O3")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define endl '\n'
#define all(x) x.begin(),x.end()
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecgrid(type,name,row,col,val) vector<vector<type>>name(row,vector<type>(col,val))
#define vecube(type,name,row,col,height,val) vector<vector<vector<type>>>name \
                                            (row,vector<vector<type>>(col,vector<type>(height,val)))
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define coutfix(x) fixed<<setprecision(x)
#define fastIO ios::sync_with_stdio(0);cin.tie(nullptr);
using namespace std;

constexpr int MX=INT_MAX;
constexpr int MN=INT_MIN;
constexpr long long LMX=LLONG_MAX;
constexpr long long LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr long long BIG=1e18;
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

void ktn(){
    const static int N=100010;
    int n,m;
    cin>>n>>m;
    bitset<N>s;
    bitset<N>U;
    bitset<N>tmp;
    U.set();
    auto rangeFlip=[&](int l,int r)->void {
        s^=((U>>(N-(r-l+1)))<<(l-1));
    };
    auto query=[&](int l,int r)->int {
        tmp=s;
        s&=((U>>(N-(r-l+1)))<<(l-1));
        int res=s.count();
        s=tmp;
        return res;
    };
    while(m--){
        int op,l,r;
        cin>>op>>l>>r;
        if(op==0) rangeFlip(l,r);
        else if(op==1) cout<<query(l,r)<<endl;
    }
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}