/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P5030 | Problem Link: https://www.luogu.com.cn/problem/P5030  */
/* Time:  2026-07-29 21:49:02 */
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
#define range(type,name) for(const auto&type:name)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(auto&x:name) cout<<x<<" ";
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

constexpr int dir[8][2]={{-3,-1},{-3,1},{-1,3},{1,3},{3,1},{3,-1},{1,-3},{-1,-3}};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m,k;
    cin>>n>>m>>k;
    vector<vector<char>>tu(n,vector<char>(m,'.'));
    //思路类似P3355,注: 此题奇偶性只与所在行数有关
    while(k--){
        int x,y;
        cin>>x>>y;
        x--,y--;
        tu[x][y]='#';
    }
    vector<vector<int>>lid(n,vector<int>(m));//二分图左边点id
    vector<vector<int>>rid(n,vector<int>(m));//二分图右边点id
    int l=0,r=0;
    rep0(i,0,n){
        rep0(j,0,m){
            if(tu[i][j]=='#') continue;
            if(i%2){
                l++;
                lid[i][j]=l;
            }
            else{
                r++;
                rid[i][j]=r;
            }
        }
    }
    auto intu=[&](int x,int y)->bool {
        return x>=0&&x<n&&y>=0&&y<m;
    };
    HopKarp hk(l,r);
    rep0(i,0,n){
        rep0(j,0,m){
            if(!lid[i][j]) continue;
            range(d,dir){
                int x=i+d[0];
                int y=j+d[1];
                if(!intu(x,y)||!rid[x][y]||tu[x][y]=='#') continue;
                hk.addEdge(lid[i][j],rid[x][y]);
            }
        }
    }
    hk.Macth();
    int ans=l+r-hk.queryMaxMatch();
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