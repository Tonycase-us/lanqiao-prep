#include<bits/stdc++.h>
using namespace std;
 #define int long long
int dir[4][2]={1,0,-1,0,0,1,0,-1};
const int N=1005;
int dis[N][N][2];
bool ok(char a,int now){
    if(a=='#')return false;
    if(a=='1')return now==1;
    if(a=='0')return now==0;
    return true;
}
int bfs(vector<vector<char>>&g,int sx,int sy,int ex,int ey){
   int n=g.size();
    int m=g[0].size();
    queue<tuple<int,int,int>>q;
    dis[sx][sy][0]=0;
    q.push({sx,sy,0});
    while(!q.empty()){
        auto it=q.front();q.pop();
        int x=get<0>(it);
        int y=get<1>(it);
        int now=get<2>(it);
        if(x==ex&&y==ey)return dis[x][y][now];
        int next=now^1;
        if(ok(g[x][y],next)&&dis[x][y][next]==-1){//原地
            dis[x][y][next]=dis[x][y][now]+1;
            q.push({x,y,next});
        }
        for(int k=0;k<4;k++){//移动
            int nx=x+dir[k][0];
            int ny=y+dir[k][1];
            if(nx<0||nx>=n||ny>=m||ny<0)continue;
            if(!ok(g[nx][ny],next))continue;
            if(dis[nx][ny][next]!=-1)continue;
            dis[nx][ny][next]=dis[x][y][now]+1;
            q.push({nx,ny,next});
        }
    }
    return -1;
}
void solve(){
  int n,m;cin>>n>>m;
    vector<vector<char>>g(n,vector<char>(m));
    int sx=-1,sy=-1,ex=-1,ey=-1;
//     for(int i=0;i<N;i++){
//         for(int j=0;j<N;j++){
//             for(int k=0;k<2;k++){
//                 dis[i][j][k]=-1;
//             }
//         }
//     }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>g[i][j];
            if(g[i][j]=='S'){
                sx=i,sy=j;
            }
            if(g[i][j]=='E'){
                ex=i,ey=j;
            }
            dis[i][j][0]=-1;
            dis[i][j][1]=-1;
        }
    }
    cout<<bfs(g,sx,sy,ex,ey)<<'\n';
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
  cin >> T;
    while(T--){
        solve();
    }
}
