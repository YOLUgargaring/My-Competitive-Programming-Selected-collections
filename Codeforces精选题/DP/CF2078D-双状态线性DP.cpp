/*Coding by YOLU_gargaring*/
#include<bits/stdc++.h>
#define int long long int
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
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

void solve(){
  int n;
  cin>>n;
  vector<vector<int>>mul(n+1,vector<int>(2));
  vector<vector<int>>dp(n+1,vector<int>(2));
  vector<int>add(n+1);
  for(int i=1;i<=n;i++){
    for(int j=0;j<2;j++){
        char o;
        int x;
        cin>>o>>x;
        if(o=='+') add[i]+=x;
        else mul[i][j]=x-1;
    }
  }
  dp[n][0]=dp[n][1]=1;
  for(int i=n;i>=1;i--){
    for(int j=0;j<2;j++) dp[i-1][j]=dp[i][j]+mul[i][j]*max(dp[i][0],dp[i][1]);
  }
  int ans=dp[0][1]+dp[0][0];
  for(int i=1;i<=n;i++) ans+=add[i]*max(dp[i][0],dp[i][1]);
  cout<<ans<<endl;
} 
 
signed main(){
	ios::sync_with_stdio(0);
  cin.tie(nullptr);
  int T;
  cin>>T;
	// T=1;
	while(T--) solve();
  return 0;
}
/*Coding by YOLU_gargaring*/