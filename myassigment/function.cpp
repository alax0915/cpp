#include <iostream>
#include <cstdlib>
#include <string>
using namespace std;

#include "car.cpp"
#include "rent.cpp"
#include "customer.cpp"

struct function {
    static const int MAX_CUSTOMERS = 1000;
    static const int MAX_CARS = 1000;

    Customer customers[MAX_CUSTOMERS];
    int customerCount = 0;
    Car cars[MAX_CARS];
    int carCount = 0;

    bool validate_customer(Customer& customer) {
        if (customer.customerID.empty()) {
            cout << "Customer ID is required." << endl;
            return false;
        }

        int idx = 0;
        while (idx < customerCount) {
            if (customers[idx].customerID == customer.customerID) {
                cout << "That customer ID is already in use." << endl;
                return false;
            }
            ++idx;
        }

        if (customer.customerName.empty()) {
            cout << "Customer name is required." << endl;
            return false;
        }

        if (customer.phoneNumber.empty()) {
            cout << "Phone number is required." << endl;
            return false;
        }

        return true;
    }

    bool validate_car(const Car& car) {
        bool validID = !car.carID.empty();
        if (!validID) {
            cout << "Car ID is required." << endl;
            return false;
        }

        for (int count = 0; count < carCount; ++count) {
            if (cars[count].carID == car.carID) {
                cout << "That car ID is already in use." << endl;
                return false;
            }
        }

        bool validModel = !car.carModel.empty();
        if (!validModel) {
            cout << "Car model is required." << endl;
            return false;
        }

        bool validRate = (car.dailyValue > 0);
        if (!validRate) {
            cout << "Daily value must be a number greater than 0." << endl;
            return false;
        }

        bool validPlate = !car.plateNo.empty();
        if (!validPlate) {
            cout << "Plate number is required." << endl;
            return false;
        }

        return true;
    }

    bool customer_id_exists(const string& custID) {
        int counta = 0;
        while (counta < customerCount) {
            if (customers[counta].customerID == custID) {
                return true;
            }
            ++counta;
        }
        return false;
    }

    bool validate_rent(Rent& rent) {
        if (rent.rentID.empty()) {
            cout << "Rental ID is required." << endl;
            return false;
        }

        for (int cIdx = 0; cIdx < customerCount; ++cIdx) {
            const Customer& currentCustomer = customers[cIdx];
            int rIdx = 0;
            while (rIdx < currentCustomer.rentCount) {
                if (currentCustomer.rent[rIdx].rentID == rent.rentID) {
                    cout << "That rental ID is already in use. Enter a new rental ID." << endl;
                    return false;
                }
                ++rIdx;
            }
        }

        return true;
    }

