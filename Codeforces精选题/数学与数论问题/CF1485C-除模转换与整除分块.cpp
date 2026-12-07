/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 1700 | CLIST: 1724 */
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
    int x,y;
    cin>>x>>y;
    //a%b=a-b*(a/b)
    //a-b*(a/b)=a/b => a/(b+1)=a/b => a%(b+1)=0
    //(a/b)<b => a/(b+1)<b => a<b^2+b => a:[0,b^2+b-1] & a%(b+1)=0
    //ans:∑(b:1->y) min(x,b^2+b-1)/(b+1)
    int ans=0;
    int b=1;
    while(b*b+b-1<x&&b<=y){
        ans+=(b*b+b-1)/(b+1);
        b++;
    }
    int n=y+1;
    for(int l=b+1,r;l<=x&&l<=n;l=r+1){
        r=min(x/(x/l),n);
        ans+=(x/l)*(r-l+1);
        if(r==n) break;
    }
    cout<<ans<<endl;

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