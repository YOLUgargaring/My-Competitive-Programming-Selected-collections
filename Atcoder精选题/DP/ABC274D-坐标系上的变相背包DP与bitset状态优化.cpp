/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 900 | CLIST: NaN */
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

const int off=10000;//处理负数下标的偏移量
const int MAXN=20010;

/*=============...solving...=============*/
void solve(){
    int n,x,y;
    cin>>n>>x>>y;
    vector<int>a(n);
    for(int &t:a) cin>>t;
    //奇->偶 横走，偶->奇 竖走
    //∑(i:1->n,n%2=1) ±A[i]=x | A[1]必须为+
    //∑(i:2->n,n%2=0) ±A[i]=y
    //dp[i][j]:使用前i条线段是否能到达j，dp[i][j]=dp[i-1][j-A[i]]|dp[i-1][j+A[i]] 
    //bitset分别处理x和y，降去1维，状态转移的i一致且只有0,1两种状态
    bitset<MAXN>dpx,dpy;
    dpx[a[0]+off]=1;
    dpy[off]=1;
    for(int i=1;i<n;i++) i%2==0?dpx=(dpx<<a[i])|(dpx>>a[i]):dpy=(dpy<<a[i])|(dpy>>a[i]);
    dpx[x+off]&&dpy[y+off]?cout<<"Yes":cout<<"No";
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