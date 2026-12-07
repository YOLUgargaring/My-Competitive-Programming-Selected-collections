/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1700 | CLIST: NaN */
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

const int N=100010;

int n;
vector<int>tr[N];
int son[N];//子树的大小
int wet[N];//以该节点为根的子树的重量
int mnwet;
vector<int>c;//整颗树的重心,不超过两个

void dfs(int u,int fa){
    son[u]=1;
    wet[u]=0;
    for(int v:tr[u]){//计算子树大小和重量
        if(v==fa) continue;
        dfs(v,u);
        son[u]+=son[v];
        wet[u]=max(wet[u],son[v]);
    }
    wet[u]=max(wet[u],n-son[u]);
    if(wet[u]<mnwet){
        mnwet=wet[u];
        c.clear();
        c.push_back(u);
    }
    else if(wet[u]==mnwet) c.push_back(u);
}

/*=============...solving...=============*/
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) tr[i].clear();//多测清除
    c.clear();
    mnwet=MX;
    for(int i=1;i<=n-1;i++){
        int u,v;
        cin>>u>>v;
        tr[u].push_back(v);
        tr[v].push_back(u);   
    }
    dfs(1,0);
    if(c.size()==1){
        int u=1;
        int v=tr[1][0];//
        cout<<u<<" "<<v<<endl;
        cout<<u<<" "<<v<<endl;
    }
    else{
        int c1=c[0],c2=c[1];
        int leaf=-1;
        for(int v:tr[c1]){
            if(v!=c2){
                leaf=v;
                break;
            }
        }
        cout<<c1<<" "<<leaf<<endl;//把c1-leaf断开
        cout<<leaf<<" "<<c2<<endl;//把leaf-c2连接
    }
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/