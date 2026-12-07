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
#define Tcase 0

using namespace std;

int lowbit(int x){
    return x&(-x);
}

struct FwTree{
    int n;
    vector<int>tree;
    FwTree(int n):n(n),tree(n+1,0){}
    void update(int p,int d){
        for(int i=p;i<=n;i+=lowbit(i)) tree[i]^=d;
    }
    int query(int p){
        int s=0;
        for(int i=p;i>0;i-=lowbit(i)) s^=tree[i];
        return s;
    }
    int query(int l,int r){
        if(l>r) return 0;
        return query(r)^query(l-1);
    }
};

/*=============...solving...=============*/
void solve(){
    int n,q;
    cin>>n>>q;
    FwTree T(n);
    mt19937_64 rnd(time(0));
    //弦AB和弦CD相交 -> 区间[A,B]恰好只含弦CD的一个端点
    //不相交 -> 新加入的区间[C,D]内含的数值成对:异或和为0
    while(q--){
        int a,b;
        cin>>a>>b;
        if(T.query(a,b)==0){//区间异或和为0,加入的区间合法
            cout<<"Yes"<<endl;
            int rd=rnd();//两端点的数值更新为一64位随机数以免出错
            T.update(a,rd);
            T.update(b,rd);
        }
        else cout<<"No"<<endl;
    }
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