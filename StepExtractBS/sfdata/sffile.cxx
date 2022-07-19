#include "sffile.h"
#include "sfchan.h"

#include <string>
#include <iostream>
#include <algorithm>

#include "highfive/H5File.hpp"
namespace H5 = HighFive;


SFFile::SFFile(std::string fname, std::vector<std::string> ch_names)
: fname(fname), ch_names(ch_names)
{
	file = new H5::File(fname);

	channels.reserve(ch_names.size());
	for(auto& cn: ch_names) {
		SFChan ch = SFChan(file, cn);
		channels.push_back(ch);
	}
}


SFFile::SFFile(std::string fname, std::string ch_name)
: SFFile::SFFile(fname, std::vector<std::string> {ch_name})
{
}


bool SFFile::advance_pulse()
{
	for(auto& ch: channels) {
		ch.index++;
		if (ch.index >= ch.n_pulses) {
			std::cout << "SFFile: read all pulses" << std::endl;
			return false;
		}
	}

	while (true) {
		std::vector<long> pids;
		pids.reserve(channels.size());

		for(auto& ch: channels) {
			auto pid = ch.get_current_pid();
			pids.push_back(pid);
		}

		auto min_pid = *std::min_element(pids.begin(), pids.end());
		auto max_pid = *std::max_element(pids.begin(), pids.end());

		if (min_pid == max_pid) {
//			std::cout << "SFFile: all pids are the same" << std::endl;
			return true;
		}

		std::cout << "SFFile: not all pids are the same -- advancing some more" << std::endl;

		for (size_t i=0; i<pids.size(); i++) {
			if (pids[i] == min_pid) {
				auto& ch = channels[i];
				ch.index++;
				if (ch.index >= ch.n_pulses) {
					std::cout << "SFFile: read all pulses" << std::endl;
					return false;
				}
			}
		}
	}
}


std::vector<std::vector<short>> SFFile::get_current_data()
{
	std::vector<std::vector<short>> res;
	res.reserve(channels.size());

	for(auto& ch: channels) {
		auto data = ch.get_current_data();
		res.push_back(data);
	}

	return res;
}



