/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1800 | CLIST: 2031 */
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
#define rep0(i,l,r) for(int i=l;i<r;i++)
#define rep1(i,l,r) for(int i=l;i<=r;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(type,name) for(auto&type:name)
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

struct DSU{
    int n;
    vector<int>fa;
    vector<int>sz;
    int cnt;
    DSU(int n):n(n),fa(n+1),sz(n+1,1),cnt(n){
        for(int i=1;i<=n;i++) fa[i]=i;
    }
    int find(int x){//查询|路径压缩
        if(fa[x]==x) return x;
        else return fa[x]=find(fa[x]);
    }
    void unio(int x,int y){//按秩合并|连通块合并
        int fx=find(x);
        int fy=find(y);
        if(fx!=fy){
            if(sz[fx]<sz[fy]) swap(fx,fy);
            fa[fy]=fx;
            sz[fx]+=sz[fy];
        }
        cnt--;
    }
    int size(int x){//集合大小|该点所在连通块大小
        return sz[find(x)];
    }
    int chk(int x,int y){//x和y是否不属于同一集合/连通块
        return find(x)^find(y);
    }
};

struct node{
    int u=0;
    int v=0;
    int w=0;
};

constexpr int N=2e5+10;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    vector<node>e(n);
    rep0(i,1,n) cin>>e[i].u>>e[i].v>>e[i].w;
    //对于每个查询q,求出树上有多少点对(u,v),即路径满足路径上的边权最大值<=q
    //对于每个点对(u,v),其路径上的最大边权为w,则该点对对所有查询q>=w都有贡献
    //因此按边权升序排序边
    //从小到大枚举边,对于边i -> 其对w[i]的贡献为size[u[i]]*size[v[i]]
    sort(e.begin()+1,e.end(),[](node a,node b){return a.w<b.w;});
    DSU dsu(n);
    vector<int>ans(N);
    rep0(i,1,n){
        int x=e[i].u,y=e[i].v,w=e[i].w;
        ans[w]+=dsu.size(x) * dsu.size(y);
        dsu.unio(x,y);
    }
    rep0(i,1,N) ans[i]+=ans[i-1];//最大边权小的路径对最大边权大的路径有前缀贡献
    while(m--){
        int x;
        cin>>x;
        cout<<ans[x]<<" ";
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