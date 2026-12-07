/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2000 | CLIST: 2126 */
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
#define Tcase 1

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

int qpow(int a,int b, int p){
    int res=1;
    int base=a;
    while(b){
        if(b&1){
            res*=base;
            res%=p;
        }
        base*=base;
        base%=p;
        b>>=1;
    }    
    return res;
}

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,s;
    cin>>n>>s;
    vector<array<int,3>>edges(n-1);
    rep0(i,0,n-1) cin>>edges[i][0]>>edges[i][1]>>edges[i][2];
    //n个点,n-1条边构成的树,每条边权w[i],w[i]<=s,n个点的完全图的每条边可以重新赋值(不建边也算作一种方案)
    //赋值后的边必须满足每条边的1<=w[i]<=s,且赋值后需保证原树是该完全图的MST,求赋值方案数
    //Kruskal的顺序加入树边,每加入一条边,就有一批此前跨越两个连通块的非树边第一次受到权值下界约束
    //每批受到约束的边有|A|×|B|-1条,它们的可选权值彼此独立,因此贡献为一个幂
    //|A|为遍历到的树边一端u所在连通块大小,|B|为遍历到的树边另一端v所在连通块大小,-1是因为需要排除当前树边
    //每条边的赋值方案数为s-w[i]+1,所以每批贡献大小为(s-w[i]+1)^(|A|×|B|-1)
    //所有非树边恰好被划分到某一次合并中,所以最终答案就是所有这些贡献的乘积
    sort(all(edges),[](array<int,3>&a,array<int,3>&b){return a[2]<b[2];});
    int ans=1;
    DSU dsu(n);
    for(auto&[u,v,w]:edges){
        int fu=dsu.find(u);
        int fv=dsu.find(v);
        int su=dsu.size(fu);
        int sv=dsu.size(fv);
        int lim=su*sv-1;//受到权值约束的边数,|u|×|v|-1
        ans=ans*qpow(s-w+1,lim,mod)%mod;
        dsu.unio(fu,fv);
    }
    cout<<ans%mod<<endl;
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