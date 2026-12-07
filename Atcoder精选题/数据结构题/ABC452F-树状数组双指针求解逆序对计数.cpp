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
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

int lowbit(int x){
    return x&(-x);
}

struct Tree{
    int n;
    vector<int>tree;
    Tree(int n):n(n),tree(n+1,0){}
    void update(int p,int d){
        for(int i=p;i<=n;i+=lowbit(i)) tree[i]+=d;
    }
    int query(int p){
        int s=0;
        for(int i=p;i>0;i-=lowbit(i)) s+=tree[i];
        return s;
    }
    int lrquery(int l,int r){
        if(l>r) return 0;
        return query(r)-query(l-1);
    }
};


/*=============...solving...=============*/
void solve() {
    int n,k;
    cin>>n>>k;
    vector<int>p(n+1);
    for(int i=1;i<=n;i++) cin>>p[i];
    //get (l->r):invs>=k
    auto cntinv=[&](int tk)->vector<int> {
        vector<int>res(n+1,n+1);
        if(tk<=0){
            for(int i=1;i<=n;i++) res[i]=i;
            return res;
        }
        Tree ts(n);
        int curinv=0;
        int r=0;
        for(int l=1;l<=n;l++){
            while(r<n&&curinv<tk){
                r++;
                curinv+=ts.lrquery(p[r]+1,n);
                ts.update(p[r],1);
            }
            if(curinv>=tk) res[l]=r;
            ts.update(p[l],-1);
            curinv-=ts.lrquery(1,p[l]-1);
        }
        return res;
    };
    //r1: l->r1:invs>=k, r2: l->r2:invs>=k+1
    //l:1->n {r1's contribution:l->r1:invs>=k, r2's contribution:l->r2:invs>=k+1
    //l:1->n {ans+= r1's con - r2's con
    vector<int>r1=cntinv(k);
    vector<int>r2=cntinv(k+1);
    int ans=0;
    for(int l=1;l<=n;l++){
        if(r1[l]<=n) ans+=(r2[l]-r1[l]);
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