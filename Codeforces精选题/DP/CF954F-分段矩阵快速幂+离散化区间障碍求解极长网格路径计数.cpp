/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2100 | CLIST: 2281 */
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

int sz;
struct Matrix{
    const static int N=4;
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

struct obs{
    int row,l,r;
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    sz=3;
    vector<obs>seg(n);
    vector<int>pos;
    pos.push_back(2);
    pos.push_back(m+1);
    rep0(i,0,n){
        cin>>seg[i].row>>seg[i].l>>seg[i].r;
        pos.push_back(seg[i].l);
        pos.push_back(seg[i].r+1);
    }
    sort(all(pos));
    pos.erase(unique(all(pos)),pos.end());//离散化障碍位置
    Matrix DP;//DP:列向量,第i行的值表示当前位于第i行的路径数
    DP.a[2][1]=1;
    int len=pos.size();
    rep0(i,0,len-1){
        int L=pos[i];
        int R=pos[i+1];
        if(L>m) break;
        vector<bool>ban(4,false);
        for(auto &x:seg){
            if(x.l<=L&&x.r>=L) ban[x.row]=true;
        }
        Matrix A;//当前阶段转移矩阵
        /*
            无任何障碍,转移矩阵T=| 1 1 0 |
                                | 1 1 1 |
                                | 0 1 1 |
            i行有障碍,则i行置零
        */
        rep1(j,1,3){
            if(ban[j]) continue;
            A.a[j][j]=1;
            if(j>1) A.a[j][j-1]=1;
            if(j<3) A.a[j][j+1]=1;
        }
        int step=R-L;
        if(step>0) DP=qpow(A,step)*DP;
    }
    int ans=DP.a[2][1]%mod;
    cout<<ans<<endl;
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