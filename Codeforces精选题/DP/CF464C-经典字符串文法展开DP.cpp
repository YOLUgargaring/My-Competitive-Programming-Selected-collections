/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2100 | CLIST: NaN */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define prque priority_queue 
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecout(name) for(auto&x:name) cout<<x<<" ";cout<<endl;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define BIG 1e18
// #define mod (int)(998244353)
#define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    string s;
    cin>>s;
    int n;
    cin>>n;
    vector<int>v(10),pw(10);
    vector<int>a(n+1);
    vector<string>p(n+1);
    for(int i=0;i<10;i++){
        v[i]=i;
        pw[i]=10;
    }
    for(int i=1;i<=n;i++){
        string t;
        cin>>t;
        int x=(int)(t[0]-'0');
        a[i]=x;
        if(t.size()<=3) p[i]="";
        else p[i]=t.substr(3);
    }
    for(int i=n;i>=1;i--){
        if(p[i].empty()){
            v[a[i]]=0;
            pw[a[i]]=1;
            continue;
        }
        int curv=0;
        int curp=1;
        for(char c:p[i]){
            int x=c-'0';
            curv=(curv*pw[x]+v[x])%mod;
            curp=curp*pw[x]%mod;
        }
        v[a[i]]=curv;
        pw[a[i]]=curp;
    }
    int ans=0;
    for(char c:s){
        int x=c-'0';
        ans=(ans*pw[x]+v[x])%mod;
    }
    cout<<ans%mod<<endl;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/