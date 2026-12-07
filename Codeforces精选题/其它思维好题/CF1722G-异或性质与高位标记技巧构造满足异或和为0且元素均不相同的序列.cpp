/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1500 | CLIST: NaN */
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
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 1

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    int x=0;
    //a[]中 奇数XORSUM=偶数XORSUM -> XORSUM(a)=0
    //构造一个XORSUM为0的序列
    //最简单的思路: 答案为 a[1],a[2],a[3]...a[n-1],XORSUM(a[1]->a[n-1]), 即前面n-1随便取,第n项取前面的异或和
    //但XORSUM(a[1]->a[n-1])可能会等于a[]中前n-1项的某一个
    //由于n<=2×10^5<2^18,所以设置两个不同的只有最高位为1其余位为0的大数作为倒数第二,三项
    //此时前n-3项的XORSUM再和这两个大数异或,得到的结果绝对不会和前n-1项中的重复
    //因为前n-3项不会超过2^18,最高只有18位,两个大数只有最高位为1,且这两个1错开,所以前n-1项的XORSUM绝对会得出一个新数
    //如: 前n-3项XORSUM = 00000000000000xxxxxxxxxxxxxxxxxx
    //        大数2^29  = 00100000000000000000000000000000
    //        大数2^30  = 01000000000000000000000000000000
    //则: 前n-1项XORSUM = 01100000000000xxxxxxxxxxxxxxxxxx,绝对保证和前n-1项不同
    //前n-1项XORSUM最为最后一项,此时前n-1项异或和为XORSUM_1,最后一项也为XORSUM_1,序列异或和为0且每个元素不相等,满足条件
    //为啥选两个大数而不只选一个,因为,若只选一个大数X,如果前n-2项XORSUM=0,则前n-1项XORSUM=0 XOR X=X,此时前n-1项XORSUM不能作为最后一项
    rep1(i,1,n-3){ 
        cout<<i<<" ";
        x^=i;
    }
    cout<<(1<<18)<<" "<<(1<<19)<<" "<<(x^(1<<18)^(1<<19));
    cout<<endl;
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