/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1300 | CLIST: NaN */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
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
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecout(name) for(auto&x:name) cout<<x<<" ";cout<<endl;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

constexpr int N=101;
int dp[N][26];
int len[N];
int n,m;
string x,y;

int dfs(int idx,int c,int p){
        if(p<=0) return 0;
        if(idx==1){
            int res=0;
            for(int i=0;i<min(n,p);i++){
                if(x[i]-'a'==c) res++;
            }
            return res;
        }
        if(idx==2){
            int res=0;
            for(int i=0;i<min(m,p);i++){
                if(y[i]-'a'==c) res++;
            }
            return res;
        }
        if(p<=len[idx-1]) return dfs(idx-1,c,p);
        else return dp[idx-1][c]+dfs(idx-2,c,p-len[idx-1]);
    };

/*=============...solving...=============*/
void solve_by_YOLU(){
    cin>>x>>y;
    n=x.size();
    m=y.size();
    int mxp=2;
    len[1]=n;
    len[2]=m;
    while(len[mxp]<(int)BIG){
        mxp++;
        len[mxp]=len[mxp-1]+len[mxp-2];
    }
    for(char c:x) dp[1][c-'a']++;
    for(char c:y) dp[2][c-'a']++;
    for(int i=3;i<=mxp;i++){
        for(int j=0;j<26;j++) dp[i][j]=dp[i-1][j]+dp[i-2][j];
    }
    int q;
    cin>>q;
    while(q--){
        int l,r;
        char c;
        cin>>l>>r>>c;
        c-='a';
        int ans=dfs(mxp,c,r)-dfs(mxp,c,l-1);
        cout<<ans<<endl;
    }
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