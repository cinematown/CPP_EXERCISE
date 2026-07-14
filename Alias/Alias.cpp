#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using SensorID = std::uint32_t;
using SensorName = std::string; 
using SensorReading = std::pair<SensorName, int>;
using SensorTable = std::map<SensorID, int>;

template <typename T>
using SensorList = std::vector<T>;

template <typename T = int>
class Box{
public:
	explicit Box(T value) : value_(value){}
	const T& value() const
	{
		return value_;
	}
private:
	T value_;

}; 

template <typename T, std::size_t N = 16>
requires (N>0 && std::default_initializable<T> && std::copyable<T>)
class RingBuffer{

public:
	bool push(const T& value)
	{
		if(count_ == N) return false;

		data_[tail_] = value;
		tail_ = (tail_ + 1) % N;
		++count_;
		return true;
	}

	bool pop(T& out)
	{
		if(count_ == 0) return false;
		out = data_[head_];
		head_ = (head_ + 1) % N;
		--count_;
		return true;
	}

	std::size_t capacity() const
	{
		return N;
	}

private:
	std::array<T, N> data_{};
	std::size_t head_ = 0;
	std::size_t tail_ = 0;
	std::size_t count_ = 0;

};


int main()
{
	SensorList<SensorReading> readings{
		{"imu", 42},
		{"gps", 30},
		{"camera", 55},
	};

	for(const auto& reading : readings){
		std::cout << reading.first << ": "
				  << reading.second << '\n';
	}

	SensorTable table{
		{1, 42},
		{2, 30}
	};

	Box<> int_box{10};
	Box<double> double_box{3.14};

	std::cout << int_box.value() << std::endl;
	std::cout << double_box.value() << std::endl;

	RingBuffer<int> default_buffer;
	RingBuffer<int, 4> small_buffer;
	
	std::cout << default_buffer.capacity() << std::endl;
	std::cout << small_buffer.capacity() << std::endl;

	return 0;
}
