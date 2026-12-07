/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 1900 | CLIST: 1980 */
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
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

void fac(int x,map<int,int>&p){
    for(int i=2;i*i<=x;i++){
        while(x%i==0){
            p[i]++;
            x/=i;
        } 
    }
    if(x>1) p[x]++;
}//质因数分解

/*=============...solving...=============*/
void solve(){
    int a,b,c,d;
    cin>>a>>b>>c>>d;
    int ab=a*b;
    map<int,int>prs;
    fac(a,prs);
    fac(b,prs);
    vector<int>div;
    vector<pii>pv(prs.begin(),prs.end());
    auto dfs=[&](auto &self,int it,int curdiv)->void {
        if(it==prs.size()){
            div.push_back(curdiv);
            return;
        }
        int p=pv[it].first;
        int cnt=pv[it].second;
        int m=1;
        for(int i=0;i<=cnt;i++){
            self(self,it+1,curdiv*m);
            if(i<cnt) m*=p;
        }
    };
    dfs(dfs,0,1);
    for(int xd:div){
        int x=(a/xd+1)*xd;
        int yd=(a*b)/xd;
        int y=(b/yd+1)*yd;
        if(x<=c&&y<=d){
            cout<<x<<" "<<y<<endl;
            return;
        }
    }
    cout<<-1<<" "<<-1<<endl;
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