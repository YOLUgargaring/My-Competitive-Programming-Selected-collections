/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1500 | CLIST: NaN */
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
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

const db M=1e18;
db dp[1<<17][17];

struct point{
    db x;
    db y;
};

db pdis(point a,point b){
    return sqrt((a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y));
}

    // int abg=(a>>b)&1;//a的二进制的第b位是0还是1
    // int ab0=a&~(1<<b);//a的二进制的第b位变成0后原a变成了啥
    // int ab1=a|(1<<b);//a的二进制的第b位变成1后原a变成了啥
    // int abf=a^(1<<b);//a的二进制的第b位取反(是1变0，是0变1)后原a变成了啥

/*=============...solving...=============*/
void solve(){
    int n,m;
    cin>>n>>m;
    int N=n+m;
    //dp[p][i]:访问完p中的位置并停留在位置i的最短时间
    //[p]前n位:城镇访问情况，后m位:加速器访问情况
    //当前状态[p,i]，则转移至下一状态[p,j]的状态转移方程:dp[p|1<<j][j]=min(dp[p|1<<j][j],dp[p][i]+pdis(i,j)/v)
    //原点O(0,0),v初始为1,dp初始状态:dp[1<<i][i]=pdis(O,i)
    //目标状态:所有城镇均被访问,即p的前n位全为1,状压DP后遍历所有dp[p][i]使p的前n位全为1,最里层取min
    vector<point>pt(N);
    for(int i=0;i<N;i++) cin>>pt[i].x>>pt[i].y;
    for(int i=0;i<(1<<N);i++){
        for(int j=0;j<N;j++) dp[i][j]=M;
    }
    point O={0,0};
    for(int i=0;i<N;i++) dp[1<<i][i]=pdis(O,pt[i]);
    for(int p=1;p<(1<<N);p++){
        int boost=0;
        for(int i=0;i<m;i++){
            if((p>>(n+i))&1) boost++;//后m位中有1,加速器+1
        }
        db v=pow((db)2.0,(db)boost);//k个加速器,v=2^k
        for(int i=0;i<N;i++){
            if(!((p>>i)&1)) continue;//必须在访问状态中
            if(dp[p][i]>M-10) continue;//跳过不可达状态
            for(int j=0;j<N;j++){
                if((p>>j)&1) continue;//下一个点不能为已访问过的
                int np=p|(1<<j);
                dp[np][j]=min(dp[np][j],dp[p][i]+pdis(pt[i],pt[j])/v);//状态转移
            }
        }
    }
    int finaly=(1<<n)-1;//目标状态,前n位均为1
    db ans=M;
    for(int p=1;p<(1<<N);p++){
        if((p&finaly)==finaly){//前n位均为1时
            int boost=0;
            for(int i=0;i<m;i++){
                if((p>>(n+i))&1) boost++;//后m位中有1,加速器+1
            }
            db v=pow((db)2.0,(db)boost);//k个加速器,v=2^k
            for(int i=0;i<N;i++){
                if((p>>i)&1){
                    db backt=dp[p][i]+pdis(O,pt[i])/v;
                    ans=min(ans,backt);
                }
            }
        }
    }
    cout<<fixed<<setprecision(10)<<ans;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    //cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/