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
    int a,s;
    cin>>a>>s;
    //x+y=(x xor y)+2(x and y)
    //(x and y)=a,x+y=s => s=(x xor y)+2a
    //(a xor b)>=0,(a xor b)和(a and b)的每一位都不相同 =>s-2a>=0 && (s-2a) and a=0
    ((s>=2*a)&&(((s-2*a)&a)==0))?cout<<"Yes"<<endl:cout<<"No"<<endl;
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