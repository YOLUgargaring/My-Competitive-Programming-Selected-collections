/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2300 | CLIST: NaN */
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

constexpr int N=400010;

int n,q;
vector<int>tr[N];
int son[N];//子树的大小
int wet[N];//以该节点为根的子树的重量
int upwet[N];//以该节点为根的子树的上半部分重量
bool ans[N];

void dfs(int u,int fa){
    son[u]=1;
    for(int v:tr[u]){//计算子树大小和重量
        if(v==fa) continue;
        dfs(v,u);
        son[u]+=son[v];
        son[v]<=n/2?wet[u]=max(wet[u],son[v]):wet[u]=max(wet[u],wet[v]);
    }
}

void tdfs(int u,int fa){
    bool f=true;//能否成为重心
    int up=n-son[u];
    if(up>n/2){
        if(up-upwet[u]>n/2) f=false;
    }
    for(int v:tr[u]){//向下检查子树是否超过n/2
        if(v==fa) continue;
        if(son[v]>n/2){
            if(son[v]-wet[v]>n/2) f=false;
        }
    }
    ans[u]=f;
    //向下传递upwet,只找最大的两个重量
    vector<pii>cut;
    for(int v:tr[u]){//向下传递upwet
        if(v==fa) continue;
        int val=(son[v]<=n/2)?son[v]:wet[v];
        cut.push_back({val,v});
    }
    cut.push_back({upwet[u],0});
    sort(all(cut),greater<pii>());//按重量排序
    for(int v:tr[u]){
        if(v==fa) continue;
        int ups=n-son[v];
        if(ups<=n/2) upwet[v]=ups;
        else{
            for(auto [val,id]:cut){//除了v以外的最大重量
                if(id==v) continue;
                upwet[v]=max(upwet[v],val);
                break;
            }
        }
        tdfs(v,u);
    }
}

/*=============...solving...=============*/
void solve(){
    cin>>n;
    int m=n-1;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    dfs(1,0);
    upwet[1]=0;
    tdfs(1,0);
    for(int i=1;i<=n;i++) cout<<ans[i]<<" ";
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