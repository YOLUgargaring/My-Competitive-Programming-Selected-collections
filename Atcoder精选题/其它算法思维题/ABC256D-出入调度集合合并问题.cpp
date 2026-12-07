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
    vector<pii>line;
    for(int i=0;i<n;i++){
        int tl,tr;
        cin>>tl>>tr;
        line.emplace_back(tl,0);//0 in
        line.emplace_back(tr,1);//1 out
    }
    sort(all(line));//in first
    int p=0;
    //statu0 p+1 , statu1 p-1
    for(auto&[t,s]:line){
        if(s==0){
            if(p==0) cout<<t<<" ";//0p & in
            p++;
        }
        else{
            p--;
            if(p==0) cout<<t<<endl;//out & 0p
        }
    }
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