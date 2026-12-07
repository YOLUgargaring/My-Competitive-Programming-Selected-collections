/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2400 | CLIST: NaN */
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
#define rall(x) x.rbegin(),x.rend()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

constexpr int N=200010;

int n;
int c;//第一次DFS到的最深点
int d[N];
vector<int>tree[N];
int disA[N],disB[N];//所有点到A的距离和所有点到B的距离
int deg[N];
bool ond[N];//是否为直径上的点

void dfs(int u,int fa){
    for(int v:tree[u]){
        if(v==fa) continue;
        d[v]=d[u]+1;
        if(d[v]>d[c]) c=v;
        dfs(v,u);
    }
}

/*=============...solving...=============*/
void solve(){
    cin>>n;
    int m=n-1;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        tree[u].push_back(v);
        tree[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }
    //三次DFS求树的直径和所有点到A,B的距离,直径端点为A和B
    d[1]=0;
    c=1;
    dfs(1,0);//找从1出发的最远点A
    int A=c;
    for(int i=1;i<=n;i++) d[i]=0;
    d[A]=0;
    c=A;
    dfs(A,0);//找从A出发的最远点B
    for(int i=1;i<=n;i++) disA[i]=d[i];//所有点到A的距离
    int B=c;
    int dia=disA[B];//直径长度
    for(int i=1;i<=n;i++) d[i]=0;
    d[B]=0;
    dfs(B,0);
    for(int i=1;i<=n;i++) disB[i]=d[i];//所有点到B的距离
    int ans=0;
    vector<tri>op;
    queue<int>q;
    for(int i=1;i<=n;i++){
        if(disA[i]+disB[i]==dia) ond[i]=true;
        else if(deg[i]==1) q.push(i);//不在直径上且为叶子节点   
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        if(ond[u]) continue;//在直径上不处理
        if(disA[u]>disB[u]){//选择远的直径端点
            ans+=disA[u];
            op.push_back({A,u,u});
        }
        else {
            ans+=disB[u];
            op.push_back({B,u,u});
        }
        for(int v:tree[u]){
            deg[v]--;
            if(deg[v]==1&&!ond[v]) q.push(v);//v变成叶子节点且不在直径上入队
        }
    }//处理非直径节点
    vector<pii>diand;
    for(int i=1;i<=n;i++){
        if(ond[i]) diand.push_back({disA[i],i});
    }
    sort(rall(diand));//直径节点按离A的距离降序排
    for(auto [d,u]:diand){
        if(u==A) continue;
        ans+=d;
        op.push_back({A,u,u});
    }
    cout<<ans<<endl;
    for(auto [x,y,z]:op) cout<<x<<" "<<y<<" "<<z<<endl;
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