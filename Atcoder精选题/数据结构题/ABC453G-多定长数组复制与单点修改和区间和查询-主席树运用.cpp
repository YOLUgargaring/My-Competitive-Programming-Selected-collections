/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1700 | CLIST: 1675 */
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

const int N=200010;

struct node{
    int l,r;//左右子节点编号
    int data;//所维护的信息,区间和/次数/最值等,此题为区间和
}tree[N*80];//NlogN空间

int root[N];//每个版本根节点编号
int cnt=0;//动态开点数

int build(int l,int r){
    int rt=cnt++;
    tree[rt].data=0;
    if(l==r) return rt;
    int m=(l+r)>>1;
    tree[rt].l=build(l,m);
    tree[rt].r=build(m+1,r);
    return rt;
}

int update(int pre,int l,int r,int p,int v){//pre:前一个版本节点编号，p:修改位置，v:赋值
    int rt=cnt++;
    tree[rt]=tree[pre]; 
    if(l==r){
        tree[rt].data=v;
        return rt;
    }
    int m=(l+r)>>1;
    if(p<=m) tree[rt].l=update(tree[pre].l,l,m,p,v);
    else tree[rt].r=update(tree[pre].r,m+1,r,p,v);
    tree[rt].data=tree[tree[rt].l].data+tree[tree[rt].r].data;//pushup
    return rt;
}//可持久化更新，返回新版本的根节点

int query(int rt,int l,int r,int ql,int qr){//区间和查询
    if(!rt) return 0;
    if(ql<=l&&qr>=r) return tree[rt].data;
    int m=(l+r)>>1;
    int res=0;
    if(ql<=m) res+=query(tree[rt].l,l,m,ql,qr);
    if(qr>m) res+=query(tree[rt].r,m+1,r,ql,qr);
    return res;
}

/*=============...solving...=============*/
void solve(){
    int n,m,q;
    cin>>n>>m>>q;
    root[0]=build(1,m);
    for(int i=1;i<=n;i++) root[i]=root[0];//所有序列共用同一个全为0的根
    while(q--){
        int op,x,y,z,l,r;
        cin>>op;
        if(op==1){//Ax=Ay
            cin>>x>>y;
            root[x]=root[y];
        }
        else if(op==2){//A[x][y]=z
            cin>>x>>y>>z;
            root[x]=update(root[x],1,m,y,z);
        }
        else if(op==3){//sum of A[x][l...r]
            cin>>x>>l>>r;
            int ans=query(root[x],1,m,l,r);
            cout<<ans<<endl;
        }
    }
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