#include <algorithm>
#include <iostream>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>


class Sensor{
public :
	Sensor(int id, std::string name, int value)
		:id_{id},
		 name_{std::move(name)},
		 value_{value}
	{
		if(id_<0)
			throw std::invalid_argument{"id negative"};
		if(value_< 0)
			throw std::invalid_argument{"value negative"};		
	}

	int id() const noexcept
	{
		return id_;
	}

	const std::string& name() const noexcept
	{
		return name_;
	}

	int value() const noexcept
	{
		return value_;
	}

	void update_value(int new_value)
	{
		if(new_value < 0){
			throw std::invalid_argument{"value negative"};
		}
		value_ = new_value;
	}

private:
	int id_;
	std::string name_;
	int value_;

};

struct Event{
	int sensor_id;
	std::string sensor_name;
	int old_value;
	int new_value;
};

class EventDispatcher{
public:
	using Handler = std::function<void(const Event&)>;

	void add_handler(Handler handler)
	{
		handlers_.push_back(std::move(handler));
	}

	void dispatch(const Event& event) const
	{
		for(const auto& handler : handlers_){
			handler(event);
		}
	}

private:
	std::vector<Handler> handlers_;

};


class SensorRegistry{
public:
	explicit SensorRegistry(EventDispatcher& dispatcher)
		:dispatcher_{dispatcher}
	{
	}

	void add_sensor(Sensor sensor)
	{
		sensors_.push_back(std::move(sensor));
	}

	bool update_sensor_value(int id, int new_value)
	{
		auto it = std::find_if(
				sensors_.begin(),
				sensors_.end(),
				[id](const Sensor& sensor){
					return sensor.id() == id;
				}
			);
		
		if(it == sensors_.end()){
			return false;
		}

		const int old_value = it->value();
		
		it->update_value(new_value);

		dispatcher_.dispatch(
			Event{
				it->id(),
				it->name(),
				old_value,
				it->value()
			}
		);

		return true;
	}

	int count_value_at_least(int threshold) const
	{
		return static_cast<int>(
			std::count_if(
				sensors_.begin(), 
				sensors_.end(),
				[threshold](const Sensor& sensor){
					return sensor.value() >= threshold;
				}
			)
		);
	}

	void sort_by_value_desc()
	{
		std::sort(
			sensors_.begin(), 
			sensors_.end(),
			[](const Sensor& a, const Sensor& b){
				return a.value() > b.value();
			}

		);
	}

	void print_all() const
	{
		for(const auto& sensor : sensors_){
			std::cout << sensor.id() << ' '
					  << sensor.name() << ' '
					  << sensor.value() << '\n';
		}
	}

private:
	EventDispatcher& dispatcher_;
	std::vector<Sensor> sensors_;

};


int main()
{
	try{
		EventDispatcher dispatcher;

		dispatcher.add_handler(
			[](const Event& event){
				std::cout << "[event]"
						  << event.sensor_name << ": "
						  << event.old_value << " -> "
						  << event.new_value << '\n';
			}
		);
		
		std::string prefix{"[sensor-log]"};
		
		dispatcher.add_handler(
			[prefix](const Event& event){
				std::cout << prefix << ' '
						  << "id= " << event.sensor_id
						  << ", name= " << event.sensor_name << '\n';
			}
		);

		SensorRegistry registry{dispatcher};

		registry.add_sensor(Sensor{1, "temp0", 42});
        registry.add_sensor(Sensor{2, "press0", 77});
        registry.add_sensor(Sensor{3, "imu0", 30});
        registry.add_sensor(Sensor{4, "battery0", 55});

        std::cout << "initial sensors\n";
        registry.print_all();

        std::cout << "---\n";

        registry.update_sensor_value(1, 60);
        registry.update_sensor_value(3, 90);

        std::cout << "---\n";

        const int threshold = 50;

        std::cout << "count >= " << threshold
                  << ": "
                  << registry.count_value_at_least(threshold)
                  << '\n';

        std::cout << "---\n";

        registry.sort_by_value_desc();

        std::cout << "sorted sensors\n";
        registry.print_all();		


	}catch(const std::exception& error){
		std::cerr << error.what() << '\n';
		return 1;
	}
}
