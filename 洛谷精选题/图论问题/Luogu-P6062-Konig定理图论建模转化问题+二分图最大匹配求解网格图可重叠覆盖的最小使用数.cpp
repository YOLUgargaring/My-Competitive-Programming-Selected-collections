/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P6062 | Problem Link: https://www.luogu.com.cn/problem/P6062  */
/* Time:  2026-07-29 14:29:54 */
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
#define range(type,name) for(auto&type:name)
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

class Hungary{//匈牙利算法二分图匹配
private:
    int L;//左边点个数
    int R;//右边点个数
    vector<vector<int>>tu;//邻接表图
    vector<int>Lmatch;//左边点所匹配的右边点
    vector<int>Rmatch;//右边点所匹配的左边点
    vector<bool>vis;
    int matchCount;//匹配边数
    vector<array<int,2>>matchResult;//匹配结果

public:
    Hungary(int n,int m):L(n),R(m),matchCount(0){
        tu.assign(n+1,{});
        Lmatch.assign(n+1,0);
        Rmatch.assign(m+1,0);
        vis.assign(m+1,false);
    }

    void addEdge(int u,int v){//加入边
        tu[u].push_back(v);
    }

    bool dfs(int u){//DFS匹配
        for(const auto &v:tu[u]){
            if(vis[v]) continue;
            vis[v]=true;
            if(!Rmatch[v]||dfs(Rmatch[v])){
                Rmatch[v]=u;
                Lmatch[u]=v;
                return true;
            }
        }
        return false;
    }

    void Macth(){//二分图最大匹配,查询前需调用此接口
        for(int i=1;i<=L;i++){
            fill(vis.begin(),vis.end(),false);
            if(dfs(i)) matchCount++;
        }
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
    //每格泥地'*'唯一对应一条连续横段'*'和一条连续竖段'*'
    //只能用宽度为1的任意长木板覆盖 -> 每格'*'唯一对应一块横木板和一块竖木板 -> 对应二分图中唯一边
    //所以每格'*'要被覆盖,选择它所属的横板或竖板 -> 图中对应的边,至少一个端点被选
    //则选用最少的木板数覆盖全部'*'即选择最少的二分图顶点使得每条边至少有一个端点被选中
    //由Konig定理: 最少木板数ans=最小点覆盖数=最大匹配数 -> 二分图最大匹配边数
    vector<vector<int>>hid(n,vector<int>(m));//横向*连续段id
    vector<vector<int>>lid(n,vector<int>(m));//竖向*连续段id
    int h=0,l=0;
    rep0(i,0,n){
        rep0(j,0,m){
            if(tu[i][j]=='.') continue;
            if(j==0||tu[i][j-1]=='.') h++;
            hid[i][j]=h;
        }
    }
    rep0(j,0,m){
        rep0(i,0,n){
            if(tu[i][j]=='.') continue;
            if(i==0||tu[i-1][j]=='.') l++;
            lid[i][j]=l;
        }
    }
    Hungary hun(h,l);
    rep0(i,0,n){
        rep0(j,0,m){
            if(tu[i][j]=='.') continue;
            hun.addEdge(hid[i][j],lid[i][j]);
        }
    }
    hun.Macth();
    cout<<hun.queryMaxMatch();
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