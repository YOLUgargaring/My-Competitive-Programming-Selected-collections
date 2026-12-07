/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 2300 | CLIST: NaN */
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
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

typedef struct node{
    int data=0;
    int mx=0;
};

void pushup(vector<node>&tree,int root){
    tree[root].data=tree[root*2].data+tree[root*2+1].data;
    tree[root].mx=max(tree[root*2].mx,tree[root*2+1].mx);
}//合并子树信息

void buildS(vector<int>&data,vector<node>&tree,int root,int l,int r){
    if(l==r){
        tree[root].data=data[l];//递归至叶节点终止
        tree[root].mx=data[l];
        return;
    }
    int m=l+(r-l)/2;
    buildS(data,tree,2*root,l,m);//左子树
    buildS(data,tree,2*root+1,m+1,r);//右子树
    pushup(tree,root);
}

int query(vector<node>&tree,int root,int l,int r,int ql,int qr){
    if(ql>r||qr<l) return 0;
    if(ql<=l&&qr>=r) return tree[root].data;//当前区间包含于查询区间，返回结果
    int m=l+(r-l)/2;
    return query(tree,2*root,l,m,ql,qr)+query(tree,2*root+1,m+1,r,ql,qr);
}

void update1(vector<node>&tree,int root,int l,int r,int p,int v){//单点更新
    if(l==r){
        tree[root].data=v;
        tree[root].mx=v;
        return;
    }
    int m=l+(r-l)/2;
    if(p<=m) update1(tree,2*root,l,m,p,v);
    else update1(tree,2*root+1,m+1,r,p,v);
    pushup(tree,root);
}

void updataMod(vector<node>&tree,int root,int l,int r,int ul,int ur,int v){//区间取模
    if(ul>r||ur<l||tree[root].mx<v) return;
    if(l==r){
        tree[root].data%=v;
        tree[root].mx%=v;
        return;
    }
    int m=l+(r-l)/2;
    updataMod(tree,2*root,l,m,ul,ur,v);
    updataMod(tree,2*root+1,m+1,r,ul,ur,v);
    pushup(tree,root);
}

/*=============...solving...=============*/
void solve(){
    int n,q;
    cin>>n>>q;
    vector<int>a(n+1);
    vector<node>tree((n+1)<<2);
    for(int i=1;i<=n;i++) cin>>a[i];
    buildS(a,tree,1,1,n);
    while(q--){
        int op,l,r,v,k;
        cin>>op;
        if(op==1){
            cin>>l>>r;
            cout<<query(tree,1,1,n,l,r)<<endl;
        }
        else if(op==2){
            cin>>l>>r>>v;
            updataMod(tree,1,1,n,l,r,v);
        }
        else if(op==3){
            cin>>k>>v;
            update1(tree,1,1,n,k,v);
        }
    }
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    //cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/