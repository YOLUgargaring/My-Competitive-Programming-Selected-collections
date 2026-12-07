/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1500 | CLIST: 1503 */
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

/*=============...solving...=============*/
void solve(){
    //10011001
    int n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    for(int i=0;i<n;i++){
        if(s[i]!='?'){
            int p=i%k;
            if(s[p]!='?'&&s[p]!=s[i]){
                cout<<"NO"<<endl;
                return;
            }
            s[p]=s[i];
        }
    }//构建循环节拼接成的字符串
    int c0=0,c1=0;
    for(int i=0;i<k;i++){
        if(s[i]=='0') c0++;
        else if(s[i]=='1') c1++;
    }//统计循环节(s[0-k])中的0和1个数，不能超过循环节长度的一半
    c0<=k/2&&c1<=k/2?cout<<"YES"<<endl:cout<<"NO"<<endl;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T;
    cin>>T;
	//   T=1;
	  while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/