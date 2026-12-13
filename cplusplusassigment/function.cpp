#include <iostream>
#include <cstdlib>
#include <string>
using namespace std;

#include "customer.cpp"

struct function {
    const int MAX_CUSTOMERS = 1000;
    const int MAX_CARS = 1000;
    Customer allCustomers[1000];
    int customerCount = 0;
    Car allCars[1000];
    int carCount = 0;

    bool validate_customer(Customer& customer) {
        if (customer.customerID == "") {
            cout << "Customer ID is required." << endl;
            return false;
        }

        for (int i = 0; i < customerCount; i++) {
            if (allCustomers[i].customerID == customer.customerID) {
                cout << "That customer ID is already used." << endl;
                return false;
            }
        }

        if (customer.customerName == "") {
            cout << "Customer name is required." << endl;
            return false;
        }

        if (customer.phoneNumber == "") {
            cout << "Phone number is required." << endl;
            return false;
        }

        return true;
    }

    bool validate_car(const Car& car) {
        if (car.carID == "") {
            cout << "Car ID is required." << endl;
            return false;
        }

        for (int i = 0; i < carCount; i++) {
            if (allCars[i].carID == car.carID) {
                cout << "That car ID is already used." << endl;
                return false;
            }
        }

        if (car.carModel == "") {
            cout << "Car model is required." << endl;
            return false;
        }

        if (car.dailyValue <= 0) {
            cout << "Daily value must be greater than 0." << endl;
            return false;
        }

        if (car.plateNo == "") {
            cout << "Plate number is required." << endl;
            return false;
        }

        return true;
    }

    bool customer_id_exists(const string& customerID) {
        for (int i = 0; i < customerCount; i++) {
            if (allCustomers[i].customerID == customerID) {
                return true;
            }
        }
        return false;
    }

    bool validate_rent(Rent& rent) {
        if (rent.rentID == "") {
            cout << "Rental ID is required." << endl;
            return false;
        }

        for (int i = 0; i < customerCount; i++) {
            for (int j = 0; j < allCustomers[i].rentCount; j++) {
                if (allCustomers[i].rent[j].rentID == rent.rentID) {
                    cout << "That rental ID is already used." << endl;
                    return false;
                }
            }
        }

        return true;
    }

    void register_car(Car& car) {
        if (carCount >= MAX_CARS) {
            cout << "The car list is full." << endl;
            return;
        }

        cout << "Enter car ID: ";
        getline(cin, car.carID);

        cout << "Enter car model: ";
        getline(cin, car.carModel);

        cout << "Enter daily value: ";
        cin >> car.dailyValue;
        cin.ignore();

        cout << "Enter plate number: ";
        getline(cin, car.plateNo);

        car.occupied = false;

        if (validate_car(car) == false) {
            cout << "Car was not registered." << endl;
            return;
        }

        allCars[carCount] = car;
        carCount++;
        cout << "Car registered successfully." << endl;
    }

    void register_customer(Customer& customer) {
        if (customerCount >= MAX_CUSTOMERS) {
            cout << "The customer list is full." << endl;
            return;
        }

        cout << "Enter customer ID: ";
        getline(cin, customer.customerID);

        cout << "Enter customer name: ";
        getline(cin, customer.customerName);

        cout << "Enter phone number: ";
        getline(cin, customer.phoneNumber);

        customer.rentCount = 0;

        if (validate_customer(customer) == false) {
            cout << "Customer was not registered." << endl;
            return;
        }

        allCustomers[customerCount] = customer;
        customerCount++;
        cout << "Customer registered successfully." << endl;
    }

