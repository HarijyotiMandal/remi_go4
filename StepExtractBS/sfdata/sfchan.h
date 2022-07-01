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
		std::vector<short> get_current_data();
		size_t index = 0;
		size_t n_pulses;

	private:
		H5::File* file;
		std::string name;

		std::shared_ptr<H5::DataSet> pids;
		std::shared_ptr<H5::DataSet> data;

		size_t array_size;
}; 

#endif // GUARD_SFCHAN_H
