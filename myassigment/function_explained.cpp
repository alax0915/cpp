// Includes iostream, which provides declarations used by this program.
#include <iostream>
// Includes cstdlib, which provides declarations used by this program.
#include <cstdlib>
// Includes string, which provides declarations used by this program.
#include <string>
// Allows standard-library names such as string, cin, and cout to be used without the std:: prefix.
using namespace std;

// Includes car.cpp, which provides declarations used by this program.
#include "car.cpp"
// Includes rent.cpp, which provides declarations used by this program.
#include "rent.cpp"
// Includes customer.cpp, which provides declarations used by this program.
#include "customer.cpp"

// Declares the function type that groups the rental system data and operations.
struct function {
    // Sets the maximum number of customer records this system can store.
    static const int MAX_CUSTOMERS = 1000;
    // Sets the maximum number of car records this system can store.
    static const int MAX_CARS = 1000;

    // Creates the fixed-size array that stores registered customer records.
    Customer customers[MAX_CUSTOMERS];
    // Initializes the number of registered customers to zero.
    int customerCount = 0;
    // Creates the fixed-size array that stores registered car records.
    Car cars[MAX_CARS];
    // Initializes the number of registered cars to zero.
    int carCount = 0;

    // Begins the customer-validation method, which checks required fields, unique IDs, and phone-number digits.
    bool validate_customer(Customer& customer) {
        // Checks whether customer.customerID.empty() is true; the following block handles that case.
        if (customer.customerID.empty()) {
            // Prints the label or message "Customer ID is required." and any values chained after it to the console.
            cout << "Customer ID is required." << endl;
            // Returns false to report that the validation or lookup failed.
            return false;
        // Closes the current function, loop, or conditional block.
        }

        // Declares the integer idx for an index, count, or numeric result.
        int idx = 0;
        // Repeats the following block while idx < customerCount is true.
        while (idx < customerCount) {
            // Checks whether customers[idx].customerID == customer.customerID is true; the following block handles that case.
            if (customers[idx].customerID == customer.customerID) {
                // Prints the label or message "That customer ID is already in use." and any values chained after it to the console.
                cout << "That customer ID is already in use." << endl;
                // Returns false to report that the validation or lookup failed.
                return false;
            // Closes the current function, loop, or conditional block.
            }
            // Increments idx by one.
            ++idx;
        // Closes the current function, loop, or conditional block.
        }

        // Checks whether customer.customerName.empty() is true; the following block handles that case.
        if (customer.customerName.empty()) {
            // Prints the label or message "Customer name is required." and any values chained after it to the console.
            cout << "Customer name is required." << endl;
            // Returns false to report that the validation or lookup failed.
            return false;
        // Closes the current function, loop, or conditional block.
        }

        // Checks whether customer.phoneNumber.empty() is true; the following block handles that case.
        if (customer.phoneNumber.empty()) {
            // Prints the label or message "Phone number is required." and any values chained after it to the console.
            cout << "Phone number is required." << endl;
            // Returns false to report that the validation or lookup failed.
            return false;
        // Closes the current function, loop, or conditional block.
        }

        // Repeats the loop starting with size_t pos = 0, continues while pos < customer.phoneNumber.length(), and updates with ++pos.
        for (size_t pos = 0; pos < customer.phoneNumber.length(); ++pos) {
            // Declares the character variable ch to hold one phone-number character.
            char ch = customer.phoneNumber[pos];
            // Declares the Boolean variable isDigit to store a true-or-false result.
            bool isDigit = (ch >= '0' && ch <= '9');
            // Checks whether !isDigit is true; the following block handles that case.
            if (!isDigit) {
                // Prints the label or message "Phone number must contain digits only, with no spaces or symbols." and any values chained after it to the console.
                cout << "Phone number must contain digits only, with no spaces or symbols." << endl;
                // Returns false to report that the validation or lookup failed.
                return false;
            // Closes the current function, loop, or conditional block.
            }
        // Closes the current function, loop, or conditional block.
        }

        // Returns true to report that the validation or lookup succeeded.
        return true;
    // Closes the current function, loop, or conditional block.
    }

