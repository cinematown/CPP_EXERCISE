#include <concepts>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
concept AddabletoSelf = requires(T a, T b){
	{ a + b } -> std::convertible_to<T>;
};


template <typename T>
concept HasSize = requires(const T& value){
	{ value.size() } -> std::convertible_to<std::size_t>;
};

template <typename T>
concept Printable = requires(std::ostream& os, const T& value){
	{ os << value } -> std::same_as<std::ostream&>;
};

template <AddabletoSelf T>
T add(T a, T b)
{
	return a + b;
}

template <HasSize T>
std::size_t get_size(const T& value)
{
	return value.size(); 
}

template <Printable T>
void print_value(const T& value)
{
	std::cout << value << '\n';
}


struct Sensor {
	int id;
	int value;
};

int main()
{
    std::cout << add(1, 2) << '\n';
    std::cout << add(std::string("temp"), std::string("_sensor")) << '\n';

    std::string name = "sensor";
    std::vector<int> values{1, 2, 3};

    std::cout << get_size(name) << '\n';
    std::cout << get_size(values) << '\n';

    print_value(42);
    print_value(std::string("ok"));

    Sensor s{1, 100};

	return 0;
}
