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
/*-------------------------DEFINE WORK END HERE-------------------------*/

int mod;

class Matrix{
public:
    const static int N=4;
    int a[N][N];
    int sz;

    Matrix(int n):sz(n){
        memset(a,0,sizeof(a));
    }

    Matrix operator*(const Matrix &b)const{
        int n=b.sz;
        Matrix res(n);
        for(int i=1;i<=n;i++){
            for(int k=1;k<=n;k++){
                if(a[i][k]==0) continue;
                for(int j=1;j<=n;j++){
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
    int n;
    cin>>n>>mod;
    // 设dp[i]=Con(i)=dp[i-1]×10^(lg(i)+1)+i,n≤10^6可O(N)递推
    // dp[i]的结果与dp[i-1],i,1有关 -> 递推式类似[dp[i] i+1 1] = [dp[i-1] i 1] × T
    // [1×3]=[1×3]×[3×3] -> 设q=lg(i)+1,T=[10^q 0 0]
    //                                    [1    1 0]
    //                                    [0    1 1]
    // Con(n)对应矩阵[dp[n] n+1 1]=[dp[0] 1 1]×T^n? X! q在转移过程中会变,T不是固定的转移矩阵
    // 所以在转移过程中对T[1][1]进行分段修改,根据lg(i)+1的值分段转移
    // 枚举t=10^q,转移过程中,T的幂数即为min{10^q-10^(q-1),n-10^(q-1)+1}
    Matrix A(3);
    Matrix T(3);
    A.a[1][2]=A.a[1][3]=1;
    T.a[2][1]=T.a[2][2]=T.a[3][2]=T.a[3][3]=1;
    __int128 t=10;
    while(t/10<=n){// t=10^q
        T.a[1][1]=t%mod;
        int k=min((__int128)n,t-1)-t/10+1;
        A=A*Matrix::qpow(T,k);
        t*=10;
    }
    cout<<A.a[1][1]%mod;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}