/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 2600 | CLIST: 2721 */
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
//#define int __int128
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define td third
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
}//fast input number

inline void write(int x){
    if(x<0){
        putchar('-');
		x=-x;
	}
    if(x>9){
        write(x/10);
	}
    putchar(x%10+'0');
    return;
}//fast output number

inline int mul(int a,int b, int mod){
    int res=0;
    while(b>0){
        if(b&1) res=(res+a)%mod;
        a=(a+a)%mod;
        b>>=1;
    }
    return res;
}//fast mult

inline int exgcd(int a,int b,int &x,int &y){
    if(b==0){
        x=1;
        y=0;
        return a;
    }
    int xt,yt;
    int g=exgcd(b,a%b,xt,yt);
    x=yt;
    y=xt-(a/b)*yt;
    return g;
}

bool exCRT(vector<int> &a,vector<int> &m,int &ans,int &Mod){
    int n=a.size();
    ans=a[0];
    Mod=m[0];
    for(int i=1;i<n;i++){
        int A=a[i];
        int M=m[i];
        int c=(A-ans%M+M)%M;
        int x,y;
        int g=exgcd(Mod,M,x,y);
        if(c%g!=0) return false;//无解情况
        int G=M/g;
        x=(x%G+G)%G;
        x=(x*(c/g))%G;
        ans+=x*Mod;
        Mod*=G;
        ans=(ans%Mod+Mod)%Mod;
    }
    return true;
}//exCRT

/*=============...solving...=============*/
void solve(){
    int n,m,x,y,vx,vy;
    // X(t)=x+t*vx,Y(t)=y+t*vy;
    n=read();
    m=read();
    x=read();
    y=read();
    vx=read();
    vy=read();
    if(vx==0||vy==0){
        if(vx==0&&vy>0&&(x==0||x==n)){
            write(x);
            printf(" ");
            write(m);
        }
        else if(vx==0&&vy<0&&(x==0||x==n)){
            write(x);
            printf(" ");
            write(0);
        }
        else if(vy==0&&vx>0&&(y==0||y==m)){
            write(n);
            printf(" ");
            write(y);
        }
        else if(vy==0&&vx<0&&(y==0||y==m)){
            write(0);
            printf(" ");
            write(y);
        }
        else write(-1);
        return;
    }//special
    int rx=((0-x*vx)%n+n)%n;
    int ry=((0-y*vy)%m+m)%m;
    int t,Mod;//t: the fastest time ball get holl
    vector<int>xy;
    vector<int>md;
    xy.push_back(rx),xy.push_back(ry);
    md.push_back(n),md.push_back(m);
    bool f=exCRT(xy,md,t,Mod);
    if(f){
        int X=x+t*vx;
        int Y=y+t*vy;
        int ansx=(abs(X/n)%2==0)?0:n;
        int ansy=(abs(Y/m)%2==0)?0:m;
        write(ansx);
        printf(" ");
        write(ansy);
    }
    else write(-1);
} 
/*=============...solving...=============*/

signed main(){
    //ios::sync_with_stdio(0);
    //cin.tie(nullptr);
    int T;
    //cin>>T;
	  T=1;
	  while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/