/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 2000 | CLIST: 2020 */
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

vector<int> Manacher(string str){
    vector<char>s;
    s.push_back('#');
    for(char c:str){
        s.push_back(c);
        s.push_back('#');
    }
    int n=s.size();
    vector<int>p(n);
    int c=0;
    int r=0;
    int mxl=0;
    int ct=0;
    for(int i=1;i<n-1;i++){
        if(i<=r) p[i]=min(r-i,p[2*c-i]);
        while(i-p[i]-1>=0&&i+p[i]+1<n&&s[i-p[i]-1]==s[i+p[i]+1]) p[i]++;
        if(p[i]+i>r){
            r=p[i]+i;
            c=i;
        }
        if(p[i]>mxl){
            mxl=p[i];
            ct=i;
        }
    }
    return p;
}

/*=============...solving...=============*/
void solve(){
    string s;
    cin>>s;
    int f=1;
    int n=s.size();
    for(int i=1;i<n;i++){
        if(s[i]!=s[i-1]){
            f=0;
            break;
        }
    }
    if(f){
        cout<<"NO"<<endl;
        return;
    }
    vector<int>p=Manacher(s);
    if(p[n]<n){
        cout<<"YES"<<endl<<1<<endl<<s<<endl;
        return;
    }
    for(int i=0;i<n-1;i++){
        bool pre=(p[i+1]>=i+1);
        bool suf=(p[n+i+1]>=n-i-1);
        if(!pre&&!suf){
            cout<<"YES"<<endl<<2<<endl;
            cout<<s.substr(0,i+1)<<" "<<s.substr(i+1)<<endl;
            return;
        }
    }
    cout<<"NO"<<endl;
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