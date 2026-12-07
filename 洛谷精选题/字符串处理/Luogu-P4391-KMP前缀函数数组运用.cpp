// Problem ID: Luogu P4391
// Problem Link: https://www.luogu.com.cn/problem/P4391
//KTN code
// #pragma GCC optimize("O3")
#include<bits/stdc++.h>
#define int long long int
#define ull unsigned long long
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define endl '\n'
#define all(x) x.begin(),x.end()
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecgrid(type,name,row,col,val) vector<vector<type>>name(row,vector<type>(col,val))
#define vecube(type,name,row,col,height,val) vector<vector<vector<type>>>name \
                                            (row,vector<vector<type>>(col,vector<type>(height,val)))
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define coutfix(x) fixed<<setprecision(x)
#define fastIO ios::sync_with_stdio(0);cin.tie(nullptr);
using namespace std;

constexpr int MX=INT_MAX;
constexpr int MN=INT_MIN;
constexpr long long LMX=LLONG_MAX;
constexpr long long LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr long long BIG=1e18;
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

struct KMP{//KMP字符串单模式匹配
    int n,m;//主串长度/匹配串长度
    string _main;//主串
    string _pattern;//待匹配串
    vector<int>border;//_pattern的前缀函数数组,border[i]表示s[:i]的最长相等真前缀与真后缀的长度
    vector<int>match;//_pattern在_main的起始匹配位置

    // 构造,传入主串s和匹配串t
    KMP(string s,string t){
        _main=s;
        _pattern=t;
        n=s.size();
        m=t.size();
        border.assign(m,0);
        match.reserve(n);
    }

    // 构建_pattern的前缀数组
    void buildBorder(){
        int prefix=0;
        int i=1;
        while(i<m){
            if(_pattern[prefix]==_pattern[i]){
                prefix++;
                border[i]=prefix;
                i++;
            }
            else if(prefix>0) prefix=border[prefix-1];
            else border[i++]=0;
        }    
    }

    void build(){
        buildBorder();
        int i=0,j=0;
        while(i<_main.size()){
            if (_main[i]==_pattern[j]) {
                i++;
                j++;
                if(j==_pattern.size()) {
                    match.push_back(i-_pattern.size()+1);
                    j=border[j-1];
                }
            }
            else{
                if(j>0) j=border[j-1];
                else i++;
            }
        }
    }
};

void ktn(){
    // 若s[i]=s[i+p],1≤i≤n-p,则p为s的一个周期
    // border[i]为s[:i]的最长相等真前缀与真后缀的长度,若border[n]=k,s[:k]=s[n-k+1:n]
    // 最长相等前后缀的起始位置相差n-k+1-1=n-k -> s[i]=s[i+n-k],此时n-k为该字符串一个周期
    // 设当前最短周期就为p=n-k,若存在一个更短周期q,则有s[i]=s[i+q],且s[:n-q]=s[q+1:n]
    // 此时得到一个长度为n-q的相等前后缀,由于q<p,则n-q>n-p=border[n],即找到了一个比border[n]更长的相等前后缀长度
    // 推到出矛盾,所以不存在比p=n-k更小的周期,所以答案即为n-border[n]
    int n;
    string s;
    cin>>n>>s;
    KMP kmp("",s);
    kmp.build();
    cout<<n-kmp.border.back();
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}