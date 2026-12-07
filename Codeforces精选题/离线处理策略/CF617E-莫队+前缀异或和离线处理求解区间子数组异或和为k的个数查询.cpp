/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: CF 617 E | Problem Link: https://codeforces.com/problemset/problem/617/E  */
/* Frist Meet Time:  2026-11-17 19:33:54 */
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
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

template<class Policy> struct Mo_Normal{//普通莫队框架模板
    using Answer=typename Policy::Answer;
    struct Query{//查询存储
        int l,r,id;
    };
    int n,B;//序列长度,块的个数
    vector<Query>qry;
    Policy policy;//策略类

    // 构造函数,传入序列长度n和自定义维护策略
    explicit Mo_Normal(int n,Policy policy,int block_size=0):n(n),policy(move(policy)){
        B=block_size>0?block_size:max(1LL,(int)sqrt(n));
    }

    // 添加查询[l,r]
    void addQuery(int l,int r){
        qry.push_back({l,r,(int)qry.size()});
    }

    // 处理所有查询,返回答案数组
    vector<Answer> solve(){
        // 奇偶优化分块排序查询
        sort(qry.begin(),qry.end(),[&](const Query&a,const Query&b){
            int block_a=a.l/B,block_b=b.l/B;
            if(block_a!=block_b) return block_a<block_b;
            return (block_a&1)?(a.r>b.r):(a.r<b.r);
        });
        vector<Answer>ans(qry.size());
        int L=1,R=0;
        // 指针移动处理查询
        for(const auto&[l,r,id]:qry){
            // 区间扩展
            while(L>l) policy.add(--L);
            while(R<r) policy.add(++R);
            // 区间收缩
            while(L<l) policy.del(L++);
            while(R>r) policy.del(R--);
            ans[id]=policy.getAnswer();
        }
        return ans;
    }
};

struct Policy{//CF617E策略类
    // 对于异或前缀和pre[i]=a[1] xor a[2] xor...xor a[i],区间异或和XOR(l,r)=pre[l-1] xor pre[r]
    // 对于区间异或和为k的[l,r]需要满足pre[l-1] xor pre[r]=k,即pre[l-1]=pre[r] xor k
    // 对于一个前缀异或和为x的位置i-1,与其能构成合法子数组的另一个位置j的前缀异或值需为x xor k
    // [l,r]对应前缀异或数组的i-1和j,所以对于1-based莫队,调整pre[i]=XOR(1,i-1),pre[1]=0,原查询插入改为(l,r+1)
    // 考虑维护前缀异或值的加入与删除
    // 当区间加入一个位置即加入一个前缀异或和x时,要让其与另一个前缀异或和y形成合法下标配对需满足x xor y=k
    // 对于当前区间,满足要求的y的个数为cnt[x xor k],因此答案增加cnt[x xor k]
    // 当区间删除一个位置即删除一个前缀异或和x时,可完成合法配对的y也随之减少cnt[x xor k],答案减少cnt[x xor k]

    const static int N=(1LL<<20);
    using Answer=int;
    vector<int>a;//原数组
    vector<int>cnt;//cnt[x]:当前区间中前缀异或和为x的下标个数
    vector<int>pre;//pre[i]: a[:i]的前缀异或值
    int k;
    int ans=0;//当前区间中,满足前缀异或和异或结果为k的(i,j)数量
    
    Policy(const vector<int>&a,int k):a(a),k(k){
        cnt.assign(N,0);
        pre.assign(a.size()+1,0);
        for(int i=2;i<pre.size();i++) pre[i]=pre[i-1]^a[i-1];
    }

    void add(int p){
        int x=pre[p];
        ans+=cnt[x^k];
        cnt[x]++;
    }

    void del(int p){
        int x=pre[p];
        cnt[x]--;
        ans-=cnt[x^k];
    }

    Answer getAnswer(){
        return ans;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m,k;
    cin>>n>>m>>k;
    vector<int>a(n+1);
    rep1(i,1,n) cin>>a[i];
    Mo_Normal<Policy>mo(n+1,Policy(a,k));
    while(m--){
        int l,r;
        cin>>l>>r;
        mo.addQuery(l,r+1);
    }
    auto ans=mo.solve();
    for(int v:ans) cout<<v<<endl;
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