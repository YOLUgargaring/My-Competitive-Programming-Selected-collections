/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2200 | CLIST: NaN */
/* Problem ID: CF 2143 D2 | Problem Link: https://codeforces.com/problemset/problem/2143/D2  */
/* Frist Meet Time:  2026-08-22 17:21:32 */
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
#define rep(i,l,r,d) for(int i=l;i<=r;i+=d)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(member,from) for(const auto&member:from)
#define vecgrid(type,name,n,m) vector<vector<type>>name(n,vector<type>(m))
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define quit(content) {cout<<content<<endl;return;}
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
// #define mod (int)(998244353)
#define mod (int)(1e9+7)
#define TCASE 1

using namespace std;

class FwTree{
private:
    int n;
    vector<int>tree;
    int model;//取1:区间和; 取2:区间异或; 取3:区间max
    static int lowbit(int x){return x&(-x);}

public:
    FwTree(){}

    FwTree(int size,int md){//根据数组长度建立一棵值全为0的树状数组
        n=size;
        model=md;
        tree.assign(n+1,0);
        if(md<1||md>3){
            cerr<<"Wrong Fenwick Tree Model Seted!"<<endl;
            cerr<<"set 1 to range sum"<<endl;
            cerr<<"set 2 to range xor"<<endl;
            cerr<<"set 3 to prefix max"<<endl;
            exit(0);
        }
    }

    FwTree(const vector<int>&a,int md){//根据1-based原数组直接建立树状数组,不需要在外部逐点update
        model=md;
        build(a);
    }

    void build(const vector<int>&a){//使用1-based原数组重新建树,利用父子区间关系在线性O(n)内完成
        n=a.size()-1;
        tree.assign(n+1,0);
        for(int i=1;i<=n;i++){
            int parent=i+lowbit(i);
            if(model==1){
                tree[i]+=a[i];
                if(parent<=n) tree[parent]=(tree[parent]+tree[i])%mod;
            }
            else if(model==2){
                tree[i]^=a[i];
                if(parent<=n) tree[parent]^=tree[i];
            }
            else if(model==3){
                tree[i]=max(tree[i],a[i]);
                if(parent<=n) tree[parent]=max(tree[parent],tree[i]);
            }
            else{
                cerr<<"Wrong Fenwick Tree Model Seted!"<<endl;
                cerr<<"set 1 to range sum"<<endl;
                cerr<<"set 2 to range xor"<<endl;
                cerr<<"set 3 to prefix max"<<endl;
                exit(0);
            }
        }
    }

    void update(int p,int d){//单点更新
        for(int i=p;i<=n;i+=lowbit(i)){
            if(model==1) tree[i]=(tree[i]+d)%mod;
            else if(model==2) tree[i]^=d;
            else if(model==3) tree[i]=max(tree[i],d);
        }
    }

    int query(int p){//前缀查询,1-based
        int s=0;
        for(int i=p;i>0;i-=lowbit(i)){
            if(model==1) s=(s+tree[i])%mod;
            else if(model==2) s^=tree[i];
            else if(model==3) s=max(tree[i],s);
        }
        return s;
    }

    int query(int l,int r){//区间查询,1-based
        if(l>r) return 0;
        int res;
        if(model==3){
            cerr<<"Error, this Fenwick Tree Template only allow Prefix Max Query!"<<endl;
            exit(0);
        }
        else if(model==1) res=(query(r)-query(l-1)+mod)%mod;
        else if(model==2) res=query(r)^query(l-1);
        return res;
    }

    //对外接口:求解1-based原数组a[]的逆序对数
    //该接口属于 FwTree 类本身,可直接使用 FwTree::queryInv(a) 调用进行逆序对数查询
    static int queryInv(const vector<int>&a){
        vector<int>v(a.begin()+1,a.end());
        ranges::sort(v);
        v.erase(unique(v.begin(),v.end()),v.end());//离散化
        FwTree T(v.size(),1);
        int m=a.size()-1;
        int res=0;
        for(int i=1;i<=m;i++){
            int id=lower_bound(v.begin(),v.end(),a[i])-v.begin()+1;
            res+=i-1-T.query(id);//已插入i-1个数,减去小于等于a[i]的个数,剩下的均能组成逆序对
            T.update(id,1);
        }
        return res;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vector<int>a(n+1);
    rep1(i,1,n) cin>>a[i];
    //一个序列为好序列需满足每个元素染色黑白两色c∈{0,1}后不存在这着(i,j)时i<j,a[i]>a[j]且c[i]=c[j]
    //若存在i<j<k的(i,j,k),a[i]>a[j]>a[k],则存在一个三元环,无法相邻两点染色不同
    //所以合法序列需满足不存在最长下降子序列的长度大于2的子序列,由Dilworth定理,合法序列可划分为不超过2个单调不下降子序列
    //设dp[i][j][k]:考虑前i个数,划分的第1个/第2个单调不降子序列的最大值分别为j,k的合法序列数,dp[0][0][0]=1
    //对于第i个数a[i],若不加入a[i],dp[i][j][k]可以加上dp[i-1][j][k]的答案
    //若a[i]≥j,则a[i]可以加入到第一个单调不降子序列末尾,dp[i][a[i]][k]可加上dp[i-1][j][k]的答案
    //若j≥a[i]≥k,则a[i]可以加入到第二个单调不降子序列末尾,dp[i][j][a[i]]可加上dp[i-1][j][k]的答案
    //若a[i]<k,则a[i]无法加入到这两个单调不降子序列中的任何一个,对答案没有贡献
    //由于每次转移都是+=dp[i-1][j][k],可以滚动优化第一维
    //对D1的状态转移改为区间求和 -> dp[a[i]][k]=∑(j:0->a[i]){dp[j][k]},a[i]≥j;dp[j][a[i]]=∑(k:0->a[i]){dp[j][k]},j>a[i]≥k
    //两个转移只分别和j,k有关,考虑对行和列用树状数组维护
    vector<vector<int>>dp(n+1,vector<int>(n+1));
    dp[0][0]=1;
    //每行每列的BIT,以dp[0][0]为1-based
    vector<FwTree>hbit(n+1,FwTree(n+2,1));
    vector<FwTree>lbit(n+1,FwTree(n+2,1));
    hbit[0].update(1,1);
    lbit[0].update(1,1);
    rep1(i,1,n){
        int x=a[i];
        vector<tri>upds;//{j,k,delta}
        rep1(k,0,n) upds.push_back({x,k,lbit[k].query(x+1)});//对a[i]≥j,dp[a[i]][k]+=∑(j:0->a[i]){dp[j][k]}
        rep1(j,x+1,n) upds.push_back({j,x,hbit[j].query(x+1)});//对j>a[i]≥k,dp[j][a[i]]+=∑(k:0->a[i]){dp[j][k]}
        for(auto&[j,k,v]:upds){
            dp[j][k]=(dp[j][k]+v)%mod;
            hbit[j].update(k+1,v);
            lbit[k].update(j+1,v);
        }
    }
    int ans=0;
    rep1(j,0,n){
        rep1(k,0,j) ans=(ans+dp[j][k])%mod;
    }
    cout<<ans<<endl;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(TCASE) cin>>T;
    // init();
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/