/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2400 | CLIST: NaN */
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
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(type,name) for(auto&type:name)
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

struct XOR_Basis{//线性基,用最少的数字表示异或空间
    const static int H=62;
    // const static int H=32;
    vector<int>d;//d[i]:当前线性基中最高位为i的代表元素
    int cnt;//线性基的秩(人话,插入到线性基中被有效保留的数的个数)

    XOR_Basis():d(H),cnt(0){}
    XOR_Basis(int n):d(n),cnt(0){}

    bool insert(int x){//将x插入当前线性基
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1LL){
                if(d[i]==0){
                    d[i]=x;
                    cnt++;
                    return true;
                }
                x^=d[i];
            }
        }
        return false;
    }

    bool canXorTo(int x){//数x是否可以用当前线性基中的数表示出来
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1LL){
                if(d[i]==0) return false;
                x^=d[i];
            }
        }
        return true;
    }

    int queryMax(){//查询当前线性基所能异或出的最大值
        int res=0;
        for(int i=d.size()-1;i>=0;i--) res=max(res,res^d[i]);
        return res;
    }

    void copy(vector<int>&a){
        for(int &x:a) insert(x);
    }
};

int qpow(int a,int b, int p){
    int res=1;
    int base=a;
    while(b){
        if(b&1){
            res*=base;
            res%=p;
        }
        base*=base;
        base%=p;
        b>>=1;
    }    
    return res;
}

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,q;
    cin>>n>>q;
    vecin(int,a,n);
    XOR_Basis xbs[n+1];
    XOR_Basis curbs;
    for(int i=0;i<n;i++){
        curbs.insert(a[i]);
        xbs[i+1].copy(curbs.d);
    }
    while(q--){
        int l,x;
        cin>>l>>x;
        int r=xbs[l].cnt;
        //对于长度为前缀L的前缀,查询此前缀的子序列XORSUM=x的子序列个数
        //设当前前缀的线性基的秩为R,则:若x可以被此线性基表示,则当前答案=2^(L-R);否则为0
        if(xbs[l].canXorTo(x)){
            int ans=qpow(2,l-r,mod);
            cout<<ans<<endl;
        }
        else cout<<0<<endl;
    }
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