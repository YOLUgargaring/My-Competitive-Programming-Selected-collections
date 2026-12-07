// #pragma GCC optimize("O3")
//KTN code
#include<bits/stdc++.h>
#define int long long int
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define fixout(x) fixed<<setprecision(x)
#define all(x) x.begin(),x.end()
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecgrid(type,name,row,col,val) vector<vector<type>>name(row,vector<type>(col,val))
#define vecube(type,name,row,col,height,val) vector<vector<vector<type>>>name \
                                            (row,vector<vector<type>>(col,vector<type>(height,val)))
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define fastIO ios::sync_with_stdio(0);cin.tie(nullptr);
#define Tcase 0
using namespace std;

constexpr int MX=INT_MAX;
constexpr int MN=INT_MIN;
constexpr int LMX=LLONG_MAX;
constexpr int LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr int BIG=1e18;
// constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr int mod=2017;
/*-------------------------DEFINE WORK END HERE-------------------------*/

class Matrix{
public:
    const static int N=110;
    int a[N][N];
    int sz;

    Matrix(int n):sz(n){
        memset(a,0,sizeof(a));
    }

    Matrix operator*(const Matrix &b)const{
        int n=b.sz;
        Matrix res(n);
        for(int i=0;i<=n;i++){
            for(int k=0;k<=n;k++){
                if(a[i][k]==0) continue;
                for(int j=0;j<=n;j++){
                    res.a[i][j]=(res.a[i][j]+a[i][k]*b.a[k][j])%mod;
                }
            }
        }
        return res;
    }//矩阵乘法核心

    static Matrix I(Matrix base){
        int n=base.sz;
        Matrix res(n);
        for(int i=1;i<=n;i++){
            res.a[i][i]=1;
        }
        return res;
    }//单位矩阵初始化

    static Matrix qpow(Matrix base,int b){
        Matrix ans=Matrix::I(base);
        while(b){
            if(b&1){
                ans=ans*base;
            }
            base=base*base;

            b>>=1;
        }
        return ans;
    }//矩阵快速幂
};

void ktn(){
    int n,m;
    cin>>n>>m;
    // just like EDPC-R,统计点1到各个点走t步的路径数,but！自爆和不动咋处理
    // 不动即浪费了一步,可将图中每个点设一个自环,那自爆呢
    // 咦？自爆可以看作直接移动到一个滚木点0,到了这后不能再走出去了
    // 图中每个点单向连接点0,所有以自爆结尾的方案都可看作走到点0的方案
    // 原图邻接矩阵T,A=T^t,答案即为∑(i:0->n){A[1][i]}
    Matrix tu(n);
    while(m--){
        int u,v;
        cin>>u>>v;
        tu.a[u][v]=tu.a[v][u]=1;
    }
    rep(i,0,n) tu.a[i][i]=1;
    rep(i,1,n) tu.a[i][0]=1;
    int t;
    cin>>t;
    Matrix A=Matrix::qpow(tu,t);
    int ans=0;
    rep(i,0,n) ans=(ans+A.a[1][i])%mod;
    cout<<ans%mod;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}