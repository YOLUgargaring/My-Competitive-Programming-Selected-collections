/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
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

constexpr int N=3e5+10;
constexpr int M=6e5+10;//2N-1
constexpr int J=21;//logN
int n,m,s;//节点数/询问数/根节点
vector<int>tr[N];
int dfn[M];//欧拉序
int tot;
int dep[M];
int pos[N];//每个节点首次出现的位置
int ST[M][J];
int logn[M];

int mindep(int p1,int p2){
    return dep[p1]<dep[p2]?p1:p2;
}

void dfs(int u,int fa,int d){
    pos[u]=tot;
    dfn[tot]=u;
    dep[tot]=d;
    tot++;
    for(int v:tr[u]){
        if(v==fa) continue;
        dfs(v,u,d+1);
        dfn[tot]=u;
        dep[tot]=d;
        tot++;
    }
}

void STbuild(){
    logn[1]=0;
	logn[2]=1;
	for(int i=3;i<=tot;i++) logn[i]=logn[i/2]+1;
    for(int i=0;i<=tot;i++) ST[i][0]=i;
    for(int j=1;(1<<j)<=tot;j++){
		for(int i=0;i+(1<<j)-1<tot;i++){
			ST[i][j]=mindep(ST[i][j-1],ST[i+(1<<(j-1))][j-1]);
		}
	}
}

int rmq(int l,int r){
    int k=logn[r-l+1];
	return mindep(ST[l][k],ST[r-(1<<k)+1][k]);
}

int LCA(int u,int v){
    int l=pos[u];
    int r=pos[v];
    if(l>r) swap(l,r);
    int p=rmq(l,r);
    return dfn[p];
}

/*=============...solving...=============*/
void solve(){
    //DFS序列p合法条件: 任意i∈[2,n],都有LCA(p[i-1],p[i])=fa[p[i]]
    cin>>n>>m;
    s=1;
    for(int i=1;i<=n;i++) tr[i].clear();
    vector<int>fa(n+1,0);
    for(int i=2;i<=n;i++){
        cin>>fa[i];
        tr[fa[i]].push_back(i);
        tr[i].push_back(fa[i]);
    }
    vector<int>p(n+1);
    for(int i=1;i<=n;i++) cin>>p[i];
    tot=0;
    dfs(s,0,1);
    STbuild();
    auto chk=[&](int i){
        if(i==1) return p[1]==1?0:1;
        if(i>1&&i<=n) return LCA(p[i-1],p[i])==fa[p[i]]?0:1;
        return 0;
    };//判断点i处是否满足DFS序关系
    int badp=0;//不满足DFS序的坏点数
    for(int i=1;i<=n;i++) badp+=chk(i);
    while(m--){
        int x,y;
        cin>>x>>y;
        set<int>effc;//交换后受影响的索引,只统计受影响的点降低时间复杂度
        effc.insert(1);//根节点可能也受影响
        effc.insert(x);
        effc.insert(y);
        if(x+1<=n) effc.insert(x+1);
        if(y+1<=n) effc.insert(y+1);
        for(int i:effc) badp-=chk(i);
        swap(p[x],p[y]);
        for(int i:effc) badp+=chk(i);//交换前减去坏点贡献交换后再加上坏点贡献,无坏点则满足DFS序
        badp==0?cout<<"YES"<<endl:cout<<"NO"<<endl;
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