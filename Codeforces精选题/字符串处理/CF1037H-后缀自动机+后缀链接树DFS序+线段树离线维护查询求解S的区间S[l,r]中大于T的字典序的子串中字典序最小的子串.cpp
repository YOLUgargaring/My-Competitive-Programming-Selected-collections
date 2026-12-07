/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 3200 | CLIST: NaN */
/* Problem ID: CF 1037 H | Problem Link: https://codeforces.com/contest/1037/problem/H  */
/* Frist Meet Time:  2026-08-20 14:18:07 */
// #pragma GCC optimize("O3,unroll-loops")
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
#define itr iterator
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

/* - ↓↓↓ - The Suffix Automaton Template - ↓↓↓ - */
template<typename T> struct SAM{//后缀自动机
    using query_result=typename conditional<is_same<T,char>::value,string,vector<T>>::type;
    struct node{//状态节点
        int len;//该状态对应的最长字串长度
        int link;//该状态的后缀链接
        map<T,int>nxt;//转移列表
        vector<int>gcnt;//当前状态里所有子串在每个字符串中的出现次数(gcnt[i]对应第i个字符串),用于字符串拼接的伪广义SAM
    };
    vector<node>state;//状态节点池
    vector<int>cnt;//当前状态里所有子串的出现次数(一个状态的子串出现次数都相同)
    vector<int>ord;//状态序列,通常按len[v]降序排列
    vector<int>dp;//查询本质不同第K小子串所用DP
    vector<int>dpL;//查询位置不同第K小子串所用DP
    vector<vector<int>>linkTree;//后缀链接树
    vector<int>tin,tout;//对后缀链接树DFS得到的欧拉序
    int maxn;//最大状态数
    int siz;//当前状态数
    int last;//上一个处理的状态
    int differentSub;//当前字符串的本质不同子串个数
    int GSAMstr;//字符串拼接式伪广义SAM所用到的字符串个数
    bool ordBuilt;//标记是否已经构建了按len[v]从大大小排序的状态序列
    bool cntBuilt;//标记是否已经完成了查询子串出现次数所需的cnt构建
    bool dpBuilt;//标记是否已经完成了查询字典序第k小子串所需的DP构建
    bool gcntBuilt;//标记是否已经完成了查询子串在每个字符串中的出现次数所需的gcnt构建
    const string KthSubNotfound="No such line.";//找不到第k小子串输出信息,可直接在此处修改

    SAM(){}

    static vector<char>stringToVecChar(string s){
        vector<char>vec(s.begin(),s.end());
        return vec;
    }

    static vector<vector<char>>stringToVecChar(const vector<string>&str){
        vector<vector<char>>vec(str.size());
        for(int i=0;i<str.size();i++) vec[i]=stringToVecChar(str[i]);
        return vec;
    }

    static vector<T>getSeparators(const vector<vector<T>>&str){
        set<T>used;
        for(const auto&v:str) for(const auto&c:v) used.insert(c);
        vector<T>separator;
        T candidate=numeric_limits<T>::lowest();
        for(int i=0;i<str.size();i++){
            while(used.count(candidate)){
                if(candidate==numeric_limits<T>::max()){
                    cerr<<"Separator Type Error!"<<endl;
                    exit(0);
                }
                candidate++;
            }
            separator.push_back(candidate);
            used.insert(candidate);
            if(candidate!=numeric_limits<T>::max()) candidate++;
        }
        return separator;
    }

    static query_result convertResult(const vector<T>&res){
        if constexpr(is_same<T,char>::value) return string(res.begin(),res.end());
        else return res;
    }

    SAM(const vector<T>&s){//构造字符串或整数序列s的SAM
        int n=s.size();
        initEmpty(n,0);
        for(const auto&c:s) extend(c);
    }
    template<typename U=T,typename enable_if<is_same<U,char>::value,int>::type=0>
    SAM(const string&s):SAM(stringToVecChar(s)){}

    SAM(const vector<vector<T>>&str){//构造序列数组str和分隔符拼接的伪广义SAM
        int m=str.size();
        int totL=m;
        for(int i=0;i<m;i++) totL+=str[i].size();
        vector<T>separator=getSeparators(str);
        initEmpty(totL,m);
        for(int i=0;i<m;i++){
            for(const auto&c:str[i]) extend(c,i);
            extend(separator[i]);
        }
    }
    template<typename U=T,typename enable_if<is_same<U,char>::value,int>::type=0>
    SAM(const vector<string>&str):SAM(stringToVecChar(str)){}

    void initEmpty(int n,int m){//构造只有初始节点的空SAM,m为构建字符串拼接式伪广义SAM的字符串个数,不构建伪广义SAM可传入0
        maxn=2*n+1;
        GSAMstr=m;
        state.assign(maxn,{0,0,{},vector<int>(m,0)});
        cnt.assign(maxn,0);
        state[0].len=0;
        state[0].link=-1;
        siz=1;
        last=0;
        differentSub=0;
        ordBuilt=false;
        cntBuilt=false;
        gcntBuilt=false;
        dpBuilt=false;
    }

    int extend(T c){//在字符串或整数序列末尾新增一个字符或元素更新SAM,并返回当前的最后一个状态
        int cur=siz++;
        state[cur].len=state[last].len+1;
        int p=last;
        while(p!=-1&&!state[p].nxt.count(c)){
            state[p].nxt[c]=cur;
            p=state[p].link;
        }
        if(p==-1) state[cur].link=0;
        else{
            int q=state[p].nxt[c];
            if(state[p].len+1==state[q].len) state[cur].link=q;
            else{
                int clone=siz++;
                state[clone].len=state[p].len+1;
                state[clone].nxt=state[q].nxt;
                state[clone].link=state[q].link;
                while(p!=-1&&state[p].nxt[c]==q){
                    state[p].nxt[c]=clone;
                    p=state[p].link;
                }
                state[q].link=state[cur].link=clone;
            }
        }
        last=cur;
        cnt[last]++;
        //SAM中的一个状态v对本质不同子串个数的贡献为len[v]-len[link[v]]
        differentSub+=state[last].len-state[state[last].link].len;
        ordReset();
        return cur;
    }
    int extend(T c,int id){//带编号插入字符或元素,用于构建字符串拼接式伪广义SAM
        int cur=extend(c);
        state[cur].gcnt[id]++;
        return cur;
    }

    //字符串或整数序列末尾新增字符或元素后状态更新,再次调用buildOrd,buildCnt,buildDP需要重置ord,cnt,dp
    void ordReset(){
        ordBuilt=false;
        cntBuilt=false;
        gcntBuilt=false;
        dpBuilt=false;
    }

    void buildOrd(){//构造按len降序排列的状态序列
        if(ordBuilt) return;
        ord.assign(siz,0);
        iota(ord.begin(),ord.end(),0);
        sort(ord.begin(),ord.end(),[&](int x,int y){return state[x].len<state[y].len;});
        reverse(ord.begin(),ord.end());
        ordBuilt=true;
    }

    void buildCnt(){//统计每个状态子串出现次数
        if(cntBuilt) return;
        buildOrd();
        for(int v:ord){
            if(state[v].link!=-1) cnt[state[v].link]+=cnt[v];
        }
        cntBuilt=true;
    }

    void buildGcnt(){//统计每个状态对应的子串在每个字符串中的出现次数
        if(gcntBuilt) return;
        buildOrd();
        for(int v:ord){
            if(state[v].link!=-1){
                for(int i=0;i<GSAMstr;i++) state[state[v].link].gcnt[i]+=state[v].gcnt[i];
            }
        }
        gcntBuilt=true;
    }

    void buildDP(){
        if(dpBuilt) return;
        buildOrd();
        dp.assign(siz+1,0);
        dpL.assign(siz+1,0);
        buildCnt();
        for(int v:ord){
            dp[v]=(v==0)?0:1;
            dpL[v]=(v==0)?0:cnt[v];
            for(const auto&[c,u]:state[v].nxt) dp[v]+=dp[u];
            for(const auto&[c,u]:state[v].nxt) dpL[v]+=dpL[u];
        }
        dpBuilt=true;
    }

    void buildLinkTree(){//构建后缀链接数并DFS得到欧拉序
        linkTree.assign(siz,{});
        for(int v=1;v<=siz-1;v++) linkTree[state[v].link].push_back(v);
        tin.assign(siz,0);
        tout.assign(siz,0);
        int timer=0;
        auto dfs=[&](int v)->void {//求后缀链接树DFS序
            vector<pair<int,int>>stk;
            stk.push_back({v,0});
            tin[v]=++timer;
            while(!stk.empty()){
                int u=stk.back().first;
                int &idx=stk.back().second;
                if(idx<linkTree[u].size()){
                    int son=linkTree[u][idx++];
                    tin[son]=++timer;
                    stk.push_back({son,0});
                }
                else{
                    tout[u]=timer;
                    stk.pop_back();
                }
            }
        };
        dfs(0);
    }

    int querySubNum(){//查询当前本质不同 子串/连续非空子序列 的个数
        return differentSub;
    }

    int querySub_withoutBan(T ban){//查询当前所有子串/连续非空子序列中不包含字符或元素ban的本质不同 子串/连续非空子序列 个数
        buildOrd();
        vector<int>tdp(siz);
        for(int v:ord){
            int sum=0;
            for(const auto&[c,u]:state[v].nxt){
                if(c==ban) continue;
                sum+=(1+tdp[u]);
            }
            tdp[v]=sum;
        }
        return tdp[0];
    }

    int queryOCC(const vector<T>&t){//查询模式字符串或整数连续非空序列t在主字符串或整数序列中的出现次数
        int v=0;
        for(const auto&c:t){
            if(!state[v].nxt.count(c))
                return 0;
            v=state[v].nxt[c];
        }
        return cnt[v];
    }
    template<typename U=T,typename enable_if<is_same<U,char>::value,int>::type=0>
    int queryOCC(const string&t){//查询模式串t在主串中的出现次数
        return queryOCC(stringToVecChar(t));
    }

    //查询字符串或整数序列的第K小子串:type=0 查询本质不同第K小;type=1 查询位置不同第K小
    //若有多次s的第k小子串查询推荐显式构造 SAM sam(s) 后调用此接口 sam.queryKthSub(k,type)
    query_result queryKthSub(int k,int type){
        vector<T>res;
        buildDP();
        if(type==0){
            if(dp[0]<k){
                if constexpr(is_same<T,char>::value) return KthSubNotfound;
                else return {};
            }
            int v=0;
            while(1){
                int wv=(v==0)?0:1;
                if(k<=wv) return convertResult(res);
                k-=wv;
                bool found=false;
                for(const auto&[c,u]:state[v].nxt){
                    if(k>dp[u]) k-=dp[u];
                    else{
                        res.push_back(c);
                        v=u;
                        found=true;
                        break;
                    }
                }
                if(!found){
                    if constexpr(is_same<T,char>::value) return KthSubNotfound;
                    else return {};
                }
            }
        }
        else if(type==1){
            if(dpL[0]<k){
                if constexpr(is_same<T,char>::value) return KthSubNotfound;
                else return {};
            }
            int v=0;
            while(1){
                int wv=(v==0)?0:cnt[v];
                if(k<=wv) return convertResult(res);
                k-=wv;
                bool found=false;
                for(const auto&[c,u]:state[v].nxt){
                    if(k>dpL[u]) k-=dpL[u];
                    else{
                        res.push_back(c);
                        v=u;
                        found=true;
                        break;
                    }
                }
                if(!found){
                    if constexpr(is_same<T,char>::value) return KthSubNotfound;
                    else return {};
                }
            }
        }
        else{
            cerr<<"Query Type Error!"<<endl;
            exit(0);
        }
        if constexpr(is_same<T,char>::value) return KthSubNotfound;
        else return {};
    }

    //对外接口: 查询两个字符串或整数序列的最长公共子串
    //该接口属于 SAM 类本身,可直接调用 SAMchar::queryLCS(s,t)或SAMint::queryLCS(s,t) 进行LCS查询
    static pair<vector<T>,int> queryLCS(const vector<T>&s,const vector<T>&t){
        SAM<T>sam(s);
        int lenLCS=0;
        int endpos=0;
        int v=0,l=0;
        for(int i=0;i<t.size();i++){
            const T&c=t[i];
            while(v!=-1&&!sam.state[v].nxt.count(c)){
                v=sam.state[v].link;
                if(v!=-1) l=sam.state[v].len;
            }
            if(v==-1){
                v=0;
                l=0;
                continue;
            }
            v=sam.state[v].nxt[c];
            l++;
            if(l>lenLCS){
                lenLCS=l;
                endpos=i;
            }
        }
        if(lenLCS==0) return {{},0};
        vector<T>LCS(t.begin()+endpos-lenLCS+1,t.begin()+endpos+1);
        return {LCS,lenLCS};
    }
    template<typename U=T,typename enable_if<is_same<U,char>::value,int>::type=0>
    static pair<string,int> queryLCS(const string&s,const string&t){
        auto res=queryLCS(stringToVecChar(s),stringToVecChar(t));
        return {string(res.first.begin(),res.first.end()),res.second};
    }

    //对外接口: 查询多个字符串或整数序列的共同最长公共子串
    //该接口属于 SAM 类本身,可直接调用 SAMchar::queryMultiLCS(str)或SAMint::queryMultiLCS(str) 进行多串LCS查询
    static int queryMultiLCS(const vector<vector<T>>&str){
        if(str.empty()) return 0;
        vector<T>base;
        int minlen=INT_MAX/2;
        int idx=0;
        for(int i=0;i<str.size();i++){
            if(str[i].size()<minlen){
                base=str[i];
                minlen=str[i].size();
                idx=i;
            }
        }
        SAM<T>sam(base);
        sam.buildOrd();
        vector<int>best(sam.siz+1);
        vector<int>LCSlen(sam.siz+1);
        for(int v=1;v<=sam.siz;v++) LCSlen[v]=sam.state[v].len;
        for(int i=0;i<str.size();i++){
            if(i==idx) continue;
            fill(best.begin(),best.end(),0);
            const vector<T>&t=str[i];
            int v=0,l=0;
            for(int i=0;i<t.size();i++){
                const T&c=t[i];
                while(v!=-1&&!sam.state[v].nxt.count(c)){
                    v=sam.state[v].link;
                    if(v!=-1) l=sam.state[v].len;
                }
                if(v==-1){
                    v=0;
                    l=0;
                    continue;
                }
                v=sam.state[v].nxt[c];
                l++;
                best[v]=max(best[v],l);
            }
            for(int v:sam.ord){
                int p=sam.state[v].link;
                if(p!=-1) best[p]=max(best[p],min(best[v],sam.state[p].len));
            }
            for(int v=1;v<=sam.siz;v++) LCSlen[v]=min(LCSlen[v],best[v]);
        }
        int res=*max_element(LCSlen.begin(),LCSlen.end());
        return res;
    }
    template<typename U=T,typename enable_if<is_same<U,char>::value,int>::type=0>
    static int queryMultiLCS(const vector<string>&str){
        vector<vector<char>>t=stringToVecChar(str);
        return queryMultiLCS(t);
    }

    //对外接口: 查询字符串或整数序列的 本质不同第K小字典序子串(参数type=0) 或 查询位置不同第K小字典序子串(参数type=1)
    //该接口属于 SAM 类本身,可直接调用 SAMchar::queryKthSub(s,k,type)或SAMint::queryKthSub(s,k,type) 进行s的字典序第k小子串查询
    //若只有单次s的查询第k小子串推荐调用此接口
    static query_result queryKthSub(vector<T>s,int k,int type){
        if(type!=0&&type!=1){
            cerr<<"Query Type Error!"<<endl;
            exit(0);
        }
        SAM<T>sam(s);
        query_result res=sam.queryKthSub(k,type);
        return res;
    }
    template<typename U=T,typename enable_if<is_same<U,char>::value,int>::type=0>
    static string queryKthSub(string s,int k,int type){
        SAM<char>sam(s);
        string res=sam.queryKthSub(k,type);
        return res;
    }

    //对外接口: 查询序列的最小表示,即 字典序最小的循环同构
    //该接口属于 SAM 类本身,可直接调用 SAMchar::queryMinRepresent(s)或SAMint::queryMinRepresent(s) 进行s的最小表示查询
    static query_result queryMinRepresent(const vector<T>&s){
        vector<T>t=s;
        t.insert(t.end(),s.begin(),s.end());
        SAM<T>sam(t);
        sam.buildOrd();
        vector<int>pdp(sam.siz);
        for(int v:sam.ord){
            for(const auto&[c,u]:sam.state[v].nxt) pdp[v]=max(pdp[v],pdp[u]+1);
        }
        vector<T>res;
        int v=0;
        for(int i=0;i<s.size();i++){
            int remain=s.size()-i-1;
            for(const auto&[c,u]:sam.state[v].nxt){
                if(pdp[u]>=remain){
                    res.push_back(c);
                    v=u;
                    break;
                }
            }
        }
        return convertResult(res);
    }
    template<typename U=T,typename enable_if<is_same<U,char>::value,int>::type=0>
    static string queryMinRepresent(const string&s){
        return queryMinRepresent(stringToVecChar(s));
    }
};
template<typename T>SAM(const vector<T>&)->SAM<T>;
SAM(const string&)->SAM<char>;
template<typename T>SAM(const vector<vector<T>>&)->SAM<T>;
SAM(const vector<string>&)->SAM<char>;
using SAMchar=SAM<char>;
using SAMint=SAM<int>;
/* - ↑↑↑ - The Suffix Automaton Template - ↑↑↑ - */

