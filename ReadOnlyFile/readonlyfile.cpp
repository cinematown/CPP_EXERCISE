#include <unistd.h>
#include <iostream>
#include <fcntl.h>
#include <system_error>
#include <cerrno>
#include <utility>

class ReadOnlyFile {
public:
	//resource acquisition
	explicit ReadOnlyFile(const char* path)
		: fd_{::open(path, O_RDONLY)}
	{
		//class invariant
		if(fd_ == -1){
			throw std::system_error{
				errno, std::generic_category(), "open"
			};
		}
	}

	//resource ownership
	//automatic resource release
	~ReadOnlyFile() noexcept
	{
		if(fd_ >= 0) {
			::close(fd_);
		}
	}

	ReadOnlyFile(const ReadOnlyFile&) = delete;
	ReadOnlyFile& operator=(const ReadOnlyFile&) = delete;

	ReadOnlyFile(ReadOnlyFile&& other) noexcept
		:fd_{std::exchange(other.fd_, -1)}
	{
	}

	ReadOnlyFile& operator=(ReadOnlyFile&& other) noexcept
	{
		if(this != &other){
			if(fd_ >= 0){
				::close(fd_);
			}
			fd_ = std::exchange(other.fd_, -1);
		}

		return *this;
	}
	
	bool vaild() const noexcept
	{
		return fd_ >= 0;
	}


	int fd() const noexcept
	{
		return fd_;
	}
private:
	int fd_{-1};
};



void print_prefix(const char* path)
{
    ReadOnlyFile file{path};

    char buffer[64];

    const ssize_t count =
        ::read(file.fd(), buffer, sizeof buffer);

    if (count == -1) {
        throw std::system_error{
            errno,
            std::generic_category(),
            "read"
        };
    }

    if (count == 0) {
        std::cout << "empty file\n";
        return;
    }

    std::cout.write(
        buffer,
        static_cast<std::streamsize>(count)
    );

    std::cout << '\n';
}

int main()
{
    try {
        print_prefix("example.txt");
    }
    catch (const std::system_error& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
