/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: 1693 */
/* Problem ID: AT ABC468 F | Problem Link: https://atcoder.jp/contests/abc468/tasks/abc468_f  */
/* Time:  2026-08-11 14:33:30 */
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
#define quit(content) {cout<<content<<endl;return;}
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
#define TCASE 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    //进行到第i-1次操作时,x,y的值中至少存在一个为前i-1个数的最大值
    //设pre[i]=max(j:1->i-1){a[j]},即在第i次操作时,x,y至少有一个等于pre[i]
    //也就是说对于每一个a[i]>pre[i]的a[i],无论前面是什么数也无论x,y哪一个是更大的,其都可以让c+1
    //设premax[]为所有a[i]>pre[i]的a[i],其中元素可以单独对c贡献
    //对于剩下的不在premax[]中的元素,需要保证一段连续递增的序列才能对c贡献并且只能由一段来贡献,否则后续会被premax[]中的元素影响
    //想让c最大,则需要一段最长的连续递增序列 -> 求出a[]中排除premax[]里的元素的最长递增子序列LIS
    //premax[]和LIS中的元素都可以让c+1,则只需求出premax[]的大小和LIS和长度即可,其之和即为最大能达到的c
    vector<int>a(n+1);
    vector<int>mx(n+1);
    rep1(i,1,n){
        cin>>a[i];
        mx[i]=max(mx[i-1],a[i]);
    }
    int ans=1;
    vector<int>nopmx;
    rep1(i,2,n){
        if(a[i]>mx[i-1]) ans++;
        else nopmx.push_back(a[i]);
    }
    vector<int>lis;
    for(int v:nopmx){
		auto it=lower_bound(lis.begin(),lis.end(),v);
		if(it==lis.end()) lis.push_back(v);
		else *it=v;
	}
    ans+=lis.size();
    cout<<ans;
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