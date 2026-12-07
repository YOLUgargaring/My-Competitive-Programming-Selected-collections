/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2500 | CLIST: 2481 */
#include<bits/stdc++.h>
// #define int long long int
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

const int N=1000005;
const int MAXN=1000000;

struct node{//主席树
    i32 l,r;
}tree[N*22];

int root[N];
int ans[N];
int pa[N];//记录父节点
int jump[N];//记录树上跳跃指针
int dep[N];
int cnt=0;
int stcnt=0;

int update(int pre,int l,int r,int p){
    int rt=++cnt;
    tree[rt]=tree[pre]; 
    if(l==r) return rt;
    int m=(l+r)>>1;
    if(p<=m) tree[rt].l=update(tree[pre].l,l,m,p);
    else tree[rt].r=update(tree[pre].r,m+1,r,p);
    return rt;
}

bool query(int rt,int l,int r,int p){
    if(!rt) return false;
    if(l==r) return true;
    int m=(l+r)>>1;
    if(p<=m) return query(tree[rt].l,l,m,p);
    else return query(tree[rt].r,m+1,r,p);
}

/*=============...solving...=============*/
void solve(){
    int q;
    cin>>q;
    int cur=0;
    vector<int>h;
    h.push_back(0);
    while(q--){
        char op;
        cin>>op;
        if(op=='+'){
            int x;
            cin>>x;
            stcnt++;
            int u=stcnt;
            pa[u]=cur;
            dep[u]=dep[cur]+1;
            //LCA倍增优化:树上指针跳跃
            if(dep[cur]-dep[jump[cur]]==dep[jump[cur]]-dep[jump[jump[cur]]]) jump[u]=jump[jump[cur]];
            else jump[u]=cur; 
            if(!query(root[cur],1,MAXN,x)){
                ans[u]=ans[cur]+1;
                root[u]=update(root[cur],1,MAXN,x);
            }
            else{
                ans[u]=ans[cur];
                root[u]=root[cur];
            }
            cur=u;
            h.push_back(cur);
        }
        else if(op=='-'){
            int k;
            cin>>k;
            int target=dep[cur]-k;
            int t=cur;
            while(dep[t]>target){
                if(dep[jump[t]]>=target) t=jump[t];
                else t=pa[t];
            }
            cur=t;
            h.push_back(cur);
        }
        else if(op=='!'){
            h.pop_back();
            cur=h.back();
        }
        else if(op=='?'){
            cout<<ans[cur]<<endl;
            // cout.flush();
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