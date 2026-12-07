/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 3200 | CLIST: NaN */
/* Problem ID: CF 590 E | Problem Link: https://codeforces.com/problemset/problem/590/E  */
/* Time:  2026-07-30 16:38:57 */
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
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(type,name) for(const auto&type:name)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(const auto&x:name) cout<<x<<" ";
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX INT_MAX/2
#define MN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

class ACauto{
public:
    const static int MAXN=1e7+5;
    const static int MAXM=755;
    const static int z=2;
    int node[MAXN][z];
    int fail[MAXN];
    int out[MAXN];
    int end[MAXN];
    int pos[MAXM];
    int tot;

    ACauto(){
        for(int i=0;i<=tot;i++){
            memset(node[i],0,sizeof(node[i]));
            fail[i]=out[i]=end[i]=0;
        }
        tot=0;
        memset(pos,0,sizeof(pos));
    }
    
    void insert(string word,int idx){
        int u=0;
        for(char c:word){
            int v=c-'a';
            if(!node[u][v]){
                tot++;
                node[u][v]=tot;
            }
            u=node[u][v];
        }
        pos[idx]=u;
        end[u]=idx;
    }

    void build(){
        queue<int>q;
        for(int i=0;i<z;i++){
            if(node[0][i]) q.push(node[0][i]);
        }
        while(!q.empty()){
            int u=q.front();
            q.pop();
            if(end[fail[u]]) out[u]=fail[u];
            else out[u]=out[fail[u]];
            for(int i=0;i<z;i++){
                if(node[u][i]){
                    fail[node[u][i]]=node[fail[u]][i];
                    q.push(node[u][i]);
                }
                else node[u][i]=node[fail[u]][i];
            }
        }
    }

    vector<vector<bool>> queryContain(const vector<string> &s){//求解字符串数组s中的子串包含偏序关系
        int n=s.size()-1;
        vector<vector<bool>>res(n+1,vector<bool>(n+1,false));
        vector<int>last(n+1);//last[i]:i上次出现在哪个字符串中
        for(int j=1;j<=n;j++){
            int u=0;
            for(char c:s[j]){
                u=node[u][c-'a'];
                int p=(end[u]?u:out[u]);
                while(p){
                    int i=end[p];
                    if(last[i]==j) break;
                    //若p此前已经在s[j]中出现过,p的所有终止fail祖先也已处理过
                    last[i]=j;
                    res[i][j]=true;
                    p=out[p];
                }
            }
        }
        for(int i=1;i<=n;i++) res[i][i]=false;//偏序边只保留真包含关系
        return res;
    }
};

class HopKarp{//Hopcroft-Karp算法二分图最大匹配
private:
    int L;//左边点个数
    int R;//右边点个数
    vector<vector<int>>tu;//邻接表图
    vector<int>Lmatch;//左边点所匹配的右边点
    vector<int>Rmatch;//右边点所匹配的左边点
    vector<int>dist;//分层图中左边点到起点的距离
    int matchCount;//匹配边数
    vector<array<int,2>>matchResult;//匹配结果
    const int INF=MX;

    bool bfs(){//BFS建立增广路分层图
        queue<int>q;
        for(int i=1;i<=L;i++){
            if(!Lmatch[i]){
                dist[i]=0;
                q.push(i);
            }
            else dist[i]=INF;
        }
        dist[0]=INF;
        while(!q.empty()){
            int u=q.front();
            q.pop();
            if(dist[u]>=dist[0]) continue;
            for(const auto &v:tu[u]){
                int last=Rmatch[v];
                if(dist[last]!=INF) continue;
                dist[last]=dist[u]+1;
                q.push(last);
            }
        }
        return dist[0]!=INF;
    }

public:
    HopKarp(int n,int m):L(n),R(m),matchCount(0){
        tu.assign(n+1,{});
        Lmatch.assign(n+1,0);
        Rmatch.assign(m+1,0);
        dist.assign(n+1,INF);
    }

    void addEdge(int u,int v){//加入边
        tu[u].push_back(v);
    }

    bool dfs(int u){//DFS在分层图中寻找增广路
        if(!u) return true;
        for(const auto &v:tu[u]){
            int last=Rmatch[v];
            if(dist[last]!=dist[u]+1) continue;
            if(dfs(last)){
                Lmatch[u]=v;
                Rmatch[v]=u;
                return true;
            }
        }
        dist[u]=INF;
        return false;
    }

    void Macth(){//二分图最大匹配,查询前需调用此接口
        while(bfs()){
            for(int i=1;i<=L;i++){
                if(!Lmatch[i]&&dfs(i)) matchCount++;
            }
        }
        matchResult.clear();
        for(int i=1;i<=L;i++){
            if(Lmatch[i]) matchResult.push_back({i,Lmatch[i]});
        }
    }

    int queryMaxMatch(){//查询二分图最大匹配的边数
        return matchCount;
    }

    vector<array<int,2>> queryMatchInfo(){//查询具体匹配的边
        return matchResult;
    }

    pair<vector<int>,vector<int>> queryLR(){
        return {Lmatch,Rmatch};
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    //思路与P4298相同,运用AC自动机求出字符串包含偏序关系后构建二分图
    vector<string>s(n+1);
    ACauto ac;
    rep1(i,1,n){
        cin>>s[i];
        ac.insert(s[i],i);
    }
    ac.build();
    auto cont=ac.queryContain(s);
    HopKarp hk(n,n);
    rep1(i,1,n){
        rep1(j,1,n){
            if(cont[i][j]) hk.addEdge(i,j);
        }
    }
    hk.Macth();
    int ans=n-hk.queryMaxMatch();
    auto [lm,rm]=hk.queryLR();
    queue<pii>q;//{side,u},side:0为左边点,1为右边点
    vector<bool>visl(n+1);
    vector<bool>visr(n+1);
    rep1(i,1,n){//找到所有未匹配左边点作为起点
        if(!lm[i]){
            visl[i]=true;
            q.push({0,i});
        }
    }
    while(!q.empty()){//BFS跑交错路找出所有独立的点
        auto [d,u]=q.front();
        q.pop();
        if(d==0){
            rep1(v,1,n){
                if(!cont[u][v]||lm[u]==v||visr[v]) continue;
                visr[v]=true;
                q.push({1,v});
            }
        }
        else if(rm[u]&&!visl[rm[u]]){
            visl[rm[u]]=true;
            q.push({0,rm[u]});
        }
    }
    cout<<ans<<endl;
    rep1(i,1,n){
        if(visl[i]&&!visr[i]) cout<<i<<" ";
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