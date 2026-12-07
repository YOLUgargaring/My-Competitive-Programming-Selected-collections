/*Coding by YOLU_gargaring*/
#include<bits/stdc++.h>
#define int long long int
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

string Manacher(string str){
    if(str.empty()) return "";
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
        if(i-p[i]==0){
            if(p[i]>mxl){
                mxl=p[i];
                ct=i;
            }
        }//is prefix
        if(i+p[i]==n-1){
            if(p[i]>mxl){
                mxl=p[i];
                ct=i;
            }
        }//is suffix
    }
    int st=(ct-mxl)/2;
    string anstr=str.substr(st,mxl);
    return anstr;
}

void solve(){
    string s;
    cin>>s;
    int n=s.size();
    int l=0,r=n-1;
    while(l<r&&s[l]==s[r]){
        l++;
        r--;
    }
    if(l>=r){
        cout<<s<<endl;
        return;
    }
    string pre=s.substr(0,l);
    string mid=s.substr(l,r-l+1);
    string suf=r<n-1?s.substr(r+1,n-r):"";
    string midps=Manacher(mid);
    cout<<pre<<midps<<suf<<endl;
}
 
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