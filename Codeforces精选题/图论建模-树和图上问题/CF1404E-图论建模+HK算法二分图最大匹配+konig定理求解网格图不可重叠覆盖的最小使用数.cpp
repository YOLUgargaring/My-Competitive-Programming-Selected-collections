/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2800 | CLIST: NaN */
/* Problem ID: CF 1404 E | Problem Link: https://codeforces.com/contest/1404/problem/E  */
/* Time:  2026-07-29 15:14:16 */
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
#define range(type,name) for(const auto&type:name)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(const auto&x:name) cout<<x<<" ";
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX LLONG_MAX/2
#define MN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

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
    const int INF=LLONG_MAX/2;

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
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    vecin(string,tu,n);
    //设最初用1x1的砖块覆盖所有待覆盖区域,每块相邻的砖可合并为更大的砖,但不能合并出非1xN形状的砖
    //设最初1x1的砖块数为B,横向缝隙即横向可合并操作数为H,列向缝隙即列向可合并操作数为L
    //对于每个砖块,若它既和横向相邻的砖合并又和列项相邻的砖合并,会产生合并冲突
    //对冲突合并操作建立二分图: 左边点:横向缝隙;右边点:列向缝隙
    //若两个缝隙方向不同但属于同一个格子,就不能被同时选
    //设该二分图最大匹配数为M,最终没被选到的缝隙即为该二分图的最大独立集,设该独立集大小为I
    //则由Konig定理:I=|V|-M=H+L-M -> 最终答案为最终最少的砖块数,即为B-I=B-(H+L-M)
    int B=0;//需要被覆盖的格子数,同时作为最初1x1砖块的个数
    int H=0;//横向缝隙数,也为横向可合并砖块的操作数
    int L=0;//列向缝隙数,也为列向可合并砖块的操作数
    vector<vector<vector<int>>>hfx(n,vector<vector<int>>(m));
    vector<vector<vector<int>>>lfx(n,vector<vector<int>>(m));
    range(line,tu){
        range(c,line) B+=(c=='#');
    }
    rep0(i,0,n){
        rep0(j,0,m-1){
            if(tu[i][j]!='#'||tu[i][j+1]!='#') continue;
            H++;
            hfx[i][j].push_back(H);
            hfx[i][j+1].push_back(H);
        }
    }
    rep0(i,0,n-1){
        rep0(j,0,m){
            if(tu[i][j]!='#'||tu[i+1][j]!='#') continue;
            L++;
            lfx[i][j].push_back(L);
            lfx[i+1][j].push_back(L);
        }
    }
    HopKarp hun(H,L);//此题用HK算法,用匈牙利会超时
    rep0(i,0,n){
        rep0(j,0,m){
            if(tu[i][j]!='#') continue;
            range(u,hfx[i][j]){
                range(v,lfx[i][j]) hun.addEdge(u,v);
            }
        }
    }
    hun.Macth();
    int M=hun.queryMaxMatch();
    int ans=B-(H+L-M);
    cout<<ans;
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