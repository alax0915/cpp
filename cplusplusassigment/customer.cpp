#include <string>
#include "rent.cpp"

struct Customer {
    std::string customerID, customerName, phoneNumber;
    Rent rent[3];
    int rentCount{0};
};