#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    
    int n;
    cin >> n;
    cin.ignore();  
    
    vector<pair<int, int>> list;
    list.reserve(n*2);

    for(int i=0; i<n; i++)
    {
        int score;
        cin >> score;
        list.push_back({i+1, score});
    }

    sort(list.begin(), list.end(),
        [](const auto& a, const auto& b){
            if(a.second != b.second){
                return a.second > b.second;
            }
            return a.first < b.first;
        });

    for(const auto& [num, score] : list){
        cout << num << ' ' << score << '\n';
    }

    return 0;

}