/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1800 | CLIST: 1845 */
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
#define MX LLONG_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

void Djisktra(int s,int n,int M,vector<int>& hs,vector<vector<pii>>& tu,vector<vector<int>>& dis){
	for(int i=1;i<=n;i++) dis[i][0]=dis[i][1]=M;
	prque<tri,vector<tri>,greater<tri>>pq;
	dis[s][0]=0;
	pq.push({0,s,0});
	while(!pq.empty()){
		auto [d,u,f]=pq.top();
		pq.pop();
		if(d>dis[u][f]) continue;
		int curf=f;
		if(hs[u]) curf=1;
		if(curf!=f){
			if(dis[u][curf]>d){
				dis[u][curf]=d;
			}
		}
		for(auto [v,w]:tu[u]){
			int cost=(curf==1?w/2:w);
			if(dis[v][curf]>d+cost){
				dis[v][curf]=d+cost;
				pq.push({dis[v][curf],v,curf});
			}
		}
	}
}

/*=============...solving...=============*/
void solve(){
    int n,m,h;
    cin>>n>>m>>h;
    vector<int>hs(n+1,0);
    for(int i=1;i<=h;i++){
        int c;
        cin>>c;
        hs[c]=1;
    }
    vector<vector<pii>>tu(n+1);
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        tu[u].push_back({v,w});
        tu[v].push_back({u,w});
    }
	vector<vector<int>>dis1(n+1,vector<int>(2));//dis[u][0]/dis[u][1]:到当前节点有马/无马所需的时间
	vector<vector<int>>dis2(n+1,vector<int>(2));
	Djisktra(1,n,MX,hs,tu,dis1);
	Djisktra(n,n,MX,hs,tu,dis2);
	int ans=MX;
	for(int i=1;i<=n;i++){
		int t1=min(dis1[i][0],dis1[i][1]);
		int t2=min(dis2[i][0],dis2[i][1]);
		if(t1!=MX&&t2!=MX) ans=min(ans,max(t1,t2));//相遇时间取决于较晚到达的，所以取max(t1,t2)
	}
	if(ans>=MX) cout<<-1<<endl;
	else cout<<ans<<endl;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T;
    cin>>T;
	//   T=1;
	  while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/