// #pragma GCC optimize("O3")
//KTN code
#include<bits/stdc++.h>
#define int long long int
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define endl '\n'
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
constexpr bool Tcase=1;
/*-------------------------DEFINE WORK END HERE-------------------------*/

struct Point2D{
    int x;
    int y;

    static int cross(Point2D P,Point2D Q){//计算对于原点O,OP×OQ
        return P.x*Q.y-P.y*Q.x;
    }

    static int dot(Point2D P,Point2D Q){//计算对于原点O,OP·OQ
        return P.x*Q.x+P.y*Q.y;
    }

    static int half(Point2D P){//判断点P位于上半平面还是下半平面
        if(P.y>0||(P.y==0&&P.x>0)) return 0;
        return 1;
    }

    static bool cmp(Point2D A,Point2D B){//极角排序
        int ha=half(A),hb=half(B);
        if(ha!=hb) return ha<hb;
        return cross(A,B)>0;
    }

    static bool inSameHalf(Point2D A,Point2D B,bool circle){//判断A,B是否处于被经过原点直线分为的同一半平面
        int c=cross(A,B);
        int d=dot(A,B);
        if(c>0) return true;
        if(c==0&&d>0&&!circle) return true;
        return false;
    }
};

void ktn(){
    int n;
    cin>>n;
    vector<Point2D>point(n);
    rep(i,0,n-1){
        int x,y;
        cin>>x>>y;
        point[i].x=x;
        point[i].y=y;
    }
    if(n==1){
        cout<<1<<endl;
        return;
    }
    sort(all(point),[](Point2D A,Point2D B){
        return Point2D::cmp(A,B);
    });
    int ans=0,r=0;
    rep(l,0,n-1){
        if(r<l) r=l;
        while(r<l+n){
            int idx=r%n;
            bool circle=(r>=n);
            if(Point2D::inSameHalf(point[l],point[idx],circle)) r++;
            else break;
        }
        ans=max(ans,r-l);
    }
    cout<<ans<<endl;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}