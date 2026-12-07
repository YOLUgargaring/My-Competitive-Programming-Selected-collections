/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: Luogu紫 | CLIST: NaN */
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define td third
#define prque priority_queue 
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define MX LLONG_MAX
#define MN LLONG_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

typedef struct node{//吉司机线段树变量复用版
    int sum;//区间和
    int mx;//最值
    int tmx;//次最值
    int hmx;//历史最值
    int mxcnt;//最值个数
    int mlz;//加法懒标记
    int lz;//覆盖懒标记
    int hmlz;//历史最大加法标记
    int hlz;//历史最大覆盖标记
};

int n,m;
vector<node>tree;
vector<int>a;//写在全局方便后续函数写
// x<<1 = x*2, x<<1|1 = x*2+1

void pushup(int rt){
    tree[rt].mx=max(tree[rt<<1].mx,tree[rt<<1|1].mx);
    tree[rt].hmx=max(tree[rt<<1].hmx,tree[rt<<1|1].hmx);
}

void updateAdd(int rt,int v,int hv){
    tree[rt].hmx=max(tree[rt].hmx,tree[rt].mx+hv);
    tree[rt].mx+=v;
    if(tree[rt].lz==MN){
        tree[rt].hmlz=max(tree[rt].hmlz,tree[rt].mlz+hv);
        tree[rt].mlz+=v;
    }
    else{
        tree[rt].hlz=max(tree[rt].hlz,tree[rt].lz+hv);
        tree[rt].lz+=v;
    }
}

void updateCov(int rt,int v,int hv){
    tree[rt].hmx=max(tree[rt].hmx,hv);
    tree[rt].mx=v;
    tree[rt].hlz=max(tree[rt].hlz,hv);
    tree[rt].lz=v;
}

void pushdown(int rt,int l,int r){
    updateAdd(rt<<1,tree[rt].mlz,tree[rt].hmlz);
    updateAdd(rt<<1|1,tree[rt].mlz,tree[rt].hmlz);
    tree[rt].mlz=tree[rt].hmlz=0;
    if(tree[rt].lz!=MN||tree[rt].hlz!=MN){
        updateCov(rt<<1,tree[rt].lz,tree[rt].hlz);
        updateCov(rt<<1|1,tree[rt].lz,tree[rt].hlz);
        tree[rt].lz=tree[rt].hlz=MN;
    }
}

void build(int rt,int l,int r){
    tree[rt].mlz=tree[rt].hmlz=0;
    tree[rt].lz=tree[rt].hlz=MN;
    if(l==r){
        tree[rt].mx=tree[rt].hmx=a[l];
        return;
    }
    int md=(l+r)>>1;
    build(rt<<1,l,md);
    build(rt<<1|1,md+1,r);
    pushup(rt);
}

void lrsum(int rt,int l,int r,int ql,int qr,int v){
    if(ql<=l&&r<=qr) {
        updateAdd(rt,v,max(0LL,v));
        return;
    }
    pushdown(rt,l,r);
    int md=(l+r)>>1;
    if(ql<=md) lrsum(rt<<1,l,md,ql,qr,v);
    if(qr>md) lrsum(rt<<1|1,md+1,r,ql,qr,v);
    pushup(rt);
}//1 区间加

void lrbev(int rt,int l,int r,int ql,int qr,int v){
    if(ql<=l&&r<=qr){
        updateCov(rt,v,v);
        return;
    }
    pushdown(rt,l,r);
    int md=(l+r)>>1;
    if(ql<=md) lrbev(rt<<1,l,md,ql,qr,v);
    if(qr>md) lrbev(rt<<1|1,md+1,r,ql,qr,v);
    pushup(rt);
}//2 区间变成v

int querymax(int rt,int l,int r,int ql,int qr){
    if(ql<=l&&qr>=r) return tree[rt].mx;
    pushdown(rt,l,r);
    int md=(l+r)>>1;
    int res=MN;
    if(ql<=md) res=max(res,querymax(rt<<1,l,md,ql,qr));
    if(qr>md) res=max(res,querymax(rt<<1|1,md+1,r,ql,qr));
    return res;
}//4 查询区间最值

int queryhmax(int rt,int l,int r,int ql,int qr){
    if(ql<=l&&qr>=r) return tree[rt].hmx;
    pushdown(rt,l,r);
    int md=(l+r)>>1;
    int res=MN;
    if(ql<=md) res=max(res,queryhmax(rt<<1,l,md,ql,qr));
    if(qr>md) res=max(res,queryhmax(rt<<1|1,md+1,r,ql,qr));
    return res;
}//5 查询区间历史最值

void solve(){
    cin>>n;
    a.assign(n+1,0);
    tree.assign(n<<2|1,node());
    for(int i=1;i<=n;i++) cin>>a[i];
    build(1,1,n);
    if(!(cin>>m)) return;
    int l,r,v;
    char op;
    for(int i=1;i<=m;i++){
        cin>>op>>l>>r;
        if(op=='P'){
            cin>>v;
            lrsum(1,1,n,l,r,v);
        }
        else if(op=='C'){
            cin>>v;
            lrbev(1,1,n,l,r,v);
        }
        else if(op=='Q') cout<<querymax(1,1,n,l,r)<<endl;
        else if(op=='A') cout<<queryhmax(1,1,n,l,r)<<endl;
    }
} 

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    solve();
    return 0;
}
/*Coding by YOLU_gargaring*/