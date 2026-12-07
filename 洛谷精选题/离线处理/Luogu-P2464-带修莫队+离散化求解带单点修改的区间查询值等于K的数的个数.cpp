// Problem ID: Luogu P2464
// Problem Link: https://www.luogu.com.cn/problem/P2464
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

template<class Policy> struct Mo_Modifiable{//带修莫队框架模板
    using Answer=typename Policy::Answer;
    struct Query{//查询存储
        int l,r,id;//左右端点,查询编号
        int k;
        int t;//修改操作时间戳
    };
    struct Operation{//单点修改操作存储
        int p;//位置
        int val;//修改的值
    };
    int n,B;//序列长度,块的个数
    vector<Query>qry;
    vector<Operation>ops;
    Policy policy;//策略类

    // 构造函数,传入序列长度n和自定义维护策略
    explicit Mo_Modifiable(int n,Policy policy,int block_size=0):n(n),policy(move(policy)){
        B=block_size>0?block_size:max(1LL,(int)pow(n,2.0/3.0));
    }

    // 添加查询[l,r]
    void addQuery(int l,int r,int k){
        qry.push_back({l,r,k,(int)qry.size(),(int)ops.size()});
    }

    // 添加单点修改
    void addModify(int p,int x){
        ops.push_back({p,x});
    }

    // 处理所有查询,返回答案数组
    vector<Answer> solve(){
        // 按左块,右块,时间戳三关键字排序查询
        sort(qry.begin(),qry.end(),[&](const Query&a,const Query&b){
            int block_la=a.l/B,block_lb=b.l/B;
            if(block_la!=block_lb) return block_la<block_lb;
            int block_ra=a.r/B,block_rb=b.r/B;
            if(block_ra!=block_rb) return block_ra<block_rb;
            return a.t<b.t;
        });
        vector<Answer>ans(qry.size());
        int L=1,R=0,T=0;
        // 指针移动处理查询
        for(const auto&[l,r,k,id,t]:qry){
            // 区间扩展
            while(L>l) policy.add(--L);
            while(R<r) policy.add(++R);
            // 区间收缩
            while(L<l) policy.del(L++);
            while(R>r) policy.del(R--);
            // 时间前进执行修改
            while(T<t){
                auto&[p,val]=ops[T];
                policy.applyModify(p,val,L,R);
                T++;
            }
            // 时间回退撤销修改
            while(T>t){
                T--;
                auto&[p,val]=ops[T];
                policy.applyModify(p,val,L,R);
            }
            ans[id]=policy.getAnswer(k);
        }
        return ans;
    }
};

struct Policy{//P2464策略类
    using Answer=int;
    vector<int>a;//原数组
    vector<int>cnt;//cnt[x]:颜色x在当前区间出现的次数
    int ans=0;
    
    Policy(const vector<int>&a,int valueRange):a(a){
        cnt.assign(valueRange+1,0);
    }

    void add(int p){
        int x=a[p];
        cnt[x]++;
    }

    void del(int p){
        int x=a[p];
        cnt[x]--;
    }

    void applyModify(int &p,int &v,int L,int R){
        if(L<=p&&p<=R) del(p);
        swap(a[p],v);
        if(L<=p&&p<=R) add(p);
    }

    Answer getAnswer(int k){
        return cnt[k];
    }
};

void ktn(){
    int n,m;
    cin>>n>>m;
    vector<int>a(n+1);
    vector<pair<char,array<int,3>>>ops;
    vector<int>v;
    rep(i,1,n){
        cin>>a[i];
        v.push_back(a[i]);
    }
    rep(i,1,m){
        char op;
        int x,y,k;
        cin>>op;
        cin>>x>>y;
        if(op=='C'){
            ops.push_back({op,{x,y,0}});
            v.push_back(y);
        }
        else{
            cin>>k;
            ops.push_back({op,{x,y,k}});
            v.push_back(k);
        }
    }
    sort(all(v));
    v.erase(unique(all(v)),v.end());
    auto getID=[&](int x)->int {
        return ranges::lower_bound(v,x)-v.begin()+1;
    };
    rep(i,1,n) a[i]=getID(a[i]);
    Mo_Modifiable<Policy>mo(n,Policy(a,(int)v.size()));
    for(const auto&[op,par]:ops){
        const auto&[x,y,k]=par;
        if(op=='C') mo.addModify(x,getID(y));
        else mo.addQuery(x,y,getID(k));
    }
    auto ans=mo.solve();
    for(const auto&v:ans) cout<<v<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}