/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: luogu蓝 | CLIST: NaN */
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define double long double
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

int gaoso(vector<vector<double>>&a,int n){//高斯消元求解线性方程组
	int l;
	int h=0;
	for(l=0;l<n;l++){
		int t=h;
		for(int i=h;i<n;i++){
			if(fabs(a[i][l])-fabs(a[t][l])>E) t=i;//找这列最大绝对值那行(找主元)
		}
		if(fabs(a[t][l])<E) continue;//绝对值最大都为0略过
		for(int i=l;i<=n;i++) swap(a[t][i],a[h][i]);//找出来那行与第一行交换
		for(int i=n;i>=l;i--) a[h][i]/=a[h][l];//这行第一个整成1(归一化)
		for(int i=h+1;i<n;i++){
			if(fabs(a[i][l])>E){
				for(int j=n;j>=l;j--) a[i][j]-=a[h][j]*a[i][l]; //从后往前，将此列h行以下消为0
			}
		}
		h++;
	}
	//判定解
	if(h<n){
		for(int i=h;i<n;i++){
			if(fabs(a[i][n])>E) return 3;//从h起有一个A[i][n]!=0，无解
		}
		return 2;//解不唯一
	}
	for(int i=n-1;i>=0;i--){
		for(int j=i+1;j<n;j++) a[i][n]-=a[j][n]*a[i][j]; //得出的A[i][n]作为x_i(回代)
	}
	return 1;//有唯一解，结果保存在A[i][n]中
}

/*=============...solving...=============*/
void solve(){
    int n;
	cin>>n;
    /*
        n维球心O(x1,x2...xn),半径R,n+1个在球面上的点(第i个点的坐标为pt[i][1],pt[i][2]...pt[i][n])
        则(x1-pt[i][1])^2+(x2-pt[i][2])^2+...+(xn-pt[i][n])^2=R^2,含二次项,无法直接高斯消元
        通过相邻两式相减消去二次项,对于方程i和方程i+1,有:∑(j:1->n){(xj-pt[i][j])^2}=∑(j:1->n){(xj-pt[i+1][j])^2}
        化简后得到:∑(j:1->n){2*(pt[i+1][j]-pt[i][j])*xj}=∑(j:1->n){(pt[i+1][j])^2-(pt[i][j])^2}
        增广矩阵A的第i行前n列为2*(pt[i+1][j]-pt[i][j]),第i行第n+1列为∑(j:1->n){(pt[i+1][j])^2-(pt[i][j])^2}
    */
	vector<vector<double>>pt(n+1,vector<double>(n));
    vector<vector<double>>a(n,vector<double>(n+1));
    for(int i=0;i<=n;i++){
        for(int j=0;j<n;j++) cin>>pt[i][j];
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            a[i][j]=2.0*(pt[i+1][j]-pt[i][j]);
            a[i][n]+=(pt[i+1][j]*pt[i+1][j]-pt[i][j]*pt[i][j]);
        }
    }
    int f=gaoso(a,n);
    if(f==1){
        for(int i=0;i<n;i++) cout<<fixed<<setprecision(3)<<a[i][n]+E<<(i==n-1?"":" ");
    }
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