/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: $name$ | Problem Link: $url$  */
/* Time:  $date$ $time$ */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
#define usi unsigned int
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
#define range(member,from) for(const auto&member:from)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define quit(content) cout<<content<<endl;return;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MAX/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,q;
    cin>>n>>q;
    vector<vector<int>>pp(2,vector<int>(n+1));
    //pp[0][]:排列P的一对一映射F,即pp[0][i]=P[i]
    //pp[1][]:排列P的反映射F^(-1),计为F',即pp[1][P[i]]=i
    //对于操作1,在F中的修改为交换F[x]和F[y],在F'中的修改为交换F'[P[x]]和F'[P[y]]
    //对于操作2,根据(F^(-1))^(-1)=F,即交换F和F' -> 可用一个切换标记来代替完全交换操作,即指示哪一个为F哪一个为F'的标记
    rep1(i,1,n){
        cin>>pp[0][i];
        pp[1][pp[0][i]]=i;
    }
    int f=0;//切换标记
    while(q--){
        int op;
        cin>>op;
        if(op==1){
            int x,y;
            cin>>x>>y;
            int px=pp[f][x];
            int py=pp[f][y];
            swap(pp[f][x],pp[f][y]);//交换F中的F[x],F[y]
            swap(pp[f^1][px],pp[f^1][py]);//交换F'中的F'[P[x]],F'[P[y]]
        }
        else f^=1;//指示标记切换,两种映射互换
    }
    rep1(i,1,n) cout<<pp[f][i]<<" ";
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(TCASE) cin>>T;
    // init();
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/