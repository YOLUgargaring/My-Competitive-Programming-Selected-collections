/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2000 | CLIST: NaN */
/* Problem ID: CF 1200 E | Problem Link: https://codeforces.com/problemset/problem/1200/E  */
/* Frist Meet Time:  2026-11-26 23:02:35 */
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

struct KMP{//KMP字符串单模式匹配
    int n,m;//主串长度/匹配串长度
    string _main;//主串
    string _pattern;//待匹配串
    vector<int>border;//_pattern的前缀函数数组,border[i]表示s[:i]的相等最长真前缀与真后缀的长度,0-based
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

/*=============...solving...=============*/
void solve_by_YOLU(){
    // 考虑在线拼接出答案,设当前已完成拼接完成的压缩字符串答案为ans,下一个拼接的字符串为s
    // 由于需要前者后缀与后者前缀重合部分压缩,设t=s+#+ans,添加分隔符#是为了分隔两字符串避免重叠部分计算错误
    // 对t求前缀函数数组border,则border[|t|]=k即为s与ans的最长重叠前后缀长度,ans拼接上s[k+1:]更新答案
    // 但每次构造t=s+#+ans,t的长度后续会接近总长度N,时间复杂度O(N^2),TLE
    // 每次的重叠范围不可能超过|s|,所以只需截取ans的后|s|位与s进行重叠前后缀匹配即可
    // 即,设len=min{|ans|,|s|},构造字符串t=s+#+ans[|ans|-len+1:|ans|],再继续上述求解拼接过程即可
    int n;
    cin>>n;
    vecin(string,str,n);
    string ans=str[0];
    rep0(i,0,n){
        int len=min(ans.length(),str[i].length());
        string tail=ans.substr(ans.length()-len);
        string t=str[i]+"#"+tail;
        KMP kmp("",t);
        kmp.buildBorder();
        int k=kmp.border.back();
        ans+=str[i].substr(k);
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