// #pragma GCC optimize("O3")
//KTN code
#include<bits/stdc++.h>
#define int long long int
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define fixout(x) fixed<<setprecision(x)
#define all(x) x.begin(),x.end()
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecgrid(type,name,row,col,val) vector<vector<type>>name(row,vector<type>(col,val))
#define vecube(type,name,row,col,height,val) vector<vector<vector<type>>>name \
                                            (row,vector<vector<type>>(col,vector<type>(height,val)))
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define coutfix(x) fixed<<setprecision(x)
#define fastIO ios::sync_with_stdio(0);cin.tie(nullptr);
using namespace std;

constexpr int MX=INT_MAX;
constexpr int MN=INT_MIN;
constexpr int LMX=LLONG_MAX;
constexpr int LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr int BIG=1e18;
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

void ktn(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>tu(n+1);
    vector<int>ind(n+1);
    map<int,int>mp;
    vector<int>ans;
    auto toposort=[&]()->int {
        ans.clear();
        queue<int>q;
        vector<int>in(ind);
        rep(i,1,n){
            if(in[i]==0) q.push(i);
        }
        bool sortt=true;
        while(!q.empty()){
            if(q.size()>1) sortt=false;//多候选0入读,顺序不唯一,没排完
            int u=q.front();
            ans.push_back(u);
            q.pop();
            for(int v:tu[u]){
                in[v]--;
                if(in[v]==0) q.push(v);
            }
        }
        if(ans.size()<n) return 0;//没把所有点装进去,有环
        return sortt?1:-1;
    };
    rep(i,1,m){
        string shi;
        cin>>shi;
        int u=shi[2]-'A'+1;
        int v=shi[0]-'A'+1;
        tu[u].push_back(v);
        ind[v]++;
        int hast=toposort();
        if(hast==1){
            reverse(all(ans));
            string str="";
            for(int c:ans) str+=char(c+'A'-1);
            cout<<"Sorted sequence determined after "<<i<<" relations: "<<str<<".";
            return;
        }
        else if(hast==-1) continue;
        else if(hast==0){
            cout<<"Inconsistency found after "<<i<<" relations.";
            return;
        }
    }
    cout<<"Sorted sequence cannot be determined.";
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}