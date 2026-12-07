/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P4407 | Problem Link: https://www.luogu.com.cn/problem/P4407  */
/* Frist Meet Time:  2026-11-24 20:17:28 */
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
    int n;//原字符串长度
    vector<ull>h;//h[i]:以第i个字符结尾的前缀哈希值
    vector<ull>p;//p[i]:p^i

    // 构造,传入0-based字符串
    StringHash(const string&s){
        n=s.size();
        h.assign(n+1,0);
        p.assign(n+1,0);
        p[0]=1;
        for(int i=1;i<=n;i++){
            h[i]=h[i-1]*P+singleHash(s[i-1]);
            p[i]=p[i-1]*P;
        }
    }

    static ull singleHash(char c){
        return static_cast<unsigned char>(c)+1;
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

    // 查询替换第k个字符为c后的字符串哈希值,1-based
    ull queryReplacePHash(int k,char c) const{
        // 设一个字符串S的哈希值为H(S),单个字符c的哈希值为v(c)
        // 第k个字符替换为c后有: H(S')=H(S)-v(S[k])·P^(n-k)+v(c)·P^(n-k)
        ull old_v=queryRangeHash(k,k);
        ull new_v=singleHash(c);
        return h[n]+(new_v-old_v)*p[n-k];
    }

    // 查询在第k个字符前插入字符c后的字符串哈希值,1-based,k∈[1,n+1]
    ull queryInsertPHash(int k,char c) const{
        // 设一个字符串S的哈希值为H(S),单个字符c的哈希值为v(c)
        // 第k个字符之前插入c后有: H(S')=(H(S[:k-1])·P+v(c))·P^(n-k+1)+H(S[k:n])
        ull h_left=h[k-1];
        ull h_right=queryRangeHash(k,n);
        ull insv=singleHash(c);
        return (h_left*P+insv)*p[n-k+1]+h_right;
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
    int n,q;
    cin>>n>>q;
    unmap<uint,int>mp;
    rep1(i,1,n){
        string s;
        cin>>s;
        StringHash hsh(s);
        uint v=hsh.queryHash();
        mp[v]++;
    }
    unmap<uint,int>cnt;
    while(q--){
        cnt.clear();
        string t;
        cin>>t;
        int ans=0;
        int m=t.size();
        StringHash hsh(t);
        int v=hsh.queryHash();
        if(mp.count(v)){
            cout<<-1<<endl;
            continue;
        }
        rep1(k,1,m){
            uint nv=hsh.queryDeletePHash(k);
            if(!cnt.count(nv)&&mp.count(nv)){
                cnt[nv]++;
                ans++;
            }
        }
        rep1(k,1,m+1){
            rep1(j,0,25){
                char c='a'+j;
                uint nv=hsh.queryInsertPHash(k,c);
                if(!cnt.count(nv)&&mp.count(nv)){
                    cnt[nv]++;
                    ans++;
                }
            }
        }
        rep1(k,1,m){
            rep1(j,0,25){
                char c='a'+j;
                uint nv=hsh.queryReplacePHash(k,c);
                if(!cnt.count(nv)&&mp.count(nv)){
                    cnt[nv]++;
                    ans++;
                }
            }
        }
        cout<<ans<<endl;
    }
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