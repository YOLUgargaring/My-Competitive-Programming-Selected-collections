/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1700 | CLIST: NaN */
/* Problem ID: CF 1203 D2 | Problem Link: https://codeforces.com/problemset/problem/1203/D2  */
/* Time:  2026-08-08 15:07:42 */
#pragma GCC optimize("O3,unroll-loops")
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
#define range(member,from) for(const auto&member:from)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define quit(content) cout<<content<<endl;return;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MAX/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    string s,t;
    cin>>s>>t;
    int n=s.size(),m=t.size();
    //尽可能长的删除s的子串,即删除后保留的s的前后缀尽可能短,对s进行前后缀分解
    //设pre[j]为t的前j个字符即t的前缀t[0,j-1]作为子序列时,最少需要s的前多少个字符才能匹配完
    //设suf[j]为t从j开始的后缀即t[j,m-1]作为子序列时,最多能把s的后缀起点往后推到哪
    //枚举t的分割点j:0->m,s每次能删除的区间为[pre[j],suf[j]-1],删除的子串长度为suf[j]-pre[j]
    //最终答案即为max(j:0->m){suf[j]-pre[j]}
    vector<int>pre(m+1);//pre[j]:使t[0,j-1]成为s的子序列所需的最靠前的s前缀终点
    vector<int>suf(m+1);//suf[j]:使t[j,m-1]成为s的子序列所需的最靠后的s后缀起点
    suf[m]=n;
    int i,j;
    i=0,j=0;
    while(i<n&&j<m){
        if(s[i]==t[j]){
            j++;
            pre[j]=i+1;
        }
        i++;
    }
    i=n-1,j=m-1;
    while(i>=0&&j>=0){
        if(s[i]==t[j]){
            suf[j]=i;
            j--;
        }
        i--;
    }
    int ans=0;
    rep1(i,0,m) ans=max(ans,suf[i]-pre[i]);
    cout<<ans;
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