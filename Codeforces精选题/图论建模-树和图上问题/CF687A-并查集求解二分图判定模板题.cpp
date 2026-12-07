/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1500 | CLIST: NaN */
/* Problem ID: CF 687 A | Problem Link: https://codeforces.com/problemset/problem/687/A  */
/* Time:  2026-07-28 21:27:01 */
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
            cnt--;
        }
    }

    int size(int x){//集合大小|该点所在连通块大小
        return sz[find(x)];
    }

    int chk(int x,int y){//x和y是否不属于同一集合/连通块
        return find(x)^find(y);
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    //将图的点集分为两个不相交子集A,B,使得A,B都是点覆盖,即每条边至少有一个点在某个集合
    //要求对于每条边(u,v)有u∈A或v∈A,u∈B或v∈B,且u,v不能同时属于A或同时属于B -> 二分图判定问题
    //使用对于每条边的u,v,必须分别在A,B中恰好一个
    //考虑扩展域并查集,对于每条边的u,v必须异色,即u与v的反面同色 -> 每次合并,对于边(u,v):u和v的镜像(v+n)合并,v和u的镜像(u+n)合并
    //若对于某个点i有i与i的反面同色,即并查集中i与i的镜像i+n属于同一集合,则不满足条件,图不是二分图
    //对于每个是在某个边的端点i(孤立的点不能选),按照并查集中i与i的镜像所属集合根编号大小分配到两个集合 -> 得出方案
    DSU dsu(2*n);
    vector<bool>ine(n+1);
    while(m--){
        int u,v;
        cin>>u>>v;
        ine[u]=ine[v]=true;
        dsu.unio(u,v+n);
        dsu.unio(v,u+n);
    }
    vector<int>ansA,ansB;
    rep1(i,1,n){
        if(!dsu.chk(i,i+n)){
            cout<<-1;
            return;
        }
    }
    rep1(i,1,n){
        if(!ine[i]) continue;
        if(dsu.find(i)<dsu.find(i+n)) ansA.push_back(i);
        else ansB.push_back(i);
    }
    cout<<ansA.size()<<endl;
    vecoutlist(ansA);
    cout<<endl;
    cout<<ansB.size()<<endl;
    vecoutlist(ansB);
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