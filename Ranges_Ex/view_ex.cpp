#include <iostream>
#include <ranges>
#include <vector>

int main()
{
	std::vector<int> numbers{1,2,3,4};

	auto result =
		numbers
		| std::views::filter([](int x){
			std::cout << "filter: " << x << '\n';
			return x % 2 == 0;
		  })
		| std::views::transform([](int x){
			std::cout << "transform: " << x << '\n';
			return x * 10;
		  });

	std::cout << "pipeline createad\n" ;

	for(int x: result){
		std::cout << "result : " << x << '\n';
	}

	return 0;

}
