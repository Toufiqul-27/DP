#include <bits/stdc++.h>
using namespace std;

void stableMarriage(int n, vector<vector<int>>& menPref,
                    vector<vector<int>>& womenPref,
                    vector<string>& menName, vector<string>& womenName) {
    vector<int> womanPartner(n,-1), manPartner(n,-1), nextProposal(n,0);
    vector<bool> manFree(n,true);
    vector<vector<int>> womanRank(n, vector<int>(n));
    for (int w=0;w<n;w++)
        for (int r=0;r<n;r++)
            womanRank[w][womenPref[w][r]]=r;

    int freeMen=n;
    while(freeMen>0){
        int m=-1;
        for(int i=0;i<n;i++) if(manFree[i]){m=i;break;}
        int w=menPref[m][nextProposal[m]++];
        if(womanPartner[w]==-1){
            womanPartner[w]=m; manPartner[m]=w;
            manFree[m]=false; freeMen--;
        } else {
            int cur=womanPartner[w];
            if(womanRank[w][m]<womanRank[w][cur]){
                womanPartner[w]=m; manPartner[m]=w;
                manFree[m]=false; manFree[cur]=true; manPartner[cur]=-1;
            }
        }
    }
    cout<<"\n--- STABLE MATCHING RESULT ---\n";
    for(int m=0;m<n;m++)
        cout<<menName[m]<<" <--> "<<womenName[manPartner[m]]<<"\n";
}

int main(){
    int n;
    cout<<"Enter number of pairs: "; cin>>n;
    vector<string> men(n), women(n);
    cout<<"Enter men names:\n";
    for(int i=0;i<n;i++){cout<<"Man "<<i<<": ";cin>>men[i];}
    cout<<"Enter women names:\n";
    for(int i=0;i<n;i++){cout<<"Woman "<<i<<": ";cin>>women[i];}
    vector<vector<int>> mp(n,vector<int>(n)), wp(n,vector<int>(n));
    cout<<"Enter men preferences (0-indexed woman numbers):\n";
    for(int i=0;i<n;i++){cout<<men[i]<<": ";for(int j=0;j<n;j++)cin>>mp[i][j];}
    cout<<"Enter women preferences (0-indexed man numbers):\n";
    for(int i=0;i<n;i++){cout<<women[i]<<": ";for(int j=0;j<n;j++)cin>>wp[i][j];}
    stableMarriage(n,mp,wp,men,women);
    return 0;
}