#include "bsrecutils.h"

#include <iostream>
#include <stdexcept>

#include "bsread_receiver/receiver.hpp"


bsrec::message receive_with_catch(bsrec::receiver& rec)
{
    try {
        return rec.receive();
    }
    catch(std::runtime_error& e) {
        std::cout << ">>>>> " << e.what() << std::endl;
        return bsrec::empty_message();
    }
}



