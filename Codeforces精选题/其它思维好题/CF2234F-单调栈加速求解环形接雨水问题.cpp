/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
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
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 1

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vecin(int,h,n);
    vector<int>pre(n),suf(n);
    stack<pii>st;
    st.push({BIG,0});
    int mxh=max_element(all(h))-h.begin();
    for(int i=1;i<n;i++){
        int j=(i+mxh)%n;
        int s=pre[j]+h[j];
        int p=1;
        while(st.top().first<=h[j]){
            s+=st.top().second*(h[j]-st.top().first);
            p+=st.top().second;
            st.pop();
        }
        st.push({h[j],p});
        pre[(j+1)%n]=s;
    }
    st=stack<pii>();
    st.push({BIG,0});
    for(int i=1;i<n;i++){
        int j=(mxh+n-i)%n;
        int s=suf[(j+1)%n]+h[j];
        int p=1;
        while(st.top().first<=h[j]){
            s+=st.top().second*(h[j]-st.top().first);
            p+=st.top().second;
            st.pop();
        }
        st.push({h[j],p});
        suf[j]=s;
    }
    for(int i=0;i<n;i++) cout<<pre[i]+suf[i]<<" ";
    cout<<endl;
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