    void register_car(Car& car) {
        if (!(carCount < MAX_CARS)) {
            cout << "Car registration is unavailable because the car list is full." << endl;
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

        bool valid = validate_car(car);
        if (!valid) {
            cout << "Car was not registered. Please correct the details above and try again." << endl;
            return;
        }

        int index = carCount;
        cars[index] = car;
        carCount = index + 1;
        cout << "Car registered successfully." << endl;
    }

    void register_customer(Customer& customer) {
        if (!(customerCount < MAX_CUSTOMERS)) {
            cout << "Customer registration is unavailable because the customer list is full." << endl;
            return;
        }

        cout << "Enter customer ID: ";
        getline(cin, customer.customerID);

        cout << "Enter customer name: ";
        getline(cin, customer.customerName);

        cout << "Enter phone number: ";
        getline(cin, customer.phoneNumber);

        customer.rentCount = 0;

        bool validCustomer = validate_customer(customer);
        if (!validCustomer) {
            cout << "Customer was not registered. Please correct the details above and try again." << endl;
            return;
        }

        int pos = customerCount;
        customers[pos] = customer;
        customerCount = pos + 1;

        cout << "Customer registered successfully." << endl;
    }

    void return_car(Rent& rent, Car& car) {
        string customerID, rentID, carID;

        cout << "Enter Customer ID: ";
        getline(cin, customerID);

        if (!customer_id_exists(customerID)) {
            cout << "No customer matches that ID. Check the ID and try again." << endl;
            return;
        }

        int custIndex = -1;
        int cIdx = 0;
        while (cIdx < customerCount) {
            if (customers[cIdx].customerID == customerID) {
                custIndex = cIdx;
                break;
            }
            ++cIdx;
        }

        Customer& activeCustomer = customers[custIndex];

        if (activeCustomer.rentCount <= 0) {
            cout << "This customer has no active rentals to return." << endl;
            return;
        }

        cout << "Enter Rent ID: ";
        getline(cin, rentID);

        int rentIndex = -1;
        for (int rIdx = 0; rIdx < activeCustomer.rentCount; ++rIdx) {
            bool sameRentID = (activeCustomer.rent[rIdx].rentID == rentID);
            bool isActive = (activeCustomer.rent[rIdx].rentStatus == "Active");
            if (sameRentID && isActive) {
                rentIndex = rIdx;
                break;
            }
        }

        if (rentIndex < 0) {
            cout << "That rental ID is not active for this customer. Check the ID and try again." << endl;
            return;
        }

        cout << "Enter Car ID to return: ";
        getline(cin, carID);

        string rentedCarID = activeCustomer.rent[rentIndex].rentedCar.carID;
        if (rentedCarID != carID) {
            cout << "That car does not belong to the selected rental. Check both IDs and try again." << endl;
            return;
        }

        int carIndex = -1;
        for (int kIdx = 0; kIdx < carCount; ++kIdx) {
            if (cars[kIdx].carID == carID) {
                carIndex = kIdx;
                break;
            }
        }

        if (carIndex < 0) {
            cout << "No car record matches that ID. No changes were made." << endl;
            return;
        }

        cars[carIndex].occupied = false;
        car = cars[carIndex];

        Rent& targetRent = activeCustomer.rent[rentIndex];
        targetRent.rentStatus = "Completed";
        rent = targetRent;

        int shiftPos = rentIndex;
        int lastPos = activeCustomer.rentCount - 1;
        while (shiftPos < lastPos) {
            activeCustomer.rent[shiftPos] = activeCustomer.rent[shiftPos + 1];
            ++shiftPos;
        }
        activeCustomer.rentCount = lastPos;

        cout << "The car has been returned and is available for a new rental." << endl;
    }

    void display_customer(const Customer& customer) {
        cout << "Customer ID   : " << customer.customerID << endl
             << "Customer Name : " << customer.customerName << endl
             << "Phone Number  : " << customer.phoneNumber << endl
             << "Active Rents  : " << customer.rentCount << endl;
    }

    void display_all_customers() {
        if (customerCount <= 0) {
            cout << "No customers have been registered yet." << endl;
            return;
        }

        cout << "========== Registered Customers ==========" << endl;
        int pos = 0;
        while (pos < customerCount) {
            const Customer& entry = customers[pos];
            cout << (pos + 1) << ". "
                 << "ID: " << entry.customerID
                 << " | Name: " << entry.customerName
                 << " | Phone: " << entry.phoneNumber << endl;
            ++pos;
        }
    }

    void display_car(const Car& car) {
        if (car.occupied) return;

        cout << "Car ID       : " << car.carID << endl
             << "Car Model    : " << car.carModel << endl
             << "Daily Value  : " << car.dailyValue << endl
             << "Plate Number : " << car.plateNo << endl;
    }

    void display_all_cars() {
        if (carCount <= 0) {
            cout << "No cars have been registered yet." << endl;
            return;
        }

        cout << "============ Available Cars ===========" << endl;
        int availableCount = 0;

        for (int idx = 0; idx < carCount; ++idx) {
            const Car& item = cars[idx];
            if (item.occupied) continue;

            cout << (++availableCount) << ". "
                 << "ID: " << item.carID
                 << " | Model: " << item.carModel
                 << " | Daily Value: " << item.dailyValue
                 << " | Plate No: " << item.plateNo << endl;
        }

        if (!availableCount) {
            cout << "No available cars right now (all cars are occupied)." << endl;
        }
    }

    void create_rent(Customer& customer) {
        Rent newRent;
        string targetCustomerID, selectedCarID;

        cout << "Enter new rent ID: ";
        getline(cin, newRent.rentID);

        cout << "Enter customer ID: ";
        getline(cin, targetCustomerID);

        if (!customer_id_exists(targetCustomerID)) {
            cout << "No customer matches that ID. Register the customer or check the ID." << endl;
            return;
        }

        if (!validate_rent(newRent)) {
            cout << "The rental was not created. Please try a new rental ID." << endl;
            return;
        }

        int custIndex = -1;
        int i = 0;
        while (i < customerCount) {
            if (customers[i].customerID == targetCustomerID) {
                custIndex = i;
                break;
            }
            ++i;
        }

        if (customers[custIndex].rentCount >= 3) {
            cout << "This customer already has 3 active rentals. Return one before creating another." << endl;
            return;
        }

        display_all_cars();

        cout << "Enter a car ID from the available list: ";
        getline(cin, selectedCarID);

        int carIndex = -1;
        for (int idx = 0; idx < carCount; ++idx) {
            bool matchesID = (cars[idx].carID == selectedCarID);
            bool isFree = !cars[idx].occupied;
            if (matchesID && isFree) {
                carIndex = idx;
                break;
            }
        }

        if (carIndex < 0) {
            cout << "The car ID could not be found among the available cars. No rental was created." << endl;
            return;
        }

        Car& chosenCar = cars[carIndex];
        chosenCar.occupied = true;

        newRent.rentedCar = chosenCar;
        newRent.rentedCar.occupied = true;
        newRent.rentStatus = "Active";

        Customer& activeCustomer = customers[custIndex];
        int slot = activeCustomer.rentCount;
        activeCustomer.rent[slot] = newRent;
        activeCustomer.rentCount = slot + 1;
        customer = activeCustomer;

        cout << "Rental created successfully. The car is now marked as occupied." << endl;
    }
};
