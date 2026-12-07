/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P4503 | Problem Link: https://www.luogu.com.cn/problem/P4503  */
/* Frist Meet Time:  2026-11-24 20:34:28 */
// #pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define uint unsigned long long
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

struct StringHash{//字符串哈希-自然溢出哈希
    using ull=unsigned long long;
    const static ull P=131;
    int n;
    vector<ull>h;
    vector<ull>p;

    // 构造,传入0-based字符串
    StringHash(const string&s){
        n=s.size();
        h.assign(n+1,0);
        p.assign(n+1,0);
        p[0]=1;
        for(int i=1;i<=n;i++){
            h[i]=h[i-1]*P+static_cast<unsigned char>(s[i-1])+1;
            p[i]=p[i-1]*P;
        }
    }

    // 查询子串[l,r]的哈希值,1-based
    ull queryRangeHash(int l,int r) const{
        return h[r]-h[l-1]*p[r-l+1];
    }

    // 查询删除第k个字符后的字符串哈希值,1-based
    ull queryDeletePHash(int k) const{
        // 设一个字符串S的哈希值为H(S),有H(A+B)=H(A)P^|B|+H(B)
        ull h_left=(k==1)?0:h[k-1];
        ull h_righ=(k==n)?0:queryRangeHash(k+1,n);
        return h_left*p[n-k]+h_righ;
    }

    // 查询该字符串哈希值
    ull queryHash() const{
        return h[n];
    }

    // 查询子串[l1,r1]和子串[l2,r2]是否一样,1-based
    bool querySubEqual(int l1,int r1,int l2,int r2) const{
        if(r1-l1!=r2-l2) return false;
        return queryRangeHash(l1,r1)==queryRangeHash(l2,r2);
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,l,S;
    cin>>n>>l>>S;
    vector<StringHash>hshs;
    rep1(i,1,n){
        string s;
        cin>>s;
        hshs.emplace_back(s);
    }
    int ans=0;
    unmap<uint,int>cnt;
    rep1(k,1,l){
        cnt.clear();
        rep1(i,0,n-1) cnt[hshs[i].queryDeletePHash(k)]++;
        for(const auto&[v,c]:cnt) ans+=c*(c-1)/2;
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