#ifndef CAR_RENTAL_CAR_CPP
#define CAR_RENTAL_CAR_CPP

#include <string>

struct Car {
    std::string carID, carModel, plateNo;
    int dailyValue;
    bool occupied = false;
};

#endif