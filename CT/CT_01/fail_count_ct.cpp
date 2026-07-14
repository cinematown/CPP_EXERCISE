#include <bits/stdc++.h>
using namespace std;

static string get_value(const string& log, const string& key)
{
    string pattern = key + '=';

    size_t start;
    start = log.find(pattern);
    start += pattern.size();

    size_t end;
    end = log.find('&', start);

    if(end == string::npos){
        return log.substr(start);
    }

    return log.substr(start, end-start);


}

int main(){
    ios::sync_with_stdio(false);
    
    int n;
    cin >> n;
    cin.ignore();

    unordered_map<string, int> fail_count;
    fail_count.reserve(n*2);
    
    for(int i=0; i<n; i++)
    {
        string log;
        getline(cin, log);
        
        string path = get_value(log, "path");
        int status = stoi(get_value(log, "status"));
        
        if(status >= 400)
        {
            fail_count[path]++;
        }
    }

    if(fail_count.empty())
    {
        cout << "none\n";
        return 0;
    }

    vector<pair<string,int>> result;

    for(const auto& [path,count] : fail_count)
    {
        result.push_back({path,count});
    }

    sort(result.begin(), result.end(),
        [](const auto& a, const auto& b){
            if(a.second != b.second){
                return a.second > b.second;
            }
            return a.first < b.first;
        });
    
    for(const auto& [path,count] : result)
    {
        cout << path << ' ' << count << '\n';
    }

    return 0;
    
}