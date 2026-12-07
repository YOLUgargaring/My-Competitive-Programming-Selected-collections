/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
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
#define MX LLONG_MAX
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
    vector<int>a(n);
    for(int &x:a) cin>>x;
    int ans=MX;
    //切割a[1...n] -> 2^n-1方式
    // a1 | a2 ... | an ,'|': 切割线
    //穷举切割线 
    for(int i=0;i<(1<<(n-1));i++){//2^n-1种切割方式
        int axor=0;
        int curor=a[0];
        for(int j=0;j<n-1;j++){//每一种切割方式的第j位判断是否有切割
            if((i>>j)&1){
                axor^=curor;
                curor=a[j+1];//i的第j位为1切割,答案xor当前区间or，or重置为下一元素
            }
            else curor|=a[j+1];//未切割，当前区间or继续or下一个元素
        }
        axor^=curor;
        ans=min(ans,axor);
    }
    cout<<ans;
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