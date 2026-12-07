// Problem ID: Luogu P1637
// Problem Link: https://www.luogu.com.cn/problem/P1637
//KTN code
// #pragma GCC optimize("O3")
#include<bits/stdc++.h>
#define int long long int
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

class FwTree{
private:
    int n;
    vector<int>tree;
    int model;//取1:区间和; 取2:区间异或; 取3:区间max
    static int lowbit(int x){return x&(-x);}

public:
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

    FwTree(const vector<int>&a,int md){//根据1-based原数组直接建立树状数组
        model=md;
        build(a);
    }

    void build(const vector<int>&a){//使用1-based原数组重新建树
        n=a.size()-1;
        tree.assign(n+1,0);
        for(int i=1;i<=n;i++){
            int parent=i+lowbit(i);
            if(model==1){
                tree[i]+=a[i];
                if(parent<=n) tree[parent]+=tree[i];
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
            if(model==1) tree[i]+=d;
            else if(model==2) tree[i]^=d;
            else if(model==3) tree[i]=max(tree[i],d);
        }
    }

    int query(int p){//前缀查询,1-based
        int s=0;
        for(int i=p;i>0;i-=lowbit(i)){
            if(model==1) s+=tree[i];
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
        else if(model==1) res=query(r)-query(l-1);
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

void ktn(){
    // 对于序列中的一个数,其对三元上升子序列的总数贡献为其前面比它小的数个数与其后面比它大的数个数的乘积
    // 设L[i]为满足a[j]<a[i]且1<=j<i的j个数,R[i]为满足a[j]>a[i]且i<j<=n的j个数,则ans=∑(i:1->n){L[i]*R[i]}
    // 关键在于维护L[i]和R[i],考虑采用值域树状数组得出
    // 得出L[]时顺序插入原数组数值,a[i]单点更新+1,对应L[i]为[1,a[i]-1]的值的和
    // 得出R[]时倒序插入原数组数值,a[i]单点更新+1,对应R[i]为[a[i]+1,N]的值的和
    int n;
    cin>>n;
    vector<int>a(n+1);
    rep(i,1,n) cin>>a[i];
    static int N=100010;
    FwTree Tl(N,1);
    FwTree Tr(N,1);
    vector<int>L(n+1);
    vector<int>R(n+1);
    rep(i,1,n){
        L[i]=Tl.query(a[i]-1);
        Tl.update(a[i],1);
    }
    irep(i,n,1){
        R[i]=Tr.query(a[i]+1,N);
        Tr.update(a[i],1);
    }
    int ans=0;
    rep(i,1,n) ans+=L[i]*R[i];
    cout<<ans;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}