/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 1600 | CLIST: 1574 */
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

/*=============...solving...=============*/
void solve(){
    int n,m;
    cin>>n>>m;
    vector<int>a(n);
    vector<int>b(m);
    for(int &x:a) cin>>x;
    for(int &x:b) cin>>x;
    //gcd(x,y)=gcd(x,y-x) -> gcd(a[i]+b[j],a[i+1],b[j])=gcd(a[i]+b[j],a[i+1]-a[i]);
    //gcd(a[0]+b[j],a[1]+b[j]...a[n-1]+b[j])=gcd(a[0]+b[j],gcd(a[1]-a[0],a[2]-a[1]...a[n-1]-a[n-2]))
    if(n==1){
        for(int i=0;i<m;i++) cout<<a[0]+b[i]<<" ";
        return;//n=1 for special
    }
    int t=a[1]-a[0];
    for(int i=2;i<n;i++) t=gcd(t,a[i]-a[i-1]);
    for(int i=0;i<m;i++) cout<<gcd(a[0]+b[i],t)<<" ";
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