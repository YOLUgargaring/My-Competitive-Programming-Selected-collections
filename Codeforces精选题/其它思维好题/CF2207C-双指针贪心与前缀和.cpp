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
    int n,h;
    cin>>n>>h;
    vector<int>a(n);
    for(int i=0;i<n;i++) cin>>a[i];
    vector<int>ld(n);
    for(int i=0;i<n;i++){
        ld[i]=h-a[i];
        int th=a[i];
        for(int j=i+1;j<n;j++){
            th=max(th,a[j]);
            ld[i]+=h-th;
        }
        th=a[i];
        for(int j=i-1;j>=0;j--){
            th=max(th,a[j]);
            ld[i]+=h-th;
        }
    }
    int ans=0;
    for(int i=0;i<n;i++){
        int mh=a[i];
        int p=i;
        for(int j=i;j<n;j++){
            if(a[j]>mh){
                mh=a[j];
                p=j;
            }
            ans=max(ans,ld[i]+ld[j]-ld[p]);
        }
    }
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