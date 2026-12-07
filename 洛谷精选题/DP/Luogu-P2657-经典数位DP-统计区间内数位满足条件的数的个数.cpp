// #pragma GCC optimize("O3")
//KTN code
#include<bits/stdc++.h>
#define int long long int
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define fixout(x) fixed<<setprecision(x)
#define all(x) x.begin(),x.end()
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecgrid(type,name,row,col,val) vector<vector<type>>name(row,vector<type>(col,val))
#define vecube(type,name,row,col,height,val) vector<vector<vector<type>>>name \
                                            (row,vector<vector<type>>(col,vector<type>(height,val)))
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define fastIO ios::sync_with_stdio(0);cin.tie(nullptr);
#define Tcase 0
using namespace std;

constexpr int MX=INT_MAX;
constexpr int MN=INT_MIN;
constexpr int LMX=LLONG_MAX;
constexpr int LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr int BIG=1e18;
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
/*-------------------------DEFINE WORK END HERE-------------------------*/

const int N=21;
int dp[N][N];//dp[i][j]:处理到第i位且前一位为j的方案数

int solve(int x){
    string a="x"+to_string(x);
    int len=a.size()-1;
    memset(dp,-1,sizeof(dp));
    auto dfs=[&](this auto&&dfs,int p,int r,bool leadz,bool lim)->int {
        if(p>len) return 1;
        if(!lim&&dp[p][r]!=-1) return dp[p][r];
        int res=0;
        int up=lim?a[p]-'0':9;
        for(int i=0;i<=up;i++){
            if(abs(i-r)<2) continue;
            if(leadz&&i==0) res+=dfs(p+1,-2,true,lim&&i==up);
            else res+=dfs(p+1,i,false,lim&&i==up);
        }
        if(!lim&&!leadz) dp[p][r]=res;
        return res; 
    };
    return dfs(1,-2,true,true);
}

void ktn(){
    int a,b;
    cin>>a>>b;
    cout<<solve(b)-solve(a-1);
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}