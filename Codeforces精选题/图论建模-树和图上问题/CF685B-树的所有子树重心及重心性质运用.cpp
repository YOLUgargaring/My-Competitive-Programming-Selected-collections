/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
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

constexpr int N=300010;

int n,q;
vector<int>tr[N];
int fa[N];//该节点的父节点
int son[N];//子树的大小
int wet[N];//以该节点为根的子树的重量
int ans[N];//以该节点为根的子树的重心

void dfs(int u){
    son[u]=1;
    ans[u]=u;//初始重心为自身
    for(int v:tr[u]){//计算子树大小和重量
        dfs(v);
        son[u]+=son[v];
        wet[u]=max(wet[u],son[v]);
    }
    for(int v:tr[u]){//找子树的重心
        int c=ans[v];
        while(c!=u){//向上调整直至父节点
            if(max(wet[c],son[u]-son[c])<=son[u]/2){//重心判断
                ans[u]=c;
                break;
            }
            else c=fa[c];
        }
    }
}

/*=============...solving...=============*/
void solve(){
    cin>>n>>q;
    for(int i=2;i<=n;i++){
        cin>>fa[i];
        tr[fa[i]].push_back(i);
    }
    dfs(1);
    while(q--){
        int u;
        cin>>u;
        cout<<ans[u]<<endl;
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