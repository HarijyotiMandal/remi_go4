#ifndef SFCHAN_H
#define SFCHAN_H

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

		//FIXME
		#pragma GCC diagnostic push
		#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
		H5::DataSet pids = H5::DataSet();
		H5::DataSet data = H5::DataSet();
		#pragma GCC diagnostic pop

		size_t array_size;
}; 

#endif // SFCHAN_H
