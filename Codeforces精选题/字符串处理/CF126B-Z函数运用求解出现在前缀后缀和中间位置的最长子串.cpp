/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: CF 126 B | Problem Link: https://codeforces.com/problemset/problem/126/B  */
/* Frist Meet Time:  2026-11-26 20:32:59 */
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

struct ExKMP_Z{//Z函数-扩展KMP算法
    string s,t;
    int n,m;//字符串s与t长度
    vector<int>z;//字符串s的Z函数数组,z[i]表示s和s[i:]的LCP(最长公共前缀)的长度,0-based
    vector<int>lcp;//lcp[i]:s与t[i:]的LCP的长度,0-based

    // 构造,传入原字符串s
    ExKMP_Z(string s,string t):s(s),t(t){
        n=s.size();
        m=t.size();
        z.assign(n,0);
        lcp.assign(m,0);
    }

    void build(){
        z[0]=n;
        int l=0,r=0;
        for(int i=1;i<n;i++){
            if(i<=r&&z[i-l]<r-i+1) z[i]=z[i-l];
            else{
                z[i]=max(0LL,r-i+1);
                while(i+z[i]<n&&s[z[i]]==s[i+z[i]]) z[i]++;
            }
            if(i+z[i]-1>r){
                l=i;
                r=i+z[i]-1;
            }
        }
        l=0,r=-1;
        for(int i=0;i<m;i++){
            if(i<=r&&z[i-l]<r-i+1) lcp[i]=z[i-l];
            else{
                lcp[i]=max(0LL,r-i+1);
                while(i+lcp[i]<m&&s[lcp[i]]==t[i+lcp[i]]) lcp[i]++;
            }
            if(i+lcp[i]-1>r){
                l=i;
                r=i+lcp[i]-1;
            }
        }
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    // 若存在答案且答案长度为L,前缀为s[:L]
    // 则需满足s[:L]=s[n-L+1:n],且存在一个1<j<n-L+1使得s[j:j+L-1]=s[:L]
    // 对于s的Z-box,若z[i]=n-i+1,则以位置i开始的后缀也是一个前缀
    // 枚举后缀起始位置i,满足z[i]=n-i+1=L时,需找出一位置1<j<i满足z[j]≥L
    // 设mx[i]=max(j:2->i-1){z[j]},则对于位置i需要满足z[i]=n-i+1且mx[i]≥z[i]时才能得出一个满足条件的子串
    // 若从左往右枚举i,后缀长度是单调递减的,所以找到的一个满足条件的子串即为最终答案
    string s;
    cin>>s;
    ExKMP_Z exkmp(s,"");
    exkmp.build();
    int n=s.size();
    const auto&z=exkmp.z;
    int mx=0;
    for(int i=1;i<n;i++){
        if(z[i]==n-i&&mx>=z[i]){
            cout<<s.substr(0,z[i]);
            return;
        }
        mx=max(mx,z[i]);
    }
    cout<<"Just a legend";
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