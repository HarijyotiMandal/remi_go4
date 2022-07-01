#ifndef GUARD_BSRECUTILS_H
#define GUARD_BSRECUTILS_H

#include "bsread_receiver/receiver.hpp"

bsrec::message receive_with_catch(bsrec::receiver& rec);

template<typename T>
T to_value(const uint8_t* array)
{
    return *(T*) array;
}

template<typename T>
T* to_array(uint8_t* array)
{
    return (T*) array;
}

#endif // GUARD_BSRECUTILS_H
