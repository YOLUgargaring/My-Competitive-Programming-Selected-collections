/*Coding by YOLU_gargaring*/
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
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
    map<int,int>ans;
    vector<pii>cur;//pair: value,count
    int x;
    for(int i=0;i<n;i++){
        cin>>x;
        vector<pii>tmpg;
        tmpg.push_back({x,1});
        for(auto &[l,r]:cur){
            int g=gcd(l,x);
            if(g==tmpg.back().first) tmpg.back().second+=r;
            else tmpg.push_back({g,r});
        }
        for(auto &[l,r]:tmpg) ans[l]+=r;
        cur=tmpg;
    }
    int q;
    cin>>q;
    while(q--){
        cin>>x;
        cout<<ans[x]<<endl;
    }
} 
 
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