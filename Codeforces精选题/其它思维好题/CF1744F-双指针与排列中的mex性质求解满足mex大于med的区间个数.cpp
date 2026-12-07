/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2000 | CLIST: NaN */
/* Problem ID: CF 1744 F | Problem Link: https://codeforces.com/contest/1744/problem/F  */
/* Frist Meet Time:  2026-08-21 16:32:17 */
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
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 1

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    //MEX[L,R]>MED[L,R]需要[L,R]中出现过[0,MED[L,R]]的所有数
    //设MEX[L,R]=mex,MED[L,R]=med,[L,R]的长度len必须满足len=2med+1或len=2med+2
    //排列中的值<=n,可枚举med,运用双指针找满足[0,med]∈T的最小区间T
    //由于[0,med]∈T,所以T之外的数大于med,只需找出len=2med+1或len=2med+2且包含了T的所有区间S
    //设T=[L,R],统计合法的S左端点lpos,lpos∈[1,L],右端点rpos=lpos+len-1∈[R,n] -> lpos∈[max{1,R-len+1},min{L,n-len+1}]
    //枚举med,双指针扩展T,取S的len=2med+2和2med+1,统计此med的S的两种len的贡献
    vector<int>a(n+1);
    vector<int>pos(n+1);
    rep1(i,1,n){
        cin>>a[i];
        pos[a[i]]=i;
    }
    int ans=0;
    int l=MX,r=0;
    rep0(i,0,n){
        l=min(l,pos[i]);
        r=max(r,pos[i]);
        int len=2*i+2;//2med+2
        if(r-l+1>len) continue;
        int lpl=max(1LL,r-len+1);//左端点左边界
        int lpr=min(l,n-len+1);//左端点有边界
        ans+=max(0LL,(lpr-lpl+1));//lpl>lpr区间非法
        len--;//2med+1
        if(r-l+1>len) continue;
        lpl=max(1LL,r-len+1);//左端点左边界
        lpr=min(l,n-len+1);//左端点有边界
        ans+=max(0LL,(lpr-lpl+1));//lpl>lpr区间非法
    }
    cout<<ans<<endl;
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