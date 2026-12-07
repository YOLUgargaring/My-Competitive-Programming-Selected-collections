/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: 1604 */
/* Problem ID: AT ABC470 F | Problem Link: https://atcoder.jp/contests/abc470/tasks/abc470_f  */
/* Time:  2026-08-09 11:36:15 */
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
#define range(member,from) for(const auto&member:from)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define quit(content) cout<<content<<endl;return;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MAX/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

const int N=2e5+10;
int fac[N];

int qpow(int a,int b){
    int res=1;
    while(b>0){
        if(b%2==1) res=(res*a)%mod;
        a=(a*a)%mod;
        b/=2;
    }
    return res;
}

int inv(int x){
    return qpow(x,mod-2);
}

void init(int n){
    fac[0]=1;
    for(int i=1;i<=n;i++) fac[i]=(fac[i-1]*i)%mod;
}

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

    vector<vector<int>> getComponent(){//查询每个连通块的成员点
        vector<vector<int>>res;
        map<int,vector<int>>cc;
        for(int i=1;i<=n;i++) cc[find(i)].push_back(i);
        for(auto&[f,c]:cc) res.push_back(c);
        return res;
    }
};

/*
    对一个字符串进行近乎无穷多次(偶数次)在下标对数组中的下标对应字符交换操作,求最终能得出的不同字符串数
    考虑对交换下标对数组建图,对一个下标对建边,对于在同一个连通块的下标,对应的字符可以随意交换但无法做出该连通块以外的下标
    连通块之间不互相影响,所以答案和每个连通块能组成的不同字符串个数的累乘有关
    如果不对交换次数做限制,每个连通块能组成的不同字符串个数即为其对应字符的全排列数
    记每个连通块中的字符出现次数为c[],则全排列数即能组成的不同字符串个数为 (∑(i:c){c[i]})！/(Π(i:c){c[i]！})
    对于每个连通块在原字符串中的字符排列,其可以通过交换变换为某一个不同排列所需的次数的奇偶性固定
    题中的交换次数固定为10^100,为偶数,所以对于某些只能通过奇数次交换变成的排列需要排除
    对于一个排列,其可以通过奇数次交换变成的排列数量和通过偶数次交换变成的排列数量各占一半
    对于连通块大小大于1且其中字符都不同的情况,其能变成的排列数为不限制交换次数的一半
    如"abc",其可以变成的不同排列数为3！=6,但其通过奇数次交换才能到达的排列为acb,bac,cba,这3个需要排除
    对于只要有一种字符出现次数大于1的连通块,其能变成的排列数就为不限制交换次数的答案
    其原本通过奇数次交换就能变成的排列,由于有相同字符,再多交换一次形成的排列相同但交换次数变成了偶数,所以不需要变为一半
    但交换可以在所有连通块进行,对一个连通块交换奇数次再在另一个连通块交换奇数次即可达成偶数次交换但连通块内形成奇数次交换的排列
    所以不能在计算连通块排列过程中对排列数除2 -> 考虑全局连通块能达成的排列所需交换次数的奇偶性
    只要存在一个连通块含有出现次数大于1的字符,就可以对只有奇数次交换能变成的排列再多进行一次相同字符的交换硬凑成偶数次
    反之不存在这样的连通块,原本只能通过奇数次交换变成的排列无法通过相同字符交换凑成偶数次交换,最终答案只能除2
    对每个连通块计算其能变成的排列个数,对这些答案累乘,再根据是否需要除2得出最终答案
*/

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    string s;
    cin>>s;
    init(n+10);
    vector<vector<int>>tu(n+1);
    vector<char>pt(n+1);
    rep0(i,0,n) pt[i+1]=s[i];
    DSU dsu(n);
    rep1(i,1,m){
        int u,v;
        cin>>u>>v;
        tu[u].push_back(v);
        tu[v].push_back(u);
        dsu.unite(u,v);
    }
    vector<vector<int>>cc=dsu.getComponent();//得到连通块及其包含的点
    // range(c,cc) vecoutlist(c);
    int ans=1;
    int inv2=inv(2);
    bool div2=true;
    range(ci,cc){//对于每个连通块,统计其中的字符出现次数c[i],计算 (∑(i:c){c[i]})！/(Π(i:c){c[i]！})
        map<char,int>cnt;
        vector<int>c;
        range(i,ci) cnt[pt[i]]++;
        for(auto&[l,r]:cnt){
            c.push_back(r);
            if(r>1) div2=false;
        }
        int p1=0,p2=1;
        range(v,c){
            p1+=v;
            p2=(p2*fac[v])%mod;
        }
        p1=fac[p1];
        // cout<<p1<<" "<<p2<<endl;
        int p=p1*inv(p2)%mod;//模意义下除法为乘其逆元
        ans=(ans*p)%mod;
    }
    if(div2) ans=ans*inv2%mod;
    cout<<ans;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(TCASE) cin>>T;
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/