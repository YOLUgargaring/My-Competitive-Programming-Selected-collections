/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2200 | CLIST: NaN */
/* Problem ID: CF 628 D | Problem Link: https://codeforces.com/problemset/problem/628/D  */
/* Time:  2026-08-07 14:51:39 */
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
// #define mod (int)(998244353)
#define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int m,d;
    cin>>m>>d;
    string a,b;
    cin>>a>>b;
    int n=max((int)a.size(),(int)b.size());
    int L=a.size();
    vector<vector<int>>dp(n+3,vector<int>(m+3,-1));//dp[p][r]:处理到第p位时,前面已填数字(前缀)对m取余为0的方案数
    //p:当前处理到的位数(0-based);r:当前填的前缀模m的余数
    //limL:前面已填位是否与a的前缀相同,相同则受a的数位限制;limH:前面已填位是否与b的前缀相同,相同则受b的数位限制
    //只有都不受a,b数位限制时才能记忆化取值和存储
    auto dfs=[&](this auto&& dfs,int p,int r,bool limL,bool limH)->int {
        if(p==L) return r==0;//位数填满且为m的倍数
        if(!limL&&!limH&&dp[p][r]!=-1) return dp[p][r];
        int low=limL?a[p]-'0':0;//当前位能填的最小数字
        int up=limH?b[p]-'0':9;//当前位能填的最大数字
        bool isEven=((p+1)%2==0);
        int res=0;
        for(int i=low;i<=up;i++){
            if(isEven){
                if(i!=d) continue;//是偶数位只能填d
            }
            else{
                if(i==d) continue;//奇数位不能填d
            }
            res=(res+dfs(p+1,(r*10+i)%m,limL&&(i==low),limH&&(i==up)))%mod;
        }
        if(!limL&&!limH) dp[p][r]=res;
        return res;
    };
    cout<<dfs(0,0,true,true);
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