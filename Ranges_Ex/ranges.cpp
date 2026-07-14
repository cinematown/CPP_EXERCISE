#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <functional>
#include <iostream>
#include <list>
#include <ranges>
#include <string>
#include <vector>


using namespace std;
using namespace std::ranges;

template <input_range R, typename Pred>
requires predicate<Pred&, range_reference_t<R>>
size_t count_if_range(R& range, Pred pred)
{
	size_t count = 0;

	for(auto&& value: range){
		if(invoke(pred, value)){
			++count;
		}
	}
	return count;

}

template <input_range R, typename Pred>
requires predicate<Pred&, range_reference_t<R>>
iterator_t<R> find_first_range(R& range, Pred pred)
{
	auto first = std::ranges::begin(range);
	auto last = std::ranges::end(range);

	while(first != last){
		if(invoke(pred, *first)){
			return first;
		}
		++first;
	}

	return first;

}



int main()
{
	vector<int> numbers{1, 2, 3, 4, 5, 6};
	list<int> values{10, 15, 20, 25};
	array<int, 5> fixed{3, 6, 9, 12, 15};
	string text = "embedded";

	cout << count_if_range(numbers, [](int x){
			return x % 2 == 0;
			}) << '\n';
	
	std::cout << count_if_range(values, [](int x) {
        return x > 15;
    }) << '\n';

    std::cout << count_if_range(fixed, [](int x) {
        return x >= 9;
    }) << '\n';

    std::cout << count_if_range(text, [](char c) {
        return c == 'e';
    }) << '\n';

	auto it1 = find_first_range(numbers, [](int x) {
				return x > 4;
			});

	if ( it1 != numbers.end()){
		cout << *it1 << endl;
	}

	return 0;


}