    // Begins the car-validation method, which checks required fields, a unique ID, and a positive daily rate.
    bool validate_car(const Car& car) {
        // Declares the Boolean variable validID to store a true-or-false result.
        bool validID = !car.carID.empty();
        // Checks whether !validID is true; the following block handles that case.
        if (!validID) {
            // Prints the label or message "Car ID is required." and any values chained after it to the console.
            cout << "Car ID is required." << endl;
            // Returns false to report that the validation or lookup failed.
            return false;
        // Closes the current function, loop, or conditional block.
        }

        // Repeats the loop starting with int idx = 0, continues while idx < carCount, and updates with ++idx.
        for (int idx = 0; idx < carCount; ++idx) {
            // Checks whether cars[idx].carID == car.carID is true; the following block handles that case.
            if (cars[idx].carID == car.carID) {
                // Prints the label or message "That car ID is already in use." and any values chained after it to the console.
                cout << "That car ID is already in use." << endl;
                // Returns false to report that the validation or lookup failed.
                return false;
            // Closes the current function, loop, or conditional block.
            }
        // Closes the current function, loop, or conditional block.
        }

        // Declares the Boolean variable validModel to store a true-or-false result.
        bool validModel = !car.carModel.empty();
        // Checks whether !validModel is true; the following block handles that case.
        if (!validModel) {
            // Prints the label or message "Car model is required." and any values chained after it to the console.
            cout << "Car model is required." << endl;
            // Returns false to report that the validation or lookup failed.
            return false;
        // Closes the current function, loop, or conditional block.
        }

        // Declares the Boolean variable validRate to store a true-or-false result.
        bool validRate = (car.dailyValue > 0);
        // Checks whether !validRate is true; the following block handles that case.
        if (!validRate) {
            // Prints the label or message "Daily value must be a number greater than 0." and any values chained after it to the console.
            cout << "Daily value must be a number greater than 0." << endl;
            // Returns false to report that the validation or lookup failed.
            return false;
        // Closes the current function, loop, or conditional block.
        }

        // Declares the Boolean variable validPlate to store a true-or-false result.
        bool validPlate = !car.plateNo.empty();
        // Checks whether !validPlate is true; the following block handles that case.
        if (!validPlate) {
            // Prints the label or message "Plate number is required." and any values chained after it to the console.
            cout << "Plate number is required." << endl;
            // Returns false to report that the validation or lookup failed.
            return false;
        // Closes the current function, loop, or conditional block.
        }

        // Returns true to report that the validation or lookup succeeded.
        return true;
    // Closes the current function, loop, or conditional block.
    }

    // Begins a lookup method that searches the stored customers for the requested ID.
    bool customer_id_exists(const string& custID) {
        // Declares the integer pos for an index, count, or numeric result.
        int pos = 0;
        // Repeats the following block while pos < customerCount is true.
        while (pos < customerCount) {
            // Checks whether customers[pos].customerID == custID is true; the following block handles that case.
            if (customers[pos].customerID == custID) {
                // Returns true to report that the validation or lookup succeeded.
                return true;
            // Closes the current function, loop, or conditional block.
            }
            // Increments pos by one.
            ++pos;
        // Closes the current function, loop, or conditional block.
        }
        // Returns false to report that the validation or lookup failed.
        return false;
    // Closes the current function, loop, or conditional block.
    }

