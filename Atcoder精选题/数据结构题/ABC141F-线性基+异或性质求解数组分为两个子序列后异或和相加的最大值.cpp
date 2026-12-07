/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2342 | CLIST: 2342 */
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
#define vecoutline(name) for(auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(auto&x:name) cout<<x<<" ";
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

struct XOR_Basis{//线性基,用最少的数字表示异或空间
    const static int H=61;
    // const static int H=32;
    vector<int>d;//d[i]:当前线性基中最高位为i的代表元素
    vector<int>pos;//pos[i]:该基向量最晚来自哪个位置,最高位i的方向来自第几个元素
    int cnt;//线性基的秩(人话,插入到线性基中被有效保留的数的个数)

    XOR_Basis():d(H),pos(H),cnt(0){}
    XOR_Basis(int n):d(n),pos(n),cnt(0){}//有参构造,n取所有插入元素的最大值的二进制位数

    bool insert(int x){//将x插入当前线性基
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1){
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

    bool insert(int x,int id){//将x插入当前线性基(带位置,用于区间异或查询的插入)
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1){
                if(d[i]==0){
                    d[i]=x;
                    cnt++;
                    pos[i]=id;
                    return true;
                }
                if(pos[i]<id){
                    swap(pos[i],id);
                    swap(d[i],x);
                }
                x^=d[i];
            }
        }
        return false;
    }

    bool canXorTo(int x){//查询给定数x是否能被当前线性基表示,即x是否可以用当前线性基中的数表示出来
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1){
                if(d[i]==0) return false;
                x^=d[i];
            }
        }
        return true;;
    }

    int queryMax(){//查询当前线性基所能异或出的最大值
        int res=0;
        for(int i=d.size()-1;i>=0;i--) res=max(res,res^d[i]);
        return res;
    }

    int queryMax(int L){//查询当前线性基对于原数组排除位置L之前的数所能异或出的最大值(通常用于区间异或查询)
        int res=0;
        for(int i=d.size()-1;i>=0;i--){
            if(pos[i]>=L) res=max(res,res^d[i]);
        }
        return res;
    }

    int queryCount(int x,int n){//查询当前长度为n的数组/前缀的子序列XORSUM=x的子序列个数
        if(canXorTo(x)) return pow(2,n-cnt);//根据题目要求可在此处改为带模快速幂
        return 0;
    }

    void copy(vector<int>&a){//线性基复制,将另一个线性基的d[]复制进一个空线性基
        for(int &x:a) insert(x);
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vector<int>a(n);
    //求数组分为两个不重叠子序列A,B后XORSUM(A)+XORSUM(B)的最大值
    //思路仿LC#3630,对于XORSUM(A)+XORSUM(B)求其最大值,设XORSUM(A)=X,XORSUM(B)=Y,设整个数组U的XORSUM(U)=S
    //则: X+Y= X+(S XOR X)= S+2(X AND ~S)
    //线性基中插入a[i]&~S -> S+2queryMax()即为答案
    int S=0;
    for(int &x:a){
        cin>>x;
        S^=x;
    }
    XOR_Basis xbs;
    for(int &x:a) xbs.insert(x&~S);
    int ans=S+2LL*xbs.queryMax();
    cout<<ans;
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