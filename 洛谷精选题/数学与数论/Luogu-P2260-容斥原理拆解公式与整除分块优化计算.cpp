/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: NaN | CLIST: NaN */
#include<bits/stdc++.h>
// #define int long long int
#define i32 int32_t
#define i64 int64_t
#define int __int128 //so great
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

const int M=19940417;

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

/*=============...solving...=============*/
void solve(){
    int n,m;
    n=read();
    m=read();
    int inn=0;
    int imm=0;
    int imn=0;
    if(n>m) swap(n,m);
    for(int l=1,r;l<=n;l=r+1){
        if(n/l!=0) r=min(n/(n/l),n);
        else r=n;
        inn+=(l+r)*(n/l)*(r-l+1)/2;
    }
    for(int l=1,r;l<=m;l=r+1){
        if(m/l!=0) r=min(m/(m/l),m);
        else r=m;
        imm+=(l+r)*(m/l)*(r-l+1)/2;
    }
    for(int l=1,r;l<=n;l=r+1){
        if(m/l!=0) r=min(m/(m/l),n);
        else r=n;
        imn+=(l+r)*(m/l)*(r-l+1)/2;
    }
    //∑(i:1->n)∑(j:1->m) n%iXm%j = ∑(i:1->n) n%i * ∑(i:1->m) m%i - ∑(i:1->n) n%i*m%i
    //∑(i:1->n)(n-i*(n/i)) * ∑(i:1->m)(m-i*(m/i)) - ∑(i:1->n)(n-i*(n/i))*(m-i*(m/i))
    //(n^2-∑(i:1->n)(i*(n/i))) * (m^2-∑(i:1->m)(i*(m/i))) - ∑(i:1->n)(n*m-m*i*(n/i)-n*i*(m/i)+i^2*(n/i)*(m/i))
    int S=(n*n-inn)*(m*m-imm);
    int R=0;
    for(int l=1,r;l<=n;l=r+1){
        r=n;
        if(n/l!=0) r=min(n/(n/l),r);
        if(m/l!=0) r=min(m/(m/l),r);
        r=min(min(n/(n/l),m/(m/l)),n);
        int ui=(r*(r+1)*(2*r+1))/6-(l*(l-1)*(2*l-1))/6;
        R+=ui*(n/l)*(m/l);
    }
    int ans=(S-n*n*m+m*inn+n*imn-R)%M;
    write(ans);
} 
/*=============...solving...=============*/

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