/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1400 | CLIST: NaN */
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
    int n;
    cin>>n;
    vector<int>a(n+1);
    for(int i=1;i<=n;i++) cin>>a[i];
    vector<vector<int>>dp(n+1,vector<int>(2));//dp[i][0/1]: 以第i个数结尾的乘积为正/负的区间个数
    //a[i]>0:dp[i][0]=dp[i-1][0]+1,dp[i][1]=dp[i-1][1]
    //a[i]<0:dp[i][0]=dp[i-1][1],dp[i][1]=dp[i-1][0]+1
    int anso=0,ansn=0;
    for(int i=1;i<=n;i++){
        if(a[i]>0){
            dp[i][0]=dp[i-1][0]+1;
            dp[i][1]=dp[i-1][1];
        }
        else{
            dp[i][0]=dp[i-1][1];
            dp[i][1]=dp[i-1][0]+1;
        }
        anso+=dp[i][0];
        ansn+=dp[i][1];
    }
    cout<<ansn<<" "<<anso<<endl;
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