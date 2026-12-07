/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: AT ABC473 E | Problem Link: https://atcoder.jp/contests/abc473/tasks/abc473_e  */
/* Frist Meet Time:  2026-08-30 13:23:30 */
// #pragma GCC optimize("O3,unroll-loops")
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
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,k;
    cin>>n>>k;
    vector<int>a(n+1);
    //设pre[i]=∑(i:1->n){A[i]} mod K,则对于任意个子段[l,r]其子段和能被K整除的条件为pre[r]-pre[l-1] mod K=0即pre[r]=pre[l-1]
    //所以在序列pre[]中,每个相等的元素对(l-1,r)对应一个原数组中能被K整除的子段
    //要尽可能多的找出满足条件的不相交子段,则需要在pre[]中找出最多的不相交区间[l,r)使得pre[l]=pre[r]
    //从左到右扫描pre[],维护每个前缀和的值最近一次出现的位置prep何上一个选的区间的右端点last
    //若prep中有pre[i]并且其位置≥last,即该前缀和值所在位置在上一个已选区间右端点的位置或更靠右,保证不重叠
    //则此时找到一个满足条件的区间[prep[pre[i]],i],答案增加,前一个已选区间右端点更新为i
    vector<int>pre(n+1);
    rep1(i,1,n) cin>>a[i];
    rep1(i,1,n) pre[i]=(pre[i-1]+a[i])%k;
    // vecoutlist(pre);
    unmap<int,int>prep;//每个前缀和最近一次出现的位置
    prep[0]=0;
    int ans=0;
    int last=0;//前一个选的区间的右端点
    rep1(i,1,n){
        if(prep.contains(pre[i])&&last<=prep[pre[i]]){
            ans++;
            last=i;
        }
        prep[pre[i]]=i;
    }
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