    void return_car(Rent& rent, Car& car) {
        string customerID;
        string rentID;
        string carID;

        cout << "Enter Customer ID: ";
        getline(cin, customerID);

        if (customer_id_exists(customerID) == false) {
            cout << "No customer has that ID." << endl;
            return;
        }

        int customerIndex = -1;
        for (int i = 0; i < customerCount; i++) {
            if (allCustomers[i].customerID == customerID) {
                customerIndex = i;
            }
        }

        if (allCustomers[customerIndex].rentCount <= 0) {
            cout << "This customer has no rentals." << endl;
            return;
        }

        cout << "Enter Rent ID: ";
        getline(cin, rentID);

        int rentIndex = -1;
        for (int i = 0; i < allCustomers[customerIndex].rentCount; i++) {
            Rent& currentRent = allCustomers[customerIndex].rent[i];
            if (currentRent.rentID == rentID && currentRent.rentStatus == "Active") {
                rentIndex = i;
            }
        }

        if (rentIndex < 0) {
            cout << "That rental is not active." << endl;
            return;
        }

        cout << "Enter Car ID to return: ";
        getline(cin, carID);

        Rent& currentRent = allCustomers[customerIndex].rent[rentIndex];
        if (currentRent.rentedCar.carID != carID) {
            cout << "That car does not belong to this rental." << endl;
            return;
        }

        int carIndex = -1;
        for (int i = 0; i < carCount; i++) {
            if (allCars[i].carID == carID) {
                carIndex = i;
            }
        }

        if (carIndex < 0) {
            cout << "No car record matches that ID." << endl;
            return;
        }

        allCars[carIndex].occupied = false;
        car = allCars[carIndex];
        currentRent.rentStatus = "Completed";
        rent = currentRent;

        for (int i = rentIndex; i < allCustomers[customerIndex].rentCount - 1; i++) {
            allCustomers[customerIndex].rent[i] =
                allCustomers[customerIndex].rent[i + 1];
        }
        allCustomers[customerIndex].rentCount--;

        cout << "The car has been returned." << endl;
    }

    void display_customer(const Customer& customer) {
        cout << "Customer ID   : " << customer.customerID << endl;
        cout << "Customer Name : " << customer.customerName << endl;
        cout << "Phone Number  : " << customer.phoneNumber << endl;
        cout << "Active Rents  : " << customer.rentCount << endl;
    }

    void display_all_customers() {
        if (customerCount == 0) {
            cout << "No customers are registered." << endl;
            return;
        }

        cout << "Registered Customers" << endl;
        for (int i = 0; i < customerCount; i++) {
            cout << i + 1 << ". ";
            cout << "ID: " << allCustomers[i].customerID;
            cout << " | Name: " << allCustomers[i].customerName;
            cout << " | Phone: " << allCustomers[i].phoneNumber << endl;
        }
    }

    void display_car(const Car& car) {
        if (car.occupied == false) {
            cout << "Car ID       : " << car.carID << endl;
            cout << "Car Model    : " << car.carModel << endl;
            cout << "Daily Value  : " << car.dailyValue << endl;
            cout << "Plate Number : " << car.plateNo << endl;
        }
    }

    void display_all_cars() {
        if (carCount == 0) {
            cout << "No cars are registered." << endl;
            return;
        }

        cout << "Available Cars" << endl;
        int availableCount = 0;

        for (int i = 0; i < carCount; i++) {
            if (allCars[i].occupied == false) {
                availableCount++;
                cout << availableCount << ". ";
                cout << "ID: " << allCars[i].carID;
                cout << " | Model: " << allCars[i].carModel;
                cout << " | Daily Value: " << allCars[i].dailyValue;
                cout << " | Plate No: " << allCars[i].plateNo << endl;
            }
        }

        if (availableCount == 0) {
            cout << "No cars are available right now." << endl;
        }
    }

    void create_rent(Customer& customer) {
        Rent newRent;
        string customerID;
        string carID;

        cout << "Enter new rent ID: ";
        getline(cin, newRent.rentID);

        cout << "Enter customer ID: ";
        getline(cin, customerID);

        if (customer_id_exists(customerID) == false) {
            cout << "No customer has that ID." << endl;
            return;
        }

        if (validate_rent(newRent) == false) {
            cout << "The rental was not created." << endl;
            return;
        }

        int customerIndex = -1;
        for (int i = 0; i < customerCount; i++) {
            if (allCustomers[i].customerID == customerID) {
                customerIndex = i;
            }
        }

        if (allCustomers[customerIndex].rentCount >= 3) {
            cout << "This customer already has 3 active rentals." << endl;
            return;
        }

        display_all_cars();

        cout << "Enter a car ID from the available list: ";
        getline(cin, carID);

        int carIndex = -1;
        for (int i = 0; i < carCount; i++) {
            if (allCars[i].carID == carID && allCars[i].occupied == false) {
                carIndex = i;
            }
        }

        if (carIndex < 0) {
            cout << "The car is not available." << endl;
            return;
        }

        allCars[carIndex].occupied = true;
        newRent.rentedCar = allCars[carIndex];
        newRent.rentStatus = "Active";

        int rentPosition = allCustomers[customerIndex].rentCount;
        allCustomers[customerIndex].rent[rentPosition] = newRent;
        allCustomers[customerIndex].rentCount++;
        customer = allCustomers[customerIndex];

        cout << "Rental created successfully." << endl;
    }
};
