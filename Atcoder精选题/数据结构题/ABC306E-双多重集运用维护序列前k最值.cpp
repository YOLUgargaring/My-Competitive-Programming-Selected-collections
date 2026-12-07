/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 1200 | CLIST: NaN */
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

int n,k,q;
int ans=0;
vector<int>a;
multiset<int>tk,rs;

void balan(){
    while(tk.size()>k){//tk多了,把min丢给rs
        int v=*tk.begin();
        ans-=v;
        tk.erase(tk.begin());
        rs.insert(v);
    }
    while(tk.size()<k&&!rs.empty()){//tk少了,从rs抢max
        auto it=prev(rs.end());
        int v=*it;
        ans+=v;
        tk.insert(v);
        rs.erase(it);
    }
    while(!rs.empty()&&!tk.empty()&&*rs.rbegin()>*tk.begin()){//tk的min<rs的max,互换这两个值
        int mn=*tk.begin();
        int mx=*rs.rbegin();
        ans-=mn;
        ans+=mx;
        tk.erase(tk.begin());
        rs.erase(prev(rs.end()));
        tk.insert(mx);
        rs.insert(mn);
    }
}//平衡俩多重集保证tk含有前k大的元素

/*=============...solving...=============*/
void solve(){
    cin>>n>>k>>q;
    a.assign(n,0);
    for(int i=0;i<k;i++) tk.insert(0);
    for(int i=0;i<n-k;i++) rs.insert(0);
    while(q--){
        int p,nv;
        cin>>p>>nv;
        p--;
        int v=a[p];
        a[p]=nv;
        auto it=tk.find(v);
        if(it==tk.end()) rs.erase(rs.find(v));
        else{
            tk.erase(it);
            ans-=v;
        }
        tk.insert(nv);
        ans+=nv;
        balan();//tk未必含有最大的k个值,平衡俩多重集
        cout<<ans<<endl;
    }
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    //cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/