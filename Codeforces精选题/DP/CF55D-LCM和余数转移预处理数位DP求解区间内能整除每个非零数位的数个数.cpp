/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2500 | CLIST: NaN */
/* Problem ID: CF 55 D | Problem Link: https://codeforces.com/problemset/problem/55/D  */
/* Time:  2026-08-07 16:11:21 */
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
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(member,from) for(const auto&member:from)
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

/*
    设某个数X出现过的所有非零数位集合为S,则X是否为美丽数等价于其是否满足X mod LCM(S)=0
    LCM(i:1->9){i}=2520,所以LCM(S)必定为2520的因数,2520只有48个因数 -> 把出现过的数位的LCM压缩为48个下标而不是记录具体子集
    维护前缀对2520的余数r,设已出现数位的LCM为L,当r|L时,当前X即为美丽数
*/

constexpr int N=20;
constexpr int LCM=2520;//LCM(i:1->9){i}=2520,任意数位组合的LCM必定为其因数
int divs[50];//2520的因数
int divc=0;//2520的因数个数
int divid[LCM+5];//divid[v]:v作为2520的因数在divs中的下标,不是其因数为-1
int nxtrem[LCM+5][10];//预处理余数转移,nxtrem[r][d]=(r*10+d)%2520;
int nxtlcm[50][10];//nxtlcm[id][d]:把新数位d并入当前LCM后新LCM对应的下标(排除0数位)
int dp[N+5][LCM+5][50];//dp[p][r][id]:处理到第p位时,当前前缀模2520的余数为r,已出现的非零数位的LCM在divid[]中下标为id的方案数
string num;//当前处理的数字

void init(){//预处理2520的因数,余数转移和数位LCM转移
    rep1(v,1,LCM){
        if(LCM%v==0){
            divid[v]=divc;
            divs[divc++]=v;
        }
        else divid[v]=-1;
    }
    rep0(r,0,LCM){
        rep1(d,0,9) nxtrem[r][d]=(r*10+d)%LCM;
    }
    rep0(i,0,divc){
        rep1(d,1,9){
            int l=lcm(divs[i],d);
            nxtlcm[i][d]=divid[l];
        }
    }
    memset(dp,-1,sizeof(dp));
}

int solve(int x){//返回[0,x]中的美丽数个数
    string s=to_string(x);
    num=string(N-s.size(),'0')+s;
    auto dfs=[&](this auto&&dfs,int p,int r,int lcmid,bool lim)->int {
        if(p==N){
            int L=divs[lcmid];
            return r%L==0;//前缀余数能被已出现的非零数位LCM整除即为美丽数
        }
        if(!lim&&dp[p][r][lcmid]!=-1) return dp[p][r][lcmid];
        int up=lim?num[p]-'0':9;
        int res=0;
        rep1(d,0,up){
            int nr=nxtrem[r][d];
            int nid=(d==0)?lcmid:nxtlcm[lcmid][d];//数位为0时LCM状态不变
            res+=dfs(p+1,nr,nid,lim&&(d==up));
        }
        if(!lim) dp[p][r][lcmid]=res;
        return res;
    };
    return dfs(0,0,divid[1],true);
}

/*=============...solving...=============*/
void solve_by_YOLU(){
    int l,r;
    cin>>l>>r;
    cout<<solve(r)-solve(l-1)<<endl;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(TCASE) cin>>T;
    init();
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/