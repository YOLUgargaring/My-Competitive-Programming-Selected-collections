// Problem ID: Luogu P2444
// Problem Link: https://www.luogu.com.cn/problem/P2444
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
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

class ACauto {//AC自动机-字符串多模式匹配
// fail pointer toposort optimized and repeat pattern handling version
private:
    const static int MAXN=2e5+5;//模式串最长长度和
    const static int z=2;//字符集大小
    vector<vector<int>>node;//状态节点池,node[u][c]:状态u读入字符c后到达的状态
    vector<int>fail;//fail[u]:节点u的失配指针
    int tot;//非根节点数量

public:
    vector<bool>ban;//ban[u]:标记节点u是否处于危险状态
    vector<int>vis;

    // 初始化自动机
    ACauto() {
        tot=0;
        node.assign(MAXN,vector<int>(z,0));
        fail.assign(MAXN,0);
        ban.assign(MAXN,0);
        vis.assign(MAXN,0);
    }
    
    // 自动机插入字符串word
    void insert(string word) {
        int u=0;
        for(char c:word){
            int v=c-'0';
            if(!node[u][v]){
                tot++;
                node[u][v]=tot;
            }
            u=node[u][v];
        }
        ban[u]=true;
    }

    // 构建自动机
    void buildAC() {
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

    bool dfs(int u){
        if(ban[u]) return false;
        if(vis[u]==1) return true;
        if(vis[u]==2) return false;
        vis[u]=1;
        for(int i=0;i<z;i++){
            int v=node[u][i];
            if(dfs(v)) return true;
        }
        vis[u]=2;
        return false;
    }
};

void ktn(){
    // 需要求出是否能构造无法和模式串匹配的无限长文本串
    // 考虑将模式串插入AC自动机,对每个能匹配上的节点标记危险状态,对于其余自动机上的安全节点,查询是否存在一个从根节点出发的环
    int n;
    cin>>n;
    ACauto ac;
    rep(i,1,n){
        string s;
        cin>>s;
        ac.insert(s);
    }
    ac.buildAC();
    auto ans=ac.dfs(0);
    ans?cout<<"TAK":cout<<"NIE";
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}