#include <bits/stdc++.h>
using namespace std;


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	unordered_set<string> people;
	people.reserve(n*2);

	for(int i=0; i<n; ++i){
		string name, action;
		cin >> name >> action;
		if(action == "enter"){
			people.insert(name);
		}else{
			people.erase(name);
		}
	}

	vector<string> result;
	result.reserve(people.size());

	for(const auto& name : people){
		result.push_back(name);
	}

	sort(result.begin(), result.end(), greater<string>());

	for(const auto& name : result){
		cout << name << '\n';
	}

	return 0;
}
