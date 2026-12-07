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

const int MAXN=4e5+5;
const int MAXM=4e5+5;
const int z=26;

class ACauto {
public:
    int32_t node[MAXN][z];
    int32_t fail[MAXN];
    int32_t tot;           
    int32_t cnt[MAXM];
    void CrACauto() {
        for(int32_t i=0;i<=tot;i++){
            memset(node[i],0,sizeof(node[i]));
            fail[i]=cnt[i]=0;
        }
        tot=0;
    }
    
    void insert(string word) {
        int32_t u=0;
        for(char c:word){
            int32_t v=c-'a';
            if(!node[u][v]){
                tot++;
                node[u][v]=tot;
            }
            u=node[u][v];
        }
        cnt[u]++;
    }
    void build() {
        queue<int32_t>q;
        for(int i=0;i<z;i++){
            if(node[0][i]){
                fail[node[0][i]]=0;
                q.push(node[0][i]);
            }
        }
        while(!q.empty()){
            int32_t u=q.front();
            q.pop();
            cnt[u]+=cnt[fail[u]];
            for(int32_t i=0;i<z;i++){
                if(node[u][i]){
                    fail[node[u][i]]=node[fail[u]][i];
                    q.push(node[u][i]);
                }
                else node[u][i]=node[fail[u]][i];
            }
        }
    }
    void query(string &text,vector<int>&res) {
        int32_t u=0;
        for(int32_t i=0;i<text.size();i++){
            int32_t v=text[i]-'a';
            u=node[u][v];
            res[i]+=cnt[u];
        }
    }
};

ACauto ac1,ac2;//大空间开销变量定义在全局

void solve() {
    string t;
    cin>>t;
    int n;
    cin>>n;
    ac1.CrACauto();
    ac2.CrACauto();
    vector<string>strs(n);
    for(int i=0;i<n;i++) cin>>strs[i];
    for(string &s:strs) ac1.insert(s);
    for(string &s:strs){
        reverse(s.begin(),s.end());
        ac2.insert(s);
    }
    int m=t.size();
    vector<int>L(m);
    vector<int>R(m);
    ac1.build();
    ac2.build();
    ac1.query(t,L);
    reverse(t.begin(),t.end());
    ac2.query(t,R);
    reverse(R.begin(),R.end());
    int ans=0;
    for(int i=0;i<m-1;i++) ans+=L[i]*R[i+1];
    cout<<ans;
} 
 
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T;
    //cin>>T;
	   T=1;
       int n;
	  while(T--) solve();
    return 0;
}