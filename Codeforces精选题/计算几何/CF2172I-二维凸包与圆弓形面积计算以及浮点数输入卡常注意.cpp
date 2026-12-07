/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 2000 | CLIST: NaN */
/* Problem ID: CF 2172 I | Problem Link: https://codeforces.com/problemset/problem/2172/I  */
/* Frist Meet Time:  2026-09-19 18:26:21 */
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
#define rep(i,l,r,d) for(int i=l;i<=r;i+=d)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(member,from) for(const auto&member:from)
#define vecgrid(type,name,n,m) vector<vector<type>>name(n,vector<type>(m))
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define quit(content) {cout<<content<<endl;return;}
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

const double PI=acos(-1.0);

struct Point2D{
    double x;
    double y;

    bool operator<(const Point2D &o) const{
        if(x!=o.x) return x<o.x;
        return y<o.y;
    }

    bool operator==(const Point2D &o) const{
        return x==o.x&&y==o.y;
    }
};

class Convex2D{//Andrew算法求二维凸包
private:
    int n;
    vector<Point2D>point;
    vector<Point2D>convex;
    double convex_C=-1;
    double convex_S=-1;

public:
    Convex2D(const vector<Point2D> &p){
        n=p.size();
        point=p;
    }

    static double cross(Point2D P,Point2D Q){//计算对于原点O,OP×OQ
        return P.x*Q.y-P.y*Q.x;
    }

    static double cross(Point2D A,Point2D B,Point2D C){//计算叉积AB×AC
        return (B.x-A.x)*(C.y-A.y)-(B.y-A.y)*(C.x-A.x);
    }

    static double dist(Point2D A,Point2D B){//计算A,B两点距离|AB|
        return hypot(A.x-B.x,A.y-B.y);
    }

    static double distPtoLine(Point2D P,Point2D A,Point2D B){//计算点P到直线AB的距离
        // d=|AB×AP|/|AB|
        return fabs(cross(A,B,P))/dist(A,B);
    }

    bool turnLeft(Point2D A,Point2D B,Point2D C){//判断A->B->C是否左转
        return cross(A,B,C)>0;
    }

    void build(){
        sort(point.begin(),point.end());
        point.erase(unique(point.begin(),point.end()),point.end());
        n=point.size();
        if(n<=1){
            convex=point;
            return;
        }
        for(auto P:point){//构造下凸壳
            //非左转弹出
            while(convex.size()>=2&&!turnLeft(convex[convex.size()-2],convex.back(),P)) convex.pop_back();
            convex.push_back(P);
        }
        int t=convex.size();//下凸壳的点数
        for(int i=n-2;i>=0;i--){
            while(convex.size()>=t+1&&!turnLeft(convex[convex.size()-2],convex.back(),point[i])) convex.pop_back();
            convex.push_back(point[i]);
        }
        convex.pop_back();//起点重复计算除去
    }

    double calc_C(){//计算凸包周长
        if(convex_C!=-1) return convex_C;
        double res=0;
        int m=convex.size();
        // C=∑(i:0->m-1){|P[i]P[(i+1) mod m]|}
        for(int i=0;i<m;i++) res+=dist(convex[i],convex[(i+1)%m]);
        convex_C=res;
        return res;
    }

    double calc_S(){//计算凸包围成的面积
        if(convex_S!=-1) return convex_S;
        double res=0;
        int m=convex.size();
        // S=1/2|∑(i:0->m-1){P[i]×P[(i+1) mod m]}|
        for(int i=0;i<m;i++) res+=cross(convex[i],convex[(i+1)%m]);
        res=fabs(res)/2.0;
        convex_S=res;
        return res;
    }

    vector<Point2D> getConvex(){
        return convex;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    double r;
    cin>>n>>r;
    vector<Point2D>p(n);
    for(auto &t:p){//输入整数防卡常...
        int x,y;
        cin>>x>>y;
        t.x=x;
        t.y=y;
    }
    Convex2D cvx(p);
    cvx.build();
    Point2D O{0.0,0.0};
    double ans=0;
    vector<Point2D>hull=cvx.getConvex();
    int m=hull.size();
    //对于凸包的一个边AB,设其到原点O的距离为d,其所在直线与圆的交点为P,Q
    //设θ=∠POQ,则cos(θ/2)=d/r -> θ=2arccos(d/r),则扇形POQ面积S=1/2·r^2·θ=r^2·arccos(d/r)
    //▲POQ面积为d·sqrt(r^2-d^2),则直线PQ割下的圆弓形面积=r^2·arccos(d/r)-d·sqrt(r^2-d^2)
    //若凸包完全在一个半圆内,即原点不在凸包内,咋此时答案为半圆的面积,否则答案为所有圆弓形面积的最大值
    auto OinHull=[&]()->bool {
        if(m<3) return false;
        for(int i=0;i<m;i++){
            if(Convex2D::cross(hull[i],hull[(i+1)%m],O)<=0) return false;
        }
        return true;
    };
    if(!OinHull()){
        cout<<coutfix(12)<<r*r*PI/2.0;
        return;
    }
    // auto bowcutS=[&](Point2D A,Point2D B)->double {
    //     double d=Convex2D::distPtoLine(O,A,B);
    //     return r*r*acos(d/r)-d*sqrt(r*r-d*d);
    // };
    double mind=1e18;
    for(int i=0;i<m;i++){
        Point2D A=hull[i],B=hull[(i+1)%m];
        double cr=Convex2D::cross(A,B);
        double ab=(A.x-B.x)*(A.x-B.x)+(A.y-B.y)*(A.y-B.y);
        mind=min(mind,cr*cr/ab);
    }
    double d=sqrt(mind);
    ans=r*r*acos(d/r)-d*sqrt(r*r-d*d);
    cout<<coutfix(12)<<ans;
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