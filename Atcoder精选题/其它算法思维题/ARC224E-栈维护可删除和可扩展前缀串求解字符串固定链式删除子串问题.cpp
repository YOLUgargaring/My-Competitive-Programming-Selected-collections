/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1352 | CLIST: NaN */
// #pragma GCC optimize("O3,unroll-loops")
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
#define MX LLONG_MAX/2
#define MN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 1

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    string s;
    cin>>s;
    string t="";//模拟栈
    int ans=0;//最终删不掉的留下的字符串长度为答案
    //对于A,随时都能删且一定能被删
    //对于B,尽量和之前的A拼起来被删
    //对于C,尽量和之前的AB拼起来被删
    for(char c:s){
        if(c=='A') t.push_back('A');//单个A一定能被删,ans不加
        else if(c=='B'){
            while(t.size()>0&&t.back()!='A') t.pop_back();
            if(t.size()>0){//如果这个B之前还有A,就可以和这个A一起被删
                t.pop_back();
                t.push_back('B');//能与之前的A拼起来随时被删
            }
            else ans++;//删不掉这个B,ans+1
        }
        else if(c=='C'){
            while(t.size()>0&&t.back()!='B') t.pop_back();
            if(t.size()>0) t.pop_back();//如果这个C之前还有AB,可以和这个AB拼起来一起被删
            else ans++;//删不掉这个C,ans+1
        }
    }
    cout<<ans<<endl;
    //C A B C C B C B A A B C B B B A A B A A B A C A B B C
    //
    //ans=CCBCBBB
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