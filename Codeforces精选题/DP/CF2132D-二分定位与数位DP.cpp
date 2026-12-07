/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1600 | CLIST: NaN */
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
#define Tcase 1

using namespace std;

constexpr int N=25;//位数(10进制)
int dp[N];//10^i中1,2...9的个数
int zero[N];//10^i中0的个数
int cnt[N];//每个数字出现的次数
int num[N];//原数的每位数字

void init(){
    memset(dp,0,sizeof(dp));
    memset(zero,0,sizeof(zero));
    memset(cnt,0,sizeof(cnt));
    memset(num,0,sizeof(num));
    zero[0]=1;
    for(int i=1;i<N;i++){
        dp[i]=dp[i-1]*10+zero[i-1];
        zero[i]=zero[i-1]*10;
    }
}//初始化dp和zero

int glen(int x){
    if(x<=0) return 0;
    int res=0;
    int dig=1;
    int base=1;
    while(base*10<=x){
        res+=(base*10-base)*dig;
        base*=10;
        dig++;
    }
    res+=(x-base+1)*dig;
    return res;
}//得出1拼接到x的总长度

/*=============...solving...=============*/
void solve(){
    int k;
    cin>>k;
    int l=0,r=1e15;
    int n=0;
    while(l<=r){
        int mid=l+(r-l)/2;
        if(glen(mid)<=k){
            n=mid;
            l=mid+1;
        }
        else r=mid-1;
    }//找到使拼接长度<=k的n
    int ans=0;
    int p=0;
    init();
    int m=n;
    while(n){
        num[++p]=n%10;
        n/=10;
    }
    for(int i=p;i>=1;i--){
        for(int j=0;j<=9;j++) cnt[j]+=dp[i-1]*num[i];
        for(int j=0;j<num[i];j++) cnt[j]+=zero[i-1];
        int tmp=0;
        for(int j=i-1;j>=1;j--) tmp=tmp*10+num[j];
        cnt[0]-=zero[i-1];
        cnt[num[i]]+=tmp+1;
    }
    for(int i=0;i<=9;i++) ans+=(cnt[i]*i);
    int len=glen(m);
    if(len<k){
        int lef=k-len;
        string nxt=to_string(m+1);
        for(int i=0;i<lef;i++) ans+=(nxt[i]-'0');
    }   
    cout<<ans<<endl;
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