#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);

    int n, k;
    cin >> n >> k;
    cin.ignore();

    unordered_map<string, int> freq;
    freq.reserve(n*2);

    for(int i=0; i<n; i++)
    {
        string word;
        cin >> word;
        
        if(word.size() < static_cast<size_t>(k)){ //checkpoint
            continue;
        }else{
            freq[word]++;
        }
    }

    //checkpoint
    if (freq.empty()){
        cout << "None\n";
        return 0;
    }

    vector<pair<string,int>> result;
    result.reserve(freq.size());

    for(const auto& [word, count] : freq){
        result.push_back({word,count});
    }

    sort(result.begin(), result.end(),
        [](const auto& a, const auto& b){
            if(a.second != b.second){
                return a.second > b.second;
            }

            if(a.first.size() != b.first.size()){
                return a.first.size() > b.first.size();
            }

            return a.first < b.first;
        });

    for(const auto& [word,count] : result){
        cout << word << ' ' << count << '\n';
    }

    return 0;


}