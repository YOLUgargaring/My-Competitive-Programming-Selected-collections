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
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define coutfix(x) fixed<<setprecision(x)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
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
    int n,m,q;
    cin>>n>>m>>q;
    map<string,int>mp;
    //字符串映射为整数i,i+n在其反义域
    //find(u)=find(v) -> u,v同义; find(u)=find(v+n) -> u,v反义
    vector<int>p((n<<1)+5);
    for(int i=1;i<=n;i++){
        string s;
        cin>>s;
        mp[s]=i;
        p[i]=i;
        p[i+n]=i+n;//反义词映射
    }
    for(int i=1;i<=m;i++){
        int t;
        string x,y;
        cin>>t>>x>>y;
        int u=mp[x];
        int v=mp[y];
        if(t==1){
            if(find(u,p)==find(v+n,p)){
                cout<<"NO"<<endl;
            }
            else{
                unio(u,v,p);
                unio(u+n,v+n,p);
                cout<<"YES"<<endl;
            }
        }
        else{
            if(find(u,p)==find(v,p)){
                cout<<"NO"<<endl;
            }
            else{
                unio(u+n,v,p);
                unio(u,v+n,p);
                cout<<"YES"<<endl;
            }
        }
    }
    while(q--){
        string a,b;
        cin>>a>>b;
        int u=mp[a];
        int v=mp[b];
        if(find(u,p)==find(v,p)) cout<<1<<endl;
        else if(find(u,p)==find(v+n,p)) cout<<2<<endl;
        else cout<<3<<endl;
    }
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