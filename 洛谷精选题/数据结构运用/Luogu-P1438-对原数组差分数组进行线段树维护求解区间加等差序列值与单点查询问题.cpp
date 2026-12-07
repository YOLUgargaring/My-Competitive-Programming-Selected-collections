// Problem ID: Luogu P1438
// Problem Link: https://www.luogu.com.cn/problem/P1438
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

struct SegmentTree{//懒标记线段树(区间加,查询区间和)
    struct node{
        int data=0;
        int lazy=0;//懒标记
    };
    int n;
    vector<node>tree;
    SegmentTree(int n):n(n),tree((n+1)<<2){}

    void buildS(vector<int>&data,vector<node>&tree,int root,int l,int r){
        if(l==r){
            tree[root].data=data[l];//递归至叶节点终止
            return;
        }
        int m=l+(r-l)/2;
        buildS(data,tree,2*root,l,m);//左子树
        buildS(data,tree,2*root+1,m+1,r);//右子树
        tree[root].data=tree[2*root].data+tree[2*root+1].data;//更新当前节点，根据求区间和或区间最值可进行修改
    }
    void buildS(vector<int>&data){buildS(data,tree,1,1,n);}//对外接口,无需传入根节点和区间

    void pushdown(vector<node>&tree,int root,int l,int r){//注：区间和问题懒标记累加，区间覆盖问题懒标记直接赋值
        if(tree[root].lazy!=0){//当前节点懒标记大于0，代表左右俩节点未更新，下放懒标记至子树根节点的值和懒标记值
            int m=l+(r-l)/2;
            tree[2*root].data+=tree[root].lazy*(m-l+1);//查询区间和功能需乘以区间长度
            tree[2*root].lazy+=tree[root].lazy;
            tree[2*root+1].data+=tree[root].lazy*(r-m);
            tree[2*root+1].lazy+=tree[root].lazy;
            tree[root].lazy=0;//下放后自身懒标记清零
        }
    }

    int query(vector<node>&tree,int root,int l,int r,int ql,int qr){
        if(ql>r||qr<l) return 0;
        if(ql<=l&&qr>=r) return tree[root].data;//当前区间包含于查询区间，返回结果
        int m=l+(r-l)/2;
        pushdown(tree,root,l,r);//处理未更新的懒标记
        int lS=query(tree,2*root,l,m,ql,qr);//查询左子树待求值
        int rS=query(tree,2*root+1,m+1,r,ql,qr);//查询右子树待求值
        return lS+rS;//返回左右子树的元素值之和, 根据求区间和或区间最值可进行修改
    }
    int query(int ql,int qr){return query(tree,1,1,n,ql,qr);}//对外接口

    void update1(vector<node>&tree,int root,int l,int r,int p,int v){//单点更新
        if(l==r){
            tree[root].data=v;
            tree[root].lazy=0;
            return;
        }
        int m=l+(r-l)/2;
        pushdown(tree,root,l,r);//处理未更新的懒标记
        if(p<=m) update1(tree,2*root,l,m,p,v);
        else update1(tree,2*root+1,m+1,r,p,v);
        tree[root].data=tree[2*root].data+tree[2*root+1].data;//更新当前节点，根据求区间和或区间最值可进行修改
    }
    void update1(int p,int v){update1(tree,1,1,n,p,v);}//对外接口

    void updateR(vector<node>&tree,int root,int l,int r,int ul,int ur,int v){
        if(ul>r||ur<l) return;
        if(ul<=l&&ur>=r){
            tree[root].data+=v*(r-l+1);//查询和的功能需乘以区间长度
            tree[root].lazy+=v;
            return;
        }
        int m=l+(r-l)/2;
        pushdown(tree,root,l,r);//处理未更新的懒标记
        updateR(tree,2*root,l,m,ul,ur,v);
        updateR(tree,2*root+1,m+1,r,ul,ur,v);
        tree[root].data=tree[2*root].data+tree[2*root+1].data;//更新当前节点，根据求区间和或区间最值可进行修改
    }
    void updateR(int ul,int ur,int v){updateR(tree,1,1,n,ul,ur,v);}//对外接口
};

void ktn(){
    // 对于原序列的一个区间[l,r+1]={a[l],a[l+1]...a[r+1]},若其在[l,r]上加上一个首项为s,公差为d,末项为e的等差数列
    // 即在[l,r]上加{s,s+d,s+2d...e},加上后[l,r+1]变为{a[l]+s,a[l+1]+s+d,a[l+2]+s+2d...a[r]+e,a[r+1]}
    // 对[l,r+1]做差分得[l,r+1]的差分数组为{s,d,d...d,a[r+1]-e}
    // 所以可考虑在差分序列dif[]上加做区间加等差序列
    // 即dif[]的区间[l,r]上加一个等差序列的值时,dif[l]加s,dif[l+1]~dif[r]加d,dif[r+1]减e
    // 单点查询原数组第p个数的值时,对dif求前缀和∑(i∈[:p])(dif[i])即为第p个数的值 -> 含区间加,区间和查询,线段树求解
    int n,m;
    cin>>n>>m;
    vector<int>a(n+1);
    vector<int>dif(n+2);
    rep(i,1,n) cin>>a[i];
    irep(i,n,1) dif[i]=a[i]-a[i-1];
    SegmentTree seg(n+1);
    seg.buildS(dif);
    while(m--){
        int op;
        cin>>op;
        if(op==1){
            int l,r,s,d;
            cin>>l>>r>>s>>d;
            int e=s+(r-l)*d;
            seg.updateR(l,l,s);
            seg.updateR(l+1,r,d);
            seg.updateR(r+1,r+1,-e);
        }
        else if(op==2){
            int p;
            cin>>p;
            cout<<seg.query(1,p)<<endl;
        }
    }
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}