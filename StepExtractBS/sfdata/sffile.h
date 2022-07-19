#ifndef GUARD_SFFILE_H
#define GUARD_SFFILE_H

#include <string>

#include "highfive/H5File.hpp"
namespace H5 = HighFive;

#include "sfchan.h"


class SFFile
{
	public:
		SFFile(std::string fname, std::vector<std::string> ch_names);
		SFFile(std::string fname, std::string ch_name);

		bool advance_pulse();
		std::vector<std::vector<short>> get_current_data();

	private:
		H5::File* file;
		std::string fname;
		std::vector<std::string> ch_names;
		std::vector<SFChan> channels;
}; 

#endif // GUARD_SFFILE_H