struct SegTree{//线段树(单点修改,区间查询)
    struct node{
        int data=0;//维护的信息
    };
    int n;//线段树维护的区间长度
    vector<node>tree;
    SegTree(int n):n(n),tree((n+1)<<2){}

    void pushup(int root){//更新当前节点
        tree[root].data=max(tree[2*root].data,tree[2*root+1].data);
    }

    void updateP(int root,int l,int r,int p,int v){//单点修改
        if(l==r){
            tree[root].data=max(tree[root].data,v);
            return;
        }
        int md=l+(r-l)/2;
        if(p<=md) updateP(2*root,l,md,p,v);
        else updateP(2*root+1,md+1,r,p,v);
        pushup(root);
    }
    void updateP(int p,int v){updateP(1,1,n,p,v);}//对外接口

    int query(int root,int l,int r,int ql,int qr){//区间查询
        if(ql>r||qr<l) return 0;
        if(ql<=l&&r<=qr) return tree[root].data;
        int md=l+(r-l)/2;
        return max(query(2*root,l,md,ql,qr),query(2*root+1,md+1,r,ql,qr));
    }
    int query(int ql,int qr){return query(1,1,n,ql,qr);}//对外接口
};

struct Tquery{
    string t;
    int l,r,id;
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    string s;
    cin>>s;
    int n=s.size();
    //若不考虑区间限制,设当前查询的T在S上的最大匹配长度为len,匹配即为是S的子串
    //若len=|T|,则T末尾添一个字符c就能大于T的字典序,则只需找出S中的一个子串T+c,且c最小
    //若len<|T|,则T[1,len]与S匹配,T[1,len+1]不匹配,则只需找出一个字符c>T[len+1]且T[1,len]+c与S匹配
    //能找到这样的T[1,len]+c,则其为当前查询答案,否则将匹配长度len减一,重复此操作
    //若最后len=0时都不存在这样的T[1,len]+c,则无法找出字典序比T大且为S子串的字符串,返回-1
    //只在S[L,R]上匹配,设当前状态v的匹配字符串T的长度为d,状态v的结束位置∈endpos(v),若长度为d的子串在p结束,则其起点为p-d+1
    //若其需要完整出现在S[L,R]中,则需要p-d+1≥L即p≥L+d-1,则endpos(v)∩[L+d-1,R]非空,考虑类似P4770的线段树离线维护
    //按查询的右端点R排序,处理当前查询时只加入了原串位置的[1,R],则状态v的最后结束位置maxEnd(v)=max{endpos(v)∩[1,R]}
    //即当maxEnd(v)≥L+d-1时才存在一个合法结束位置
    s="#"+s;
    SAMchar sams;
    sams.initEmpty(n,0);
    vector<int>ends(n+1);
    rep1(i,1,n) ends[i]=sams.extend(s[i]);
    sams.buildLinkTree();
    int q;
    cin>>q;
    vector<Tquery>que(q);
    rep0(i,0,q){
        cin>>que[i].l>>que[i].r>>que[i].t;
        que[i].id=i;
    }
    sort(all(que),[](const Tquery &x,const Tquery &y){return x.r<y.r;});//查询按r排序
    SegTree seg(sams.siz);
    vector<string>ans(q);
    auto check=[&](int v,int len,int L)->bool {//查询对于当前的状态,匹配长度和查询左端点L是否存在合法结束位置
        int mxend=seg.query(sams.tin[v],sams.tout[v]);
        return mxend-len+1>=L;
    };
    int cur=0;
    for(const auto&qs:que){
        while(cur<qs.r){
            cur++;
            seg.updateP(sams.tin[ends[cur]],cur);
        }
        string t="#"+qs.t;
        int m=t.size();
        string res="";
        vector<int>mcst(m);//mcst[i]:T[1,i]匹配到的SAM状态
        auto gnext=[&](int v,char c)->int {//SAM转移
            auto it=sams.state[v].nxt.find(c);
            return it==sams.state[v].nxt.end()?0:it->second;
        };
        int mxlen=0;//T的最大匹配长度
        rep1(i,1,m){
            int u=gnext(mcst[i-1],t[i]);
            if(!u||!check(u,i,qs.l)) break;
            mcst[i]=u;
            mxlen=i;
        }
        bool f=false;
        irep(p,mxlen,0){//从最大匹配长度倒序枚举,前缀匹配越长字典序越小
            int stc=(p==m)?0:t[p+1]-'a'+1;//起始选用字符c,若T已经匹配S[L,R],则可以从a开始选,否则需从大于T[len+1]的第一个字符选
            rep0(i,stc,26){
                char c='a'+i;
                int u=gnext(mcst[p],c);
                if(u&&check(u,p+1,qs.l)){
                    res=t.substr(1,p);
                    res.push_back(c);
                    f=true;
                    break;
                }
            }
            if(f) break;
        }
        ans[qs.id]=f?res:"-1";
    }
    vecoutline(ans);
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