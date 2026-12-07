/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 1800 | CLIST: 1802 */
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
    int lazy=0;
};

int query(vector<node>&tree,int root,int l,int r,int ql,int qr){
    if(ql>r||qr<l) return 0;
    if(ql<=l&&qr>=r) return tree[root].data;//当前区间包含于查询区间，返回结果
    int m=l+(r-l)/2;
    // pushdown(tree,root,l,r);//处理未更新的懒标记
    int lS=query(tree,2*root,l,m,ql,qr);//查询左子树待求值
    int rS=query(tree,2*root+1,m+1,r,ql,qr);//查询右子树待求值
    return lS+rS;//返回左右子树的元素值之和, 根据求区间和或区间最值可进行修改
}

void update1(vector<node>&tree,int root,int l,int r,int p,int v){//单点更新
    if(l==r){
        tree[root].data+=v;
        // tree[root].lazy=0;
        return;
    }
    int m=l+(r-l)/2;
    // pushdown(tree,root,l,r);//处理未更新的懒标记
    if(p<=m) update1(tree,2*root,l,m,p,v);
    else update1(tree,2*root+1,m+1,r,p,v);
    tree[root].data=tree[2*root].data+tree[2*root+1].data;//更新当前节点，根据求区间和或区间最值可进行修改
}

/*=============...solving...=============*/
void solve(){
    int n,t;
    cin>>n>>t;
    vector<int>a(n+1);
    vector<int>s(n+1);
    vector<int>val;//离散化数组
    val.push_back(0);//s[0]=0
    for(int i=1;i<=n;i++){
        cin>>a[i];
        s[i]=s[i-1]+a[i];
        val.push_back(s[i]);
        val.push_back(s[i]-t);
    }
    sort(all(val));
    val.erase(unique(all(val)),val.end());//离散化
    int m=val.size();
    vector<node>tree((m+1)<<2);//Segment Tree
    auto vid=[&](int x){return lower_bound(all(val),x)-val.begin()+1;};//get the x's idx in val
    int ans=0;
    update1(tree,1,1,m,vid(0),1);//s[0]=0
    //find all s[j]:s[j]>s[i]-t
    for(int i=1;i<=n;i++){
        int ql=vid(s[i]-t)+1;
        int qr=m;
        if(ql<=qr) ans+=query(tree,1,1,m,ql,qr);
        update1(tree,1,1,m,vid(s[i]),1);
    }
    cout<<ans;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T;
    //cin>>T;
	  T=1;
	  while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/