#ifndef CAR_RENTAL_RENT_CPP
#define CAR_RENTAL_RENT_CPP

#include <string>
#include "car.cpp"

struct Rent {
    std::string rentID, rentStatus;
    Car rentedCar;
};

#endif