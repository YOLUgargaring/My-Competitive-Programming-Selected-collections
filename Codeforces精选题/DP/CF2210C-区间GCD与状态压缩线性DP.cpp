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
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

vector<int>prs={2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113};

/*=============...solving...=============*/
void solve(){
    int n;
    cin>>n;
    vector<int>a(n);
    vector<int>b(n);
    for(int &x:a) cin>>x;
    for(int &x:b) cin>>x;
    vector<int>gcds(n-1);
    for(int i=0;i<n-1;i++) gcds[i]=gcd(a[i],a[i+1]);
    vector<int>lcms(n);
    lcms[0]=gcds[0];
    lcms[n-1]=gcds[n-2];
    for(int i=1;i<n-1;i++) lcms[i]=lcm(gcds[i-1],gcds[i]);
    vector<vector<int>>s(n);
    vector<vector<int>>dp(n);
    for(int i=0;i<n;i++){
        s[i].push_back(a[i]);
        if(lcms[i]<=b[i]&&lcms[i]!=a[i]) s[i].push_back(lcms[i]);
        int cnt=0;
        for(int p:prs){
            if(cnt>=20) break;
            if(b[i]/lcms[i]>=p){
                int v=p*lcms[i];
                if(a[i]!=v){
                    s[i].push_back(v);
                    cnt++;
                }
            } 
        }
        sort(all(s[i]));
        s[i].erase(unique(all(s[i])),s[i].end());
    }
    for(int i=0;i<n;i++) dp[i].assign(s[i].size(),-1);
    for(int i=0;i<s[0].size();i++) dp[0][i]=(s[0][i]!=a[0]?1:0);
    for(int i=1;i<n;i++) {
        for(int j=0;j<s[i].size();j++){
            int x=s[i][j];
            int maxop=-1;
            for(int k=0;k<s[i - 1].size();k++){
                int y=s[i-1][k];
                if (dp[i-1][k]!=-1&&gcd(x,y)==gcds[i-1]) maxop=max(maxop,dp[i-1][k]);
            }
            if(maxop!=-1) dp[i][j]=maxop+(x!=a[i]?1:0);
        }
    }
    int ans=0;
    for(int i=0;i<s[n-1].size();i++) ans=max(ans,dp[n-1][i]);
    cout<<ans<<endl;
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