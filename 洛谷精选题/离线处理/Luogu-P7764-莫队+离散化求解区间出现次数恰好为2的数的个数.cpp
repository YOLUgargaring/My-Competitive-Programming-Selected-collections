// Problem ID: Luogu P7764
// Problem Link: https://www.luogu.com.cn/problem/P7764
//KTN code
// #pragma GCC optimize("O3")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define endl '\n'
#define all(x) x.begin(),x.end()
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecgrid(type,name,row,col,val) vector<vector<type>>name(row,vector<type>(col,val))
#define vecube(type,name,row,col,height,val) vector<vector<vector<type>>>name \
                                            (row,vector<vector<type>>(col,vector<type>(height,val)))
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define coutfix(x) fixed<<setprecision(x)
#define fastIO ios::sync_with_stdio(0);cin.tie(nullptr);
using namespace std;

constexpr int MX=INT_MAX;
constexpr int MN=INT_MIN;
constexpr long long LMX=LLONG_MAX;
constexpr long long LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr long long BIG=1e18;
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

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

struct Policy{
    using Answer=int;
    vector<int>a;//原数组
    vector<int>cnt;//cnt[x]:x在当前区间出现的次数
    int ans=0;
    
    Policy(const vector<int>&a):a(a){
        cnt.assign(a.size(),0);
    }

    void add(int p){
        int x=a[p];
        if(cnt[x]==2) ans--;
        cnt[x]++;
        if(cnt[x]==2) ans++;
    }

    void del(int p){
        int x=a[p];
        if(cnt[x]==2) ans--;
        cnt[x]--;
        if(cnt[x]==2) ans++;
    }

    Answer getAnswer(){
        return ans;
    }
};

void ktn(){
    int n,m;
    cin>>n>>m;
    vector<int>a(n+1);
    rep(i,1,n) cin>>a[i];
    vector<int>b;
    rep(i,1,n) b.push_back(a[i]);
    sort(all(b));
    b.erase(unique(all(b)),b.end());
    rep(i,1,n) a[i]=lower_bound(all(b),a[i])-b.begin()+1;
    // rep(i,1,n) cout<<a[i]<<" ";
    Mo_Normal<Policy>mo(n,Policy(a));
    while(m--){
        int l,r;
        cin>>l>>r;
        mo.addQuery(l,r);
    }
    auto ans=mo.solve();
    for(int v:ans) cout<<v<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}