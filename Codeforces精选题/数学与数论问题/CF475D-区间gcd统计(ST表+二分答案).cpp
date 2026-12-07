/*Coding by YOLU_gargaring*/
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define prque priority_queue 
#define all(x) x.begin(),x.end()
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while (ch<'0'||ch>'9'){if (ch=='-') f=-1;ch=getchar();}
	while (ch>='0'&&ch<='9'){x=x*10+ch-48;ch=getchar();}
	return x*f;
}

void pre(vector<int>& logn,int M){
	logn[1]=0;
	logn[2]=1;
	for(int i=3;i<M;i++) logn[i]=logn[i/2]+1;
}

void ST(vector<int>& logn,vector<vector<int>>& st,int n,int lgN,int M){
	for(int j=1;j<=lgN;j++){
		for(int i=1;i+(1<<j)-1<=n;i++) st[i][j]=gcd(st[i][j-1],st[i+(1<<(j-1))][j-1]);
	}
}

int query(int l,int r,vector<int>& logn,vector<vector<int>> &st){
    int s=logn[r-l+1];
    return gcd(st[l][s],st[r-(1<<s)+1][s]);
}

void solve(){
    int n;
    cin>>n;
    int M=n+5;
    int lgN=21;
    //vector<int>a(n+1);
    vector<int>logn(M);
	vector<vector<int>>st(M,vector<int>(lgN+1));
	pre(logn,M);
    int x;
	for(int i=1;i<=n;i++){
		cin>>x;
		st[i][0]=x;
	}
	ST(logn,st,n,lgN,M);
    map<int,int>ans;
    for(int l=1;l<=n;l++){
        int r=l;
        while(r<=n){
            int g=query(l,r,logn,st);
            int L=r,R=n,p=r;
            while(L<=R){
                int md=L+(R-L)/2;
                if(query(l,md,logn,st)==g){
                    L=md+1;
                    p=md;
                }
                else R=md-1;
            }
            ans[g]+=(p-r+1);
            r=p+1;
        }
    }
    int q;
    cin>>q;
    while(q--){
        cin>>x;
        cout<<ans[x]<<endl;
    }
} 
 
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T;
    //cin>>T;
	  T=1;
	  while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/