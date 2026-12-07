// Problem ID: Luogu P3311
// Problem Link: https://www.luogu.com.cn/problem/P3311
//KTN code
// #pragma GCC optimize("O3")
#include<bits/stdc++.h>
// #define int long long int
#define ull unsigned long long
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
// constexpr int mod=998244353;
constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

class ACauto {//AC自动机-字符串多模式匹配
private:
    const static int MAXN=1e6+5;//模式串最长长度和
    const static int z=10;//字符集大小
    const static char start='0';
    vector<vector<int>>node;//状态节点池,node[u][c]:状态u读入字符c后到达的状态
    vector<int>fail;//fail[u]:节点u的失配指针
    vector<bool>ban;
    int tot;//非根节点数量
public:
    // 初始化自动机
    ACauto() {
        tot=0;
        node.assign(MAXN,vector<int>(z,0));
        fail.assign(MAXN,0);
        ban.assign(MAXN,0);
    }

    // 自动机插入字符串word
    void insert(string word) {
        int u=0;
        for(char c:word){
            int v=c-start;
            if(!node[u][v]){
                tot++;
                node[u][v]=tot;
            }
            u=node[u][v];
        }
        ban[u]=true;
    }

    // 构建自动机
    void build() {
        queue<int>q;
        for(int i=0;i<z;i++){
            if(node[0][i]){
                fail[node[0][i]]=0;
                q.push(node[0][i]);
            }
        }
        while(!q.empty()){
            int u=q.front();
            q.pop();
            ban[u]=ban[u]|ban[fail[u]];
            for(int i=0;i<z;i++){
                if(node[u][i]){
                    fail[node[u][i]]=node[fail[u]][i];
                    q.push(node[u][i]);
                }
                else node[u][i]=node[fail[u]][i];
            }
        }
    }

    int ACDP(string N){
        int m=N.size();
        vector<vector<int>>dp(m,vector<int>(tot+1,-1));
        auto dfs=[&](auto&&dfs,int p,int u,bool lim,bool leadz)->int {
            if(p==m) return !leadz;
            if(!lim&&!leadz&&dp[p][u]!=-1) return dp[p][u];
            int res=0;
            int up=lim?N[p]-'0':9;
            for(int i=0;i<=up;i++){
                bool nlim=lim&&(i==up);
                if(leadz&&i==0) res=(res+dfs(dfs,p+1,0,nlim,true))%mod;
                else{
                    int v=node[u][i];
                    if(ban[v]) continue;
                    res=(res+dfs(dfs,p+1,v,nlim,false))%mod;
                }
            }
            if(!lim&&!leadz) dp[p][u]=res;
            return res;
        };
        return dfs(dfs,0,0,true,true);
    }
};

void ktn(){
    string n;
    int m;
    cin>>n>>m;
    ACauto ac;
    rep(i,1,m){
        string s;
        cin>>s;
        ac.insert(s);
    }
    ac.build();
    cout<<ac.ACDP(n);
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}