/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2200 | CLIST: NaN */
/* Problem ID: CF 965 E | Problem Link: https://codeforces.com/problemset/problem/965/E  */
/* Time:  2026-07-25 13:01:36 */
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
#define Tcase 0

using namespace std;

class Trie {
struct Node{
    unordered_map<char,Node*>child;//存储子节点
    int pass;//记录过该节点的单词数
    int end;//记录以该节点结尾的单词数
    bool isend;//是否为叶子节点
    prque<int>q;//当前子树所有字符串已选前缀的长度,大根堆
    Node():pass(0),end(0),isend(false){}
};
private:
    Node*root;

    Node* shortenDFS(Node*node,int dep){//后序DFS,用于求解最短压缩前缀
        Node*rt=node;
        if(node->isend) rt->q.push(dep);
        for(auto &it:node->child){
            Node*nxt=shortenDFS(it.second,dep+1);
            if(rt->q.size()<nxt->q.size()) swap(rt,nxt);//启发式合并:小堆并入大堆
            while(!nxt->q.empty()){
                rt->q.push(nxt->q.top());
                nxt->q.pop();
            }
        }
        //根节点代表空串,不能被选;字符串结尾节点已经被自身占用,不能再给别的字符串使用
        if(node!=root&&!node->isend){//不是根也不是叶子节点的情况
            rt->q.pop();//删除子树中最深的已选前缀
            rt->q.push(dep);//替换为当前更短的公共前缀
        }
        return rt;
    }

    Node* searchPrefix(string prefix){//查询单词前缀
        Node*node=root;
        for(char c:prefix){
            if(node->child.find(c)==node->child.end()) return nullptr;
            node=node->child[c];
        }
        return node;
    }

public:
    Trie() {
        root=new Node();
    }
    
    void insert(string word) {//添加单词进字典树
        Node*node=root;
        node->pass++;
        for(char c:word){
            if(node->child.find(c)==node->child.end()) node->child[c]=new Node();
            node=node->child[c];
            node->pass++;
        }
        node->end++;
        node->isend=true;
    }

    int countPrefix(string prefix){//查询字典树中以prefix为前缀的单词数
        Node*node=root;
        for(char c:prefix){
            if(node->child.find(c)==node->child.end()) return 0;
            node=node->child[c];
        }
        return node->pass;
    }

    int count_ST_Prefix(string word){//查询字典树中有多少单词和word有相同前缀
        Node*node=root;
        int res=0;
        for(char c:word){
            if(node->child.find(c)==node->child.end()) return res;
            node=node->child[c];
            res+=node->end;
        }
        res+=node->pass-node->end;
        return res;
    }
    
    bool search(string word) {//查询字典树中是否存在单词word
        Node*node=searchPrefix(word);
        return node!=nullptr&&node->isend;
    }
    
    bool startsWith(string prefix) {//查询prefix是否作为字典树中某一单词的前缀
        return searchPrefix(prefix)!=nullptr;
    }

    int querySumLCP(string word){//查询word与字典树中所有字符串的最长公共前缀长度之和
        Node*node=root;
        int res=0;
        for(char c:word){
            if(node->child.find(c)==node->child.end()) break;
            node=node->child[c];
            res+=node->pass;
        }
        return res;
    }

    int minPrefixSum(){//所有字典树中字符串压缩为不同前缀的最小长度和
        Node*rt=shortenDFS(root,0);
        int res=0;
        while(!rt->q.empty()){
            res+=rt->q.top();
            rt->q.pop();
        }
        return res;
    }
};

/*
    每个字符串尽量压缩为更短的前缀且最后所有前缀必须不同
    初始时,每个字符串压缩为自己本身,为初始合法方案 -> 对于每个字符串,把当前选用的自身前缀的长度放入一个大根堆
    从下往上处理Trie(后序DFS): 
    每个节点维护其子树中所有字符串当前选用的前缀长度的大根堆 -> 合并所有子节点的堆(采用启发式合并,小堆并入大堆)
    若当前节点为某个字符串的结尾(字典树叶节点),先把其深度放入堆:使用初始的完整字符串
    若当前节点既不是根也不是叶节点 -> 此节点当前未被选作最短前缀且是该子树内所有字符串的公共前缀 -> 堆顶替换为更短的已选前缀长度
*/

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vecin(string,str,n);
    Trie T;
    range(s,str) T.insert(s);
    cout<<T.minPrefixSum();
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