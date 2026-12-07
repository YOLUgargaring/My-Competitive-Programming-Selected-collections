/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2400 | CLIST: NaN */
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

/*=============...solving...=============*/
void solve(){
    int n,m,p;
    cin>>n>>m>>p;
    vector<int>d(n+1);
    vector<int>sumd(n+1);
    vector<int>T(m+1);
    /*
        从山丘1到山丘i的时间为D[i],从时刻s到山丘h[i]要接走第i只猫需要s+D[h[i]]>=t[i]
        T[i]=t[i]-D[h[i]]:恰好接走第i只猫且不让它等待,饲养员需要从山丘1出发的最晚时间
        sort{T[i]} -> S[i]=∑(k:1->i){T[k]}
        dp[k][i]:k个饲养员接走前i只猫,前i只等待的最少时间 -> dp[k][i]=min(j:0->i-1){dp[k-1][j]+(i-j)T[i]-(S[i]-S[j])}
        展开化简 -> dp[k][i]=dp[k-1][j]+i×T[i]-j×T[i]-S[i]+S[j] -> dp[k-1][j]+S[j]=T[i]j+(dp[k][i]+S[i]-T[i]i)
        x:j, y:dp[k-1][j]+S[j], k:T[i], b:dp[k][i]+S[i]-T[i]i -> x单调 -> CHT优化
    */
    for(int i=2;i<=n;i++){
        cin>>d[i];
        sumd[i]=sumd[i-1]+d[i];
    }
    for(int i=1;i<=m;i++){
        int th,tt;
        cin>>th>>tt;
        T[i]=tt-sumd[th];
    }
    sort(T.begin()+1,T.end());
    vector<int>S(m+1);
    for(int i=1;i<=m;i++) S[i]=S[i-1]+T[i];
    vector<int>pdp(m+1,BIG);//滚动数组优化,即dp[k-1][j]
    vector<int>dp(m+1,BIG);
    pdp[0]=0;
    auto slope=[&](int j1,int j2){
        return 1.0*((S[j2]+pdp[j2])-(S[j1]+pdp[j1]))/(j2-j1);
    };
    for(int k=1;k<=p;k++){
        deque<int>dq;
        dq.push_back(0);
        dp[0]=0;
        for(int i=1;i<=m;i++){
            while(dq.size()>=2&&slope(dq[0],dq[1])<=T[i]) dq.pop_front();
            int j=dq.front();
            dp[i]=pdp[j]+(i-j)*T[i]+S[j]-S[i];
            while(dq.size()>=2&&slope(dq[dq.size()-2],dq.back())>=slope(dq.back(),i)) dq.pop_back();
            dq.push_back(i);
        }
        pdp=dp;
    }    
    cout<<dp[m]<<endl;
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