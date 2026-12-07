/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1800 | CLIST: NaN */
/* Problem ID: CF 1462 F | Problem Link: https://codeforces.com/problemset/problem/1462/F  */
/* Frist Meet Time:  2026-08-11 19:54:30 */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
#define usi unsigned int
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
#define rep0(i,l,r) for(int i=l;i<r;i++)
#define rep1(i,l,r) for(int i=l;i<=r;i++)
#define rep(i,l,r,d) for(int i=l;i<=r;i+=d)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(member,from) for(const auto&member:from)
#define vecgrid(type,name,n,m) vector<vector<type>>name(n,vector<type>(m))
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define quit(content) cout<<content<<endl;return;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MAX/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 1

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vector<int>l;
    vector<int>r;
    vector<pii>seg(n+1);
    rep1(i,1,n){
        cin>>seg[i].first>>seg[i].second;
        l.push_back(seg[i].first);
        r.push_back(seg[i].second);
    }
    //求出使得线段集合中存在一条和其它线段都相交(含端点)的线段,删除集合中线段的最少次数
    //设原集合中有n条线段,其中和其它线段相交次数最多的线段的相交线段数计为mx,则需要删除的最少数量为n-mx-1
    //关键在于求出一个线段和其它线段的最大相交数量
    //一个线段L其不和另一个线段L'相交,一种情况是L左端点在L'右端点右侧,另一种情况是L右端点在L'左端点左侧
    //对于每个线段,找出第一个大于该线段右端点的左端点下标L,第一个大于等于该线段左端点的右端点下标R
    //L-R当前线段及其相交线段的个数,更新答案为更小的n-(L-R)
    sort(all(l));
    sort(all(r));
    int ans=LMX;
    rep1(i,1,n){
        int L=upper_bound(all(l),seg[i].second)-l.begin();//第一个大于该线段右端点的左端点下标
        int R=lower_bound(all(r),seg[i].first)-r.begin();//第一个大于等于该线段左端点的右端点下标
        ans=min(ans,n-(L-R));
    }
    cout<<ans<<endl;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(TCASE) cin>>T;
    // init();
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/