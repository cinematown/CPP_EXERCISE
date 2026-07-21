#include <bits/stdc++.h>
using namespace std;

int main()
{

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 0;
    cin >> n;

    vector<int> values;

    for(int i=0; i<n; i++)
    {
        int value;
        cin >> value;
        values.push_back(value);
    }


    vector<int> coords = values;

    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()),
                coords.end());
    
    for(int value: values)
    {
        int compressed =
            lower_bound(coords.begin(), coords.end(), value) - coords.begin();
        
        cout << compressed << ' ';
    }
}