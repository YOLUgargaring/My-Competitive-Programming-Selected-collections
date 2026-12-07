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

vector<i32> buildZ(string &t){
    i32 m=t.size();
    vector<i32>z(m,0);
    z[0]=m;
    i32 l=0,r=0;
    for(i32 i=1;i<m;i++){
        if(i<=r&&z[i-l]<r-i+1) z[i]=z[i-l];
        else{
            z[i]=max(0,r-i+1);
            while(i+z[i]<m&&t[z[i]]==t[i+z[i]]) z[i]++;
        }
        if(i+z[i]-1>r){
            l=i;
            r=i+z[i]-1;
        }
    }
    return z;
}

void solve(){
    string s;
    cin>>s;
    vector<i32>z=buildZ(s);
    int n=s.size();
    vector<int>cnt(n+1,0);
    for(int i=0;i<n;i++){
        if(z[i]>0) cnt[z[i]]++;
    }
    for(int i=n-1;i>=1;i--) cnt[i]+=cnt[i+1];
    vector<pii>ans;
    for(int i=n-1;i>=0;i--){
        if(i+z[i]==n) ans.push_back({z[i],cnt[z[i]]});
    }
    cout<<ans.size()<<endl;
    for(auto &[l,r]:ans) cout<<l<<" "<<r<<endl;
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