    // Begins the rental-validation method, which checks that the rental ID is present and unique.
    bool validate_rent(Rent& rent) {
        // Checks whether rent.rentID.empty() is true; the following block handles that case.
        if (rent.rentID.empty()) {
            // Prints the label or message "Rental ID is required." and any values chained after it to the console.
            cout << "Rental ID is required." << endl;
            // Returns false to report that the validation or lookup failed.
            return false;
        // Closes the current function, loop, or conditional block.
        }

        // Repeats the loop starting with int cIdx = 0, continues while cIdx < customerCount, and updates with ++cIdx.
        for (int cIdx = 0; cIdx < customerCount; ++cIdx) {
            // Binds a read-only reference to a customer record, avoiding a copy.
            const Customer& currentCustomer = customers[cIdx];
            // Declares the integer rIdx for an index, count, or numeric result.
            int rIdx = 0;
            // Repeats the following block while rIdx < currentCustomer.rentCount is true.
            while (rIdx < currentCustomer.rentCount) {
                // Checks whether currentCustomer.rent[rIdx].rentID == rent.rentID is true; the following block handles that case.
                if (currentCustomer.rent[rIdx].rentID == rent.rentID) {
                    // Prints the label or message "That rental ID is already in use. Enter a new rental ID." and any values chained after it to the console.
                    cout << "That rental ID is already in use. Enter a new rental ID." << endl;
                    // Returns false to report that the validation or lookup failed.
                    return false;
                // Closes the current function, loop, or conditional block.
                }
                // Increments rIdx by one.
                ++rIdx;
            // Closes the current function, loop, or conditional block.
            }
        // Closes the current function, loop, or conditional block.
        }

        // Returns true to report that the validation or lookup succeeded.
        return true;
    // Closes the current function, loop, or conditional block.
    }

