/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 2200 | CLIST: 2438 */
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
#define MX LONG_LONG_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

struct edge{
    int u,v,w;
};

struct qnode{
    int d;
    int u;
    bool operator>(const qnode&other) const{return d>other.d;}
};

/*=============...solving...=============*/
void solve(){
	int n,m,k;
    cin>>n>>m>>k;
    vector<edge>b(m);
    for(int i=0;i<m;i++) cin>>b[i].u>>b[i].v>>b[i].w;
    sort(all(b),[](const edge&x,const edge&y){return x.w<y.w;});
    int lim=min(m,k);
    map<int,int>mp;
    int cnt=0;
    vector<edge>sb;
    for(int i=0;i<lim;i++){
        if(mp.find(b[i].u)==mp.end()){
            cnt++;
            mp[b[i].u]=cnt;
        }
        if(mp.find(b[i].v)==mp.end()){
            cnt++;
            mp[b[i].v]=cnt;
        }
        sb.emplace_back(mp[b[i].u],mp[b[i].v],b[i].w);
    }//离散化缩小图
    vector<pii>tu[(k<<1)+10];
    for(auto&e:sb){
        tu[e.u].emplace_back(e.v,e.w);
        tu[e.v].emplace_back(e.u,e.w);
    }
    vector<int>ans;
    vector<int>dis(cnt+1);
    for(int i=1;i<=cnt;i++){
        fill(all(dis),MX);
	    dis[i]=0;
        priority_queue<qnode,vector<qnode>,greater<qnode>>pq;
        pq.push({0,i});
	    while(!pq.empty()){
	        qnode t=pq.top();
	        int u=t.u;
            int td=t.d;
	        pq.pop();
	        if(td>dis[u]) continue;
	        for(auto &[v,w]:tu[u]){
		        if(dis[u]+w<dis[v]){
			        dis[v]=dis[u]+w;
			        pq.push({dis[v],v});
		        }
	        }
	    }
        for(int j=i+1;j<=cnt;j++){
            if(dis[j]!=MX) ans.push_back(dis[j]);
        }
    }//Djisktra方法汇总路径长度
    sort(all(ans));
    cout<<ans[k-1];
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