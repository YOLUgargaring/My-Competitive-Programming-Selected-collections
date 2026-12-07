/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: AT ABC469 F | Problem Link: https://atcoder.jp/contests/abc469/tasks/abc469_f  */
/* Time:  2026-08-01 21:20:59 */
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
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MAX/2
#define LMN LLONG_MIN/2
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
    vector<int>eg;//连通块的边数
    vector<int>mx;//连通块中编号最大的
    int cnt;

    DSU(int n):n(n),fa(n+1),sz(n+1,1),eg(n+1,0),mx(n+1),cnt(n){
        for(int i=1;i<=n;i++) fa[i]=i;
        for(int i=1;i<=n;i++) mx[i]=i;
    }

    int find(int x){//查询|路径压缩
        if(fa[x]==x) return x;
        else return fa[x]=find(fa[x]);
    }

    void unite(int x,int y){//按秩合并|连通块合并
        int fx=find(x);
        int fy=find(y);
        if(fx!=fy){
            if(sz[fx]<sz[fy]) swap(fx,fy);
            fa[fy]=fx;
            sz[fx]+=sz[fy];
            eg[fx]+=eg[fy];
            mx[fx]=max(mx[fx],mx[fy]);
            cnt--;
        }
        eg[find(x)]++;
    }

    int size(int x){//集合大小|该点所在连通块大小
        return sz[find(x)];
    }

    int chk(int x,int y){//x和y是否不属于同一集合/连通块
        return find(x)^find(y);
    }

    bool isTree(int x){//判断x所在连通块对应原图部分是否为一棵树
        return eg[x]==sz[x]-1;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vecin(int,a,n);
    int mx=ranges::max(a);
    DSU dsu(n);
    vector<vector<int>>bukt(mx+1);//点权分桶
    rep0(i,0,n) bukt[a[i]].push_back(i+1);
    int ans=0;
    rep1(v,1,mx){//点权相同的点直接连边,gcd(v,v)=v,边权已经最大
        if(bukt[v].size()<=1) continue;
        ans+=(bukt[v].size()-1)*v;
        rep1(k,1,bukt.size()-1) dsu.unite(bukt[v][0],bukt[v][k]);
    }
    vector<int>stamp(n+1,-1);
    for(int d=mx;d>=1;d--){//从大到小按因数d分层并按枚举d的倍数合并连通块
        vector<int>roots;
        for(int v=d;v<=mx;v+=d){
            if(!bukt[v].empty()){
                int r=dsu.find(bukt[v][0]);
                if(stamp[r]!=d){
                    stamp[r]=d;
                    roots.push_back(r);
                }
            }
        }
        for(int i=1;i<roots.size();i++){
            if(dsu.chk(roots[0],roots[i])){ 
                dsu.unite(roots[0],roots[i]);
                ans+=d;
            }
        }
    }
    cout<<ans<<endl;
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