/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1900 | CLIST: NaN */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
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
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecout(name) for(auto&x:name) cout<<x<<" ";cout<<endl;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define BIG 1e18
// #define mod (int)(998244353)
#define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

constexpr int N=110;
// int mod;
int sz;

struct Matrix{
    int a[N][N];
    Matrix(){
        memset(a,0,sizeof(a));
    }
    Matrix operator*(const Matrix &b)const{
        Matrix res;
        for(int i=1;i<=sz;i++){
            for(int k=1;k<=sz;k++){
                if(a[i][k]==0) continue;
                for(int j=1;j<=sz;j++){
                    res.a[i][j]=(res.a[i][j]+a[i][k]*b.a[k][j])%mod;
                }
            }
        }
        return res;
    }//矩阵乘法核心
};

Matrix I(){
    Matrix res;
    for(int i=1;i<=sz;i++){
        res.a[i][i]=1;
    }
    return res;
}//单位矩阵初始化

Matrix qpow(Matrix base,int b){
    Matrix ans=I();
    while(b){
        if(b&1){
            ans=ans*base;
        }
        base=base*base;

        b>>=1;
    }
    return ans;
}//矩阵快速幂


/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,k;
    cin>>n>>k;
    sz=n;
    vector<int>a(n+1);
    Matrix A;
    rep1(i,1,n) cin>>a[i];
    //popcount(a[i] xor a[j])|3 -> a[i] xor a[j]中1的个数为3的倍数
    //a[]中的n个元素视为n个点,对节点i,j(含i=j),若满足异或条件则连接一条有向边
    //即A[i][j]=1 <=> popcount(a[i] xor a[j])%3=0
    //一个长度为k的xor序列,等价于图中有一条长度为k-1(即路径有k个点)的路径
    //即求: 长度为k-1的路径数 -> A(^t)[i][j]: 节点i到节点j恰好走t步的路径数 -> ans=∑(i:1->n){∑(j:1->n){A(^(k-1))[i][j]}}
    rep1(i,1,n){
        rep1(j,1,n){
            if(__builtin_popcountll(a[i]^a[j])%3==0) A.a[i][j]=1;//建立邻接矩阵
        }
    }
    Matrix ANS=qpow(A,k-1);//转移, A^(k-1)
    int ans=0;
    rep1(i,1,n){
        rep1(j,1,n) ans=(ans+ANS.a[i][j])%mod;//统计所有路径
    }
    cout<<ans;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/