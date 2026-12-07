/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P4051 | Problem Link: https://www.luogu.com.cn/problem/P4051  */
/* Frist Meet Time:  2026-08-18 16:34:01 */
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
#define quit(content) cout<<content<<endl;return;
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

struct SuffixArray{
    int N;//字符串长度
    //后缀i,编号为i的后缀,第i个后缀即为以第i个字符开头的后缀S[i:]
    vector<int>sa;//后缀数组: sa[i]为将所有后缀排序后第i小的后缀的编号
    vector<int>rank;//后缀排名: rank[i]为第i个后缀的排名
    vector<int>rkcopy;//后缀排序辅助数组

    SuffixArray(){}

    SuffixArray(const string& s){//构建字符串s的后缀数组
        N=s.size();
        sa.assign(N+1,0);
        rank.assign((N+1)<<1,0);
        rkcopy.assign((N+1)<<1,0);
        for(int i=1;i<=N;i++){
            sa[i]=i;
            rank[i]=s[i-1];
        }
        build();
    }

    void build(){//后缀数组和后缀排序构建
        for(int i=1;i<N;i<<=1){
            sort(sa.begin()+1,sa.end(),[&](int x,int y){
                return rank[x]==rank[y]?rank[x+i]<rank[y+i]:rank[x]<rank[y];
            });
            rkcopy=rank;
            int p=0;
            for(int j=1;j<=N;j++){
                if(rkcopy[sa[j]]==rkcopy[sa[j-1]]&&rkcopy[sa[j]+i]==rkcopy[sa[j-1]+i]) rank[sa[j]]=p;
                else rank[sa[j]]=++p;
            }
        }
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    string s;
    cin>>s;
    //作T=S+S,T中的所有长度为|S|的子串即为S的所有循环同构
    //得出所有循环同构按字典序从小到大排序的最后一个字符,只关心T中起点在[1,n]的后缀
    //对于两个起点p,q,比较对应的循环同构即为比较T[p,p+n-1]和T[q,q+n-1]
    //另一方面,所有循环同构一定出现在T中长度大于等于n的后缀中
    //对T构建后缀数组和后缀排序,得出的长度大于等于n的后缀自然对应字典序从小到大排列的循环同构
    //长度超出n的后缀后面的字符不影响循环同构的字典序
    //所以构建T的SA后枚举sa[i],对于起点p=sa[i]<=n的输出T[p+n-1]即为当前排名的循环同构的末尾字符
    string t=s+s;
    SuffixArray SA(t);
    int n=s.size();
    for(int i=1;i<=SA.N;i++){
        int p=SA.sa[i];
        if(p<=n) cout<<t[p+n-2];//0-based字符串额外-1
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