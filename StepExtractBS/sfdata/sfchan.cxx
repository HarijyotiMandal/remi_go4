#include "sfchan.h"

#include <string>
#include <iostream>

#include "highfive/H5File.hpp"
namespace H5 = HighFive;


SFChan::SFChan(H5::File* file, std::string name)
: file(file), name(name)
{
	pids = std::make_shared<H5::DataSet>(std::move( file->getDataSet(name + "/pulse_id") ));
	data = std::make_shared<H5::DataSet>(std::move( file->getDataSet(name + "/data") ));

	auto dims = data->getSpace().getDimensions();
	n_pulses = dims[0];
	array_size = dims[1];
}


long SFChan::get_current_pid()
{
	std::vector<long> d;
	auto es = H5::ElementSet({index});
	pids->select(es).read(d);

//	std::cout << "SFChan: pids " << name << " " << index << " " << d.size() << " " << d.at(0) << std::endl;

	return d.at(0);
}


std::vector<short> SFChan::get_current_data()
{
	std::vector<std::vector<short>> d;
	data->select({index, 0}, {1, array_size}).read(d);

//	std::cout << "SFChan: data " << name << " " << index << " " << d.size() << "x" << d.at(0).size();
//	for (size_t i=0; i<5; i++) {
//		std::cout << " " << d.at(0).at(i);
//	}
//	std::cout << std::endl;

	return d.at(0);
}



