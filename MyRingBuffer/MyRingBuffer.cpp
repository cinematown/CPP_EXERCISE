#include <array>
#include <concepts>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>

using namespace std;

template <typename T, size_t N>
requires (N > 0, default_initializable<T> && copyable<T>)
class RingBuffer{
public:
	bool push(const T& value)
	{
		if(full()){
			return false;
		}
		data_[tail_] = value;
		tail_ = next_index(tail_);
		++count;
		return true;
	}

	bool pop(T& out)
	{
		if(empty()){
			return false;
		}
		out = data_[head_];
		head = next_index(head_);
		--count;
		return false;
	}

	bool empty() const{
		return count_ == 0;
	}

	bool full() const{
		return count_ == N:
	}

	constexpr size_t capacity() const{
		return N;
	}

	template <typename Func>
	requires invocable<Func&, const T&>

private:

};
