#include <iostream>
#include <stdexcept>
class BoundedCounter {
public:
	explicit BoundedCounter(int max)
		: value_{0},
		  max_{max}
	{
		if (max_ < 0) {
			throw std::invalid_argument{"max must not be negative"};
		}
	}

	int value() const
	{
		return value_;
	}

	int max() const
	{
		return max_;
	}

	bool increment()
	{
		if(value_ == max_){
			return false;
		}

		++value_;
		return true;
	}

	void reset()
	{
		value_ = 0;
	}


private:
	int value_;
	int max_;
};


int main()
{
	BoundedCounter retries{3};
	try{
		BoundedCounter invalid{-1};
	}
	catch (const std::invalid_argument & error) {
		std::cerr << "countruction failed: "
					<< error.what() << '\n';
	}
	while(retries.increment()){
		std::cout << retries.value() << '\n';
	}

	std::cout << "limit reached: "
			  << retries.value() << '/'
			  << retries.max() << '\n';
}