    // Begins the method that collects, validates, and stores a car record.
    void register_car(Car& car) {
        // Checks whether !(carCount < MAX_CARS) is true; the following block handles that case.
        if (!(carCount < MAX_CARS)) {
            // Prints the label or message "Car registration is unavailable because the car list is full." and any values chained after it to the console.
            cout << "Car registration is unavailable because the car list is full." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Prints the label or message "Enter car ID: " and any values chained after it to the console.
        cout << "Enter car ID: ";
        // Reads a whole input line from the console into car.carID.
        getline(cin, car.carID);

        // Prints the label or message "Enter car model: " and any values chained after it to the console.
        cout << "Enter car model: ";
        // Reads a whole input line from the console into car.carModel.
        getline(cin, car.carModel);

        // Prints the label or message "Enter daily value: " and any values chained after it to the console.
        cout << "Enter daily value: ";
        // Reads the next console input value into car.dailyValue.
        cin >> car.dailyValue;
        // Discards the leftover newline after the previous formatted input.
        cin.ignore();

        // Prints the label or message "Enter plate number: " and any values chained after it to the console.
        cout << "Enter plate number: ";
        // Reads a whole input line from the console into car.plateNo.
        getline(cin, car.plateNo);

        // Assigns the value of false to car.occupied.
        car.occupied = false;

        // Declares the Boolean variable valid to store a true-or-false result.
        bool valid = validate_car(car);
        // Checks whether !valid is true; the following block handles that case.
        if (!valid) {
            // Prints the label or message "Car was not registered. Please correct the details above and try again." and any values chained after it to the console.
            cout << "Car was not registered. Please correct the details above and try again." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Declares the integer index for an index, count, or numeric result.
        int index = carCount;
        // Assigns the value of car to cars[index].
        cars[index] = car;
        // Assigns the value of index + 1 to carCount.
        carCount = index + 1;
        // Prints the label or message "Car registered successfully." and any values chained after it to the console.
        cout << "Car registered successfully." << endl;
    // Closes the current function, loop, or conditional block.
    }

    // Begins the method that collects, validates, and stores a customer record.
    void register_customer(Customer& customer) {
        // Checks whether !(customerCount < MAX_CUSTOMERS) is true; the following block handles that case.
        if (!(customerCount < MAX_CUSTOMERS)) {
            // Prints the label or message "Customer registration is unavailable because the customer list is full." and any values chained after it to the console.
            cout << "Customer registration is unavailable because the customer list is full." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Prints the label or message "Enter customer ID: " and any values chained after it to the console.
        cout << "Enter customer ID: ";
        // Reads a whole input line from the console into customer.customerID.
        getline(cin, customer.customerID);

        // Prints the label or message "Enter customer name: " and any values chained after it to the console.
        cout << "Enter customer name: ";
        // Reads a whole input line from the console into customer.customerName.
        getline(cin, customer.customerName);

        // Prints the label or message "Enter phone number: " and any values chained after it to the console.
        cout << "Enter phone number: ";
        // Reads a whole input line from the console into customer.phoneNumber.
        getline(cin, customer.phoneNumber);

        // Assigns the value of 0 to customer.rentCount.
        customer.rentCount = 0;

        // Declares the Boolean variable validCustomer to store a true-or-false result.
        bool validCustomer = validate_customer(customer);
        // Checks whether !validCustomer is true; the following block handles that case.
        if (!validCustomer) {
            // Prints the label or message "Customer was not registered. Please correct the details above and try again." and any values chained after it to the console.
            cout << "Customer was not registered. Please correct the details above and try again." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Declares the integer pos for an index, count, or numeric result.
        int pos = customerCount;
        // Assigns the value of customer to customers[pos].
        customers[pos] = customer;
        // Assigns the value of pos + 1 to customerCount.
        customerCount = pos + 1;

        // Prints the label or message "Customer registered successfully." and any values chained after it to the console.
        cout << "Customer registered successfully." << endl;
    // Closes the current function, loop, or conditional block.
    }

    // Begins the method that verifies a rental and marks its car as returned.
    void return_car(Rent& rent, Car& car) {
        // Declares the string variable(s) customerID, rentID, carID to store text.
        string customerID, rentID, carID;

        // Prints the label or message "Enter Customer ID: " and any values chained after it to the console.
        cout << "Enter Customer ID: ";
        // Reads a whole input line from the console into customerID.
        getline(cin, customerID);

        // Checks whether !customer_id_exists(customerID) is true; the following block handles that case.
        if (!customer_id_exists(customerID)) {
            // Prints the label or message "No customer matches that ID. Check the ID and try again." and any values chained after it to the console.
            cout << "No customer matches that ID. Check the ID and try again." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Declares the integer custIndex for an index, count, or numeric result.
        int custIndex = -1;
        // Declares the integer cIdx for an index, count, or numeric result.
        int cIdx = 0;
        // Repeats the following block while cIdx < customerCount is true.
        while (cIdx < customerCount) {
            // Checks whether customers[cIdx].customerID == customerID is true; the following block handles that case.
            if (customers[cIdx].customerID == customerID) {
                // Assigns the value of cIdx to custIndex.
                custIndex = cIdx;
                // Stops the current loop because the needed record or condition has been found.
                break;
            // Closes the current function, loop, or conditional block.
            }
            // Increments cIdx by one.
            ++cIdx;
        // Closes the current function, loop, or conditional block.
        }

        // Binds a modifiable reference to the selected customer record.
        Customer& activeCustomer = customers[custIndex];

        // Checks whether activeCustomer.rentCount <= 0 is true; the following block handles that case.
        if (activeCustomer.rentCount <= 0) {
            // Prints the label or message "This customer has no active rentals to return." and any values chained after it to the console.
            cout << "This customer has no active rentals to return." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Prints the label or message "Enter Rent ID: " and any values chained after it to the console.
        cout << "Enter Rent ID: ";
        // Reads a whole input line from the console into rentID.
        getline(cin, rentID);

        // Declares the integer rentIndex for an index, count, or numeric result.
        int rentIndex = -1;
        // Repeats the loop starting with int rIdx = 0, continues while rIdx < activeCustomer.rentCount, and updates with ++rIdx.
        for (int rIdx = 0; rIdx < activeCustomer.rentCount; ++rIdx) {
            // Declares the Boolean variable sameRentID to store a true-or-false result.
            bool sameRentID = (activeCustomer.rent[rIdx].rentID == rentID);
            // Declares the Boolean variable isActive to store a true-or-false result.
            bool isActive = (activeCustomer.rent[rIdx].rentStatus == "Active");
            // Checks whether sameRentID && isActive is true; the following block handles that case.
            if (sameRentID && isActive) {
                // Assigns the value of rIdx to rentIndex.
                rentIndex = rIdx;
                // Stops the current loop because the needed record or condition has been found.
                break;
            // Closes the current function, loop, or conditional block.
            }
        // Closes the current function, loop, or conditional block.
        }

        // Checks whether rentIndex < 0 is true; the following block handles that case.
        if (rentIndex < 0) {
            // Prints the label or message "That rental ID is not active for this customer. Check the ID and try again." and any values chained after it to the console.
            cout << "That rental ID is not active for this customer. Check the ID and try again." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Prints the label or message "Enter Car ID to return: " and any values chained after it to the console.
        cout << "Enter Car ID to return: ";
        // Reads a whole input line from the console into carID.
        getline(cin, carID);

        // Declares the string variable(s) rentedCarID to store text.
        string rentedCarID = activeCustomer.rent[rentIndex].rentedCar.carID;
        // Checks whether rentedCarID != carID is true; the following block handles that case.
        if (rentedCarID != carID) {
            // Prints the label or message "That car does not belong to the selected rental. Check both IDs and try again." and any values chained after it to the console.
            cout << "That car does not belong to the selected rental. Check both IDs and try again." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Declares the integer carIndex for an index, count, or numeric result.
        int carIndex = -1;
        // Repeats the loop starting with int kIdx = 0, continues while kIdx < carCount, and updates with ++kIdx.
        for (int kIdx = 0; kIdx < carCount; ++kIdx) {
            // Checks whether cars[kIdx].carID == carID is true; the following block handles that case.
            if (cars[kIdx].carID == carID) {
                // Assigns the value of kIdx to carIndex.
                carIndex = kIdx;
                // Stops the current loop because the needed record or condition has been found.
                break;
            // Closes the current function, loop, or conditional block.
            }
        // Closes the current function, loop, or conditional block.
        }

        // Checks whether carIndex < 0 is true; the following block handles that case.
        if (carIndex < 0) {
            // Prints the label or message "No car record matches that ID. No changes were made." and any values chained after it to the console.
            cout << "No car record matches that ID. No changes were made." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Assigns the value of false to cars[carIndex].occupied.
        cars[carIndex].occupied = false;
        // Assigns the value of cars[carIndex] to car.
        car = cars[carIndex];

        // Binds a modifiable reference to the selected rental record.
        Rent& targetRent = activeCustomer.rent[rentIndex];
        // Assigns the value of "Completed" to targetRent.rentStatus.
        targetRent.rentStatus = "Completed";
        // Assigns the value of targetRent to rent.
        rent = targetRent;

        // Declares the integer shiftPos for an index, count, or numeric result.
        int shiftPos = rentIndex;
        // Declares the integer lastPos for an index, count, or numeric result.
        int lastPos = activeCustomer.rentCount - 1;
        // Repeats the following block while shiftPos < lastPos is true.
        while (shiftPos < lastPos) {
            // Assigns the value of activeCustomer.rent[shiftPos + 1] to activeCustomer.rent[shiftPos].
            activeCustomer.rent[shiftPos] = activeCustomer.rent[shiftPos + 1];
            // Increments shiftPos by one.
            ++shiftPos;
        // Closes the current function, loop, or conditional block.
        }
        // Assigns the value of lastPos to activeCustomer.rentCount.
        activeCustomer.rentCount = lastPos;

        // Prints the label or message "The car has been returned and is available for a new rental." and any values chained after it to the console.
        cout << "The car has been returned and is available for a new rental." << endl;
    // Closes the current function, loop, or conditional block.
    }

    // Begins the method that prints one customer record.
    void display_customer(const Customer& customer) {
        // Prints the label or message "Customer ID   : " and any values chained after it to the console.
        cout << "Customer ID   : " << customer.customerID << endl
             // Adds the label "Customer Name : " and its following value to the current console output.
             << "Customer Name : " << customer.customerName << endl
             // Adds the label "Phone Number  : " and its following value to the current console output.
             << "Phone Number  : " << customer.phoneNumber << endl
             // Adds the label "Active Rents  : " and its following value to the current console output.
             << "Active Rents  : " << customer.rentCount << endl;
    // Closes the current function, loop, or conditional block.
    }

    // Begins the method that lists all registered customers.
    void display_all_customers() {
        // Checks whether customerCount <= 0 is true; the following block handles that case.
        if (customerCount <= 0) {
            // Prints the label or message "No customers have been registered yet." and any values chained after it to the console.
            cout << "No customers have been registered yet." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Prints the label or message "========== Registered Customers ==========" and any values chained after it to the console.
        cout << "========== Registered Customers ==========" << endl;
        // Declares the integer pos for an index, count, or numeric result.
        int pos = 0;
        // Repeats the following block while pos < customerCount is true.
        while (pos < customerCount) {
            // Binds a read-only reference to a customer record, avoiding a copy.
            const Customer& entry = customers[pos];
            // Prints the label or message ". " and any values chained after it to the console.
            cout << (pos + 1) << ". "
                 // Adds the label "ID: " and its following value to the current console output.
                 << "ID: " << entry.customerID
                 // Adds the label " | Name: " and its following value to the current console output.
                 << " | Name: " << entry.customerName
                 // Adds the label " | Phone: " and its following value to the current console output.
                 << " | Phone: " << entry.phoneNumber << endl;
            // Increments pos by one.
            ++pos;
        // Closes the current function, loop, or conditional block.
        }
    // Closes the current function, loop, or conditional block.
    }

    // Begins the method that prints a car record when the car is available.
    void display_car(const Car& car) {
        // If car.occupied is true, exits this method immediately.
        if (car.occupied) return;

        // Prints the label or message "Car ID       : " and any values chained after it to the console.
        cout << "Car ID       : " << car.carID << endl
             // Adds the label "Car Model    : " and its following value to the current console output.
             << "Car Model    : " << car.carModel << endl
             // Adds the label "Daily Value  : " and its following value to the current console output.
             << "Daily Value  : " << car.dailyValue << endl
             // Adds the label "Plate Number : " and its following value to the current console output.
             << "Plate Number : " << car.plateNo << endl;
    // Closes the current function, loop, or conditional block.
    }

    // Begins the method that lists cars that are not currently occupied.
    void display_all_cars() {
        // Checks whether carCount <= 0 is true; the following block handles that case.
        if (carCount <= 0) {
            // Prints the label or message "No cars have been registered yet." and any values chained after it to the console.
            cout << "No cars have been registered yet." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Prints the label or message "============ Available Cars ===========" and any values chained after it to the console.
        cout << "============ Available Cars ===========" << endl;
        // Declares the integer availableCount for an index, count, or numeric result.
        int availableCount = 0;

        // Repeats the loop starting with int idx = 0, continues while idx < carCount, and updates with ++idx.
        for (int idx = 0; idx < carCount; ++idx) {
            // Binds a read-only reference to a car record, avoiding a copy.
            const Car& item = cars[idx];
            // If item.occupied is true, skips to the next loop iteration.
            if (item.occupied) continue;

            // Prints the label or message ". " and any values chained after it to the console.
            cout << (++availableCount) << ". "
                 // Adds the label "ID: " and its following value to the current console output.
                 << "ID: " << item.carID
                 // Adds the label " | Model: " and its following value to the current console output.
                 << " | Model: " << item.carModel
                 // Adds the label " | Daily Value: " and its following value to the current console output.
                 << " | Daily Value: " << item.dailyValue
                 // Adds the label " | Plate No: " and its following value to the current console output.
                 << " | Plate No: " << item.plateNo << endl;
        // Closes the current function, loop, or conditional block.
        }

        // Checks whether !availableCount is true; the following block handles that case.
        if (!availableCount) {
            // Prints the label or message "No available cars right now (all cars are occupied)." and any values chained after it to the console.
            cout << "No available cars right now (all cars are occupied)." << endl;
        // Closes the current function, loop, or conditional block.
        }
    // Closes the current function, loop, or conditional block.
    }

    // Begins the method that validates and records a new car rental.
    void create_rent(Customer& customer) {
        // Creates a rental record to hold rental details.
        Rent newRent;
        // Declares the string variable(s) targetCustomerID, selectedCarID to store text.
        string targetCustomerID, selectedCarID;

        // Prints the label or message "Enter new rent ID: " and any values chained after it to the console.
        cout << "Enter new rent ID: ";
        // Reads a whole input line from the console into newRent.rentID.
        getline(cin, newRent.rentID);

        // Prints the label or message "Enter customer ID: " and any values chained after it to the console.
        cout << "Enter customer ID: ";
        // Reads a whole input line from the console into targetCustomerID.
        getline(cin, targetCustomerID);

        // Checks whether !customer_id_exists(targetCustomerID) is true; the following block handles that case.
        if (!customer_id_exists(targetCustomerID)) {
            // Prints the label or message "No customer matches that ID. Register the customer or check the ID." and any values chained after it to the console.
            cout << "No customer matches that ID. Register the customer or check the ID." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Checks whether !validate_rent(newRent) is true; the following block handles that case.
        if (!validate_rent(newRent)) {
            // Prints the label or message "The rental was not created. Please try a new rental ID." and any values chained after it to the console.
            cout << "The rental was not created. Please try a new rental ID." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Declares the integer custIndex for an index, count, or numeric result.
        int custIndex = -1;
        // Declares the integer i for an index, count, or numeric result.
        int i = 0;
        // Repeats the following block while i < customerCount is true.
        while (i < customerCount) {
            // Checks whether customers[i].customerID == targetCustomerID is true; the following block handles that case.
            if (customers[i].customerID == targetCustomerID) {
                // Assigns the value of i to custIndex.
                custIndex = i;
                // Stops the current loop because the needed record or condition has been found.
                break;
            // Closes the current function, loop, or conditional block.
            }
            // Increments i by one.
            ++i;
        // Closes the current function, loop, or conditional block.
        }

        // Checks whether customers[custIndex].rentCount >= 3 is true; the following block handles that case.
        if (customers[custIndex].rentCount >= 3) {
            // Prints the label or message "This customer already has 3 active rentals. Return one before creating another." and any values chained after it to the console.
            cout << "This customer already has 3 active rentals. Return one before creating another." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Executes the statement display_all_cars().
        display_all_cars();

        // Prints the label or message "Enter a car ID from the available list: " and any values chained after it to the console.
        cout << "Enter a car ID from the available list: ";
        // Reads a whole input line from the console into selectedCarID.
        getline(cin, selectedCarID);

        // Declares the integer carIndex for an index, count, or numeric result.
        int carIndex = -1;
        // Repeats the loop starting with int idx = 0, continues while idx < carCount, and updates with ++idx.
        for (int idx = 0; idx < carCount; ++idx) {
            // Declares the Boolean variable matchesID to store a true-or-false result.
            bool matchesID = (cars[idx].carID == selectedCarID);
            // Declares the Boolean variable isFree to store a true-or-false result.
            bool isFree = !cars[idx].occupied;
            // Checks whether matchesID && isFree is true; the following block handles that case.
            if (matchesID && isFree) {
                // Assigns the value of idx to carIndex.
                carIndex = idx;
                // Stops the current loop because the needed record or condition has been found.
                break;
            // Closes the current function, loop, or conditional block.
            }
        // Closes the current function, loop, or conditional block.
        }

        // Checks whether carIndex < 0 is true; the following block handles that case.
        if (carIndex < 0) {
            // Prints the label or message "The car ID could not be found among the available cars. No rental was created." and any values chained after it to the console.
            cout << "The car ID could not be found among the available cars. No rental was created." << endl;
            // Exits this method immediately without performing the remaining steps.
            return;
        // Closes the current function, loop, or conditional block.
        }

        // Binds a modifiable reference to the selected car record.
        Car& chosenCar = cars[carIndex];
        // Assigns the value of true to chosenCar.occupied.
        chosenCar.occupied = true;

        // Assigns the value of chosenCar to newRent.rentedCar.
        newRent.rentedCar = chosenCar;
        // Assigns the value of true to newRent.rentedCar.occupied.
        newRent.rentedCar.occupied = true;
        // Assigns the value of "Active" to newRent.rentStatus.
        newRent.rentStatus = "Active";

        // Binds a modifiable reference to the selected customer record.
        Customer& activeCustomer = customers[custIndex];
        // Declares the integer slot for an index, count, or numeric result.
        int slot = activeCustomer.rentCount;
        // Assigns the value of newRent to activeCustomer.rent[slot].
        activeCustomer.rent[slot] = newRent;
        // Assigns the value of slot + 1 to activeCustomer.rentCount.
        activeCustomer.rentCount = slot + 1;
        // Assigns the value of activeCustomer to customer.
        customer = activeCustomer;

        // Prints the label or message "Rental created successfully. The car is now marked as occupied." and any values chained after it to the console.
        cout << "Rental created successfully. The car is now marked as occupied." << endl;
    // Closes the current function, loop, or conditional block.
    }
// Ends the function structure declaration.
};
