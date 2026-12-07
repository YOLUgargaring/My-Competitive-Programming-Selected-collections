/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1900 | CLIST: NaN */
/* Problem ID: CF 455 B | Problem Link: https://codeforces.com/problemset/problem/455/B  */
/* Time:  2026-07-24 13:59:07 */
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
    bool win;//轮到当前玩家位于此节点时是否此局必胜
    bool lose;//轮到当前玩家位于此节点时是否此局必败
    Node():pass(0),end(0),isend(false),win(false),lose(false){}
};
private:
    Node*root;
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
    
    Node* searchPrefix(string prefix){//查询单词前缀
        Node*node=root;
        for(char c:prefix){
            if(node->child.find(c)==node->child.end()) return nullptr;
            node=node->child[c];
        }
        return node;
    }

    void gameDFS(Node *node){//每轮游戏递归
        node->win=false;
        node->lose=false;
        if(node->child.empty()){//当前无子节点必败
            node->lose=true;
            return;
        }
        for(auto &it:node->child){
            Node *nxt=it.second;
            gameDFS(nxt);
            //状态转移
            node->win|=!nxt->win;
            node->lose|=!nxt->lose;
        }
    }

    bool isFirstWin(int k){//判断对于当前字典树,玩k局游戏是否最终先手必胜
        gameDFS(root);
        if(!root->win) return false;
        if(root->lose) return true;
        return k&1;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,k;
    cin>>n>>k;
    Trie T;
    while(n--){
        string s;
        cin>>s;
        T.insert(s);
    }
    //进行k局游戏,最终第k局赢了才是真的赢了,判断最开始的先手/后手谁会真的赢 (巴巴博弈
    //当一个玩家走到一个节点`child.empty()`时,一局游戏结束,该玩家输
    //设Trie节点v中: win[v]:轮到当前玩家位于节点v时是否此局必胜;lose[v]:轮到当前玩家位于节点v时是否此局必败
    //若对于节点v,`child.empty()`时,win[v]=false,lose[v]=true
    //存在一个子节点使得对家走到那无法赢时,当前玩家必胜;反之,存在一个子节点使得对家走到那无法让当前玩家输,当前玩家就可以让自己在本局输
    //所以,若当前玩家走到子节点to时,下轮到对家时:`win[v]|=!win[to];lose[v]|=!lose[to]`
    //对于游戏开始的根节点root:
    //若`win[root]=false`,说明最开始的先手无论如何都赢不了
    //若`win[root]=true,lose[root]=true`,说明最开始的先手可以控制自己在哪一局赢哪一局输,最终一定可以保证在第k局,即最后一局赢
    //若`win[root]=true,lose[root]=false`,说明最开始的先手无法控制自己在哪一轮输,那只有局数k为奇数时,让第k局自己又成为先手才能赢
    cout<<(T.isFirstWin(k)?"First":"Second")<<endl;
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