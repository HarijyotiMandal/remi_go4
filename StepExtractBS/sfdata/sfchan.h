#ifndef GUARD_SFCHAN_H
#define GUARD_SFCHAN_H

#include <string>

#include "highfive/H5File.hpp"
namespace H5 = HighFive;


class SFChan
{
	public:
		SFChan(); //TODO?
		SFChan(H5::File* file, std::string name);

		long get_current_pid();
		template<class T> std::vector<T> get_current_data();
		size_t index = 0;
		size_t n_pulses;

	private:
		H5::File* file;
		std::string name;

		std::shared_ptr<H5::DataSet> pids;
		std::shared_ptr<H5::DataSet> data;

		size_t array_size;
}; 


template<class T>
std::vector<T> SFChan::get_current_data()
{
	std::vector<std::vector<T>> d;
	data->select({index, 0}, {1, array_size}).read(d);

//	std::cout << "SFChan: data " << name << " " << index << " " << d.size() << "x" << d.at(0).size();
//	for (size_t i=0; i<5; i++) {
//		std::cout << " " << d.at(0).at(i);
//	}
//	std::cout << std::endl;

	return d.at(0);
}


#endif // GUARD_SFCHAN_H
