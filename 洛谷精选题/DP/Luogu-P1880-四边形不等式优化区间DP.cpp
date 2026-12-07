/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define td third
#define prque priority_queue 
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define coutfix(x) fixed<<setprecision(x)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

/*=============...solving...=============*/
void solve(){
    int n;
    cin>>n;
    vector<int>a(n<<1|1);
    vector<int>pre(n<<1|1);//环形开2n
    for(int i=1;i<=n;i++){
        cin>>a[i];
        a[i+n]=a[i];
    }
    for(int i=1;i<=2*n;i++) pre[i]=pre[i-1]+a[i];
    vector<vector<int>>dpmn(n<<1|1,vector<int>(n<<1|1,BIG));
    vector<vector<int>>dpmx(n<<1|1,vector<int>(n<<1|1,0));
    vector<vector<int>>s(n<<1|1,vector<int>(n<<1|1,0));//s[l][r]: dpmin[l][r]取到最小值的分割点
    //代价函数取决于:pre[] -> 决策点具有单调性 -> s[l][r-1]<=s[l][r]<=s[l+1][r]
    for(int i=1;i<=2*n;i++){
        dpmn[i][i]=0;
        dpmx[i][i]=0;
        s[i][i]=i;//单个元素的决策点是它本身
    }
    for(int i=2;i<=2*n;i++){
        for(int l=1;l+i-1<=2*n;l++){
            int r=l+i-1;
            dpmx[l][r]=max(dpmx[l][r-1],dpmx[l+1][r])+pre[r]-pre[l-1];//max的决策点只可能在两端
            // for(int k=l;k<r;k++) dpmn[l][r]=min(dpmn[l][r],dpmn[l][k]+dpmn[k+1][r]+pre[r]-pre[l-1]);
            int kl=s[l][r-1];//决策下界
            int kr=s[l+1][r];//决策上界
            for(int k=kl;k<=kr&&k<r;k++){
                int tmp=dpmn[l][k]+dpmn[k+1][r]+pre[r]-pre[l-1];
                if(tmp<dpmn[l][r]){
                    dpmn[l][r]=dpmn[l][k]+dpmn[k+1][r]+pre[r]-pre[l-1];
                    s[l][r]=k;//更新最好的决策点
                }
            }
        }
    }
    int ansmn=BIG;
    int ansmx=0;
    for(int i=1;i<=n;i++){
        ansmn=min(ansmn,dpmn[i][i+n-1]);//环形取所有长度为n的滑窗区间的最值
        ansmx=max(ansmx,dpmx[i][i+n-1]);
    }
    cout<<ansmn<<endl<<ansmx;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/