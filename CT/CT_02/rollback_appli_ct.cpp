#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> applicants;
    applicants.reserve(n);

    for(int i=0; i<n; i++)
    {
        int score;
        cin >> score;
        applicants.push_back({score, i});
    }

    sort(applicants.begin(), applicants.end(), 
        [](const auto& a, const auto& b ){
            return a.first > b.first;
        });
    
    vector<int> rank(n);

    for(int sorted_index=0; sorted_index<n; sorted_index++)
    {
        int orgin_index = applicants[sorted_index].second;
        rank[orgin_index] = sorted_index + 1;
    }

    for(int i: rank)
    {
        cout << i << ' ';
    }

    return 0;

}