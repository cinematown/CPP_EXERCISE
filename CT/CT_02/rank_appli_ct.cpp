#include <bits/stdc++.h>
using namespace std;

typedef struct{
    string name;
    int score;
    int solved;
    int penalty;
}Applicant;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Applicant> apcs;
    apcs.reserve(n);

    for(int i=0; i<n; i++)
    {
        string name; int score, solved, penalty;
        cin >> name >> score >> solved >> penalty;
        apcs.push_back({name, score, solved, penalty});
    }

    sort(apcs.begin(), apcs.end(),
        [](const Applicant& a, const Applicant& b){
            if(a.score != b.score)
                return a.score > b.score;
            
            if(a.solved != b.solved)
                return a.solved > b.solved;
            
            if(a.penalty != b.penalty)
                return a.penalty < b.penalty; 
            
            return a.name < b.name;
        });

    for(const Applicant& a : apcs){
        cout << a.name << ' ' << a.score << ' ' << a.solved << ' ' << a.penalty << '\n';
    }

    return 0;

}