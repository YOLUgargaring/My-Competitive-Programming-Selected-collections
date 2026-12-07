/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2000 | CLIST: NaN */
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
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define Tcase 0

using namespace std;

//查询↓
int find(int x,vector<int>& p){
	if(p[x]==x) return x;
	else return p[x]=find(p[x],p);
}
//合并↓
void unio(int x,int y,vector<int>& p){
	int rx=find(x,p);
	int ry=find(y,p);
	if(rx!=ry) p[rx]=ry;
}

/*=============...solving...=============*/
void solve(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>tu(n+1);
    vector<int>p(m<<1|1);
    vector<int>dr(n+1);
    for(int i=1;i<=n;i++) cin>>dr[i];
    for(int i=1;i<=2*m;i++) p[i]=i;
    for(int i=1;i<=m;i++){
        int x;
        cin>>x;
        for(int j=1;j<=x;j++){
            int t;
            cin>>t;
            tu[t].push_back(i);
        }
    }
    //各开关有开/关两状态,分别对应i,i+m
    //存在find(i)=find(i+m),即开和关在同一解集合,则无解
    //门开: 合并(u,v)和(u+m,v+m);
    //门关: 合并(u+m,v)和(u,v+m);
    for(int i=1;i<=n;i++){
        int u=tu[i][0];
        int v=tu[i][1];
        if(dr[i]){
            unio(u,v,p);
            unio(u+m,v+m,p);
        }
        else{
            unio(u+m,v,p);
            unio(u,v+m,p);
        }
    }
    for(int i=1;i<=m;i++){
        if(find(i,p)==find(i+m,p)){
            cout<<"NO";
            return;
        }
    }
    cout<<"YES";
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/