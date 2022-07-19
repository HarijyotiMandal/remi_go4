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
		template<class T> std::vector<std::vector<T>> get_current_data();

	private:
		H5::File* file;
		std::string fname;
		std::vector<std::string> ch_names;
		std::vector<SFChan> channels;
}; 


template<class T>
std::vector<std::vector<T>> SFFile::get_current_data()
{
	std::vector<std::vector<T>> res;
	res.reserve(channels.size());

	for(auto& ch: channels) {
		auto data = ch.get_current_data<T>();
		res.push_back(data);
	}

	return res;
}


#endif // GUARD_SFFILE_H
