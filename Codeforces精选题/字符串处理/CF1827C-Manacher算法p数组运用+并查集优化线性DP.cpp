/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 2600 | CLIST: 2607 */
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

int find(int x,vector<int>& p){
	if(p[x]==x) return x;
	else return p[x]=find(p[x],p);
}

void unio(int x,int y,vector<int>& p,vector<int>& h){
	int rx=find(x,p);
	int ry=find(y,p);
	if(rx!=ry) h[rx]<h[ry]?p[rx]=p[ry]:p[ry]=p[rx];
	else{
		p[rx]=p[ry];
		h[ry]++;
	}
}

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
    int n;
    string s;
    cin>>n>>s;
    vector<int>p=Manacher(s);
    vector<int>pt(n+2);
    vector<int>mk(n+1,0);//每个i结尾对应最长回文串中心点
    iota(all(pt),0);
    for(int k=n-1;k>=1;k--){
        int R=p[2*k]/2;//以该点为中心的最长偶数长度回文串半径
        if(R==0) continue;
        int l=k+1;
        int r=k+R;
        int cur=find(l,pt);
        while(cur<=r){
            mk[cur]=k;
            pt[cur]=cur+1;
            cur=find(cur,pt);
        }
    }
    vector<int>dp(n+1,0);
    int ans=0;
    for(int i=1;i<=n;i++){
        if(mk[i]!=0){
            int minlen=2*(i-mk[i]);//最短偶回文串长度
            dp[i]=dp[i-minlen]+1;
        }
        ans+=dp[i];
    }
    cout<<ans<<endl;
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