// Problem ID: Luogu P3501
// Problem Link: https://www.luogu.com.cn/problem/P3501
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

struct Manacher{
    int n;//原字符串长度
    int m;//字符间插入#延长的字符串长度
    string str;//原字符串
    vector<char>s;//字符间插入#延长的字符串
    vector<int>p;//p[i]:以i为中心的最大扩展半径
    int mxpl;//最长回文串长度
    string mxp;//最长回文串

    Manacher(const string&t){
        n=t.size();
        str=t;
        s.push_back('#');
        for(char c:str){
            s.push_back(c);
            s.push_back('#');
        }
        m=(int)s.size();
        p.assign(m,0);
        mxpl=0;
        mxp="";
    }

    // 匹配逻辑
    bool match(char a,char b){
        return a==b;
    }

    void build(){
        int c=0;
        int r=0;
        int ct=0;
        for(int i=1;i<m-1;i++){
            if(i<=r) p[i]=min(r-i,p[2*c-i]);
            while(i-p[i]-1>=0&&i+p[i]+1<m&&match(s[i-p[i]-1],s[i+p[i]+1])) p[i]++;
            if(p[i]+i>r){
                r=p[i]+i;
                c=i;
            }
            if(p[i]>mxpl){
                mxpl=p[i];
                ct=i;
            }
        }
        int st=(ct-mxpl)/2;
        mxp=str.substr(st,mxpl);
    }
};

void ktn(){
    // 由题意,求解满足s[l]^s[r]=1,s[l+1]^s[r-1]=1...的偶长度子串s[l,r]的个数
    // 对于一个偶数长度串,由两端向中心走的对称下标l,r的奇偶性始终不同
    // 若对一个01反对称串的奇数下标的数 xor 1,偶数下标不变,则该01反对称串将变为一个回文串
    // 即01反对称串s的对称下标l,r满足s[l] xor s[r]=1
    // 设字符串t,t[i]=s[i] xor (i mod 2=1),t[x] xor t[y]=s[x] xor s[y] xor (x mod 2=1) xor (y mod 2=1)=1 xor 1=0
    // 所以将原字符串奇数下标数异或1后用Manacher处理最长回文子串即可
    // 考虑求出偶数长度回文串个数,对于Manacher算法处理后的字符串,已插入符#为中心的回文串为偶数长度回文串
    // 所以统计以#为中心的最大扩展半径即可,除以2去除#后的结果即为该中心对应的回文串个数,即ans=∑(i:2->m){p[i]/2}
    int n;
    cin>>n;
    string s;
    cin>>s;
    for(int i=0;i<n;i+=2) s[i]^=1;
    Manacher mnc(s);
    mnc.build();
    int ans=0;
    for(int i=2;i<mnc.m-1;i+=2) ans+=mnc.p[i]/2;
    cout<<ans;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}