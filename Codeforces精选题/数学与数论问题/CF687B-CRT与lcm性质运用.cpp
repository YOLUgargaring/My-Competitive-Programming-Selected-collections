/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: not_finish */
/* Rating of this problem: 1800 | CLIST: 2053 */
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

/*=============...solving...=============*/
void solve(){s
    int n,k;
    cin>>n>>k;
    vector<int>c(n);
    for(int i=0;i<n;i++) cin>>c[i];
    int clcm=1;
    // know x%c1,x%c2,...x%cn -> x%L(L=lcm(c1,c2...cn)) know?
    // k|lcm(c1,c2...cn)? -> lcm(gcd(c1,k),gcd(c2,k)...gcd(cn,k))=k?
    for(int i=0;i<n;i++) clcm=lcm(clcm,gcd(c[i],k));
    clcm==k?cout<<"Yes":cout<<"No";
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