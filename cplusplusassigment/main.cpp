#include "function.cpp"

int main() {
    function rentalSystem;
    string user_choice;

    while (true) {
        system("cls");
        system("color 9");

        cout << "====================================" << endl
             << "          CAR RENTAL AGENCY" << endl
             << "====================================" << endl
             << "1. Register a customer" << endl
             << "2. Register a car" << endl
             << "3. Create a rental" << endl
             << "4. Return a car" << endl
             << "5. View customers" << endl
             << "6. View available cars" << endl
             << "0. Exit" << endl
             << "------------------------------------" << endl
             << "Choose an option: ";

        cin >> user_choice;
        cin.ignore();
        system("cls");

        bool leave = false;

        if (user_choice == "1") {
            Customer customer_object;
            rentalSystem.register_customer(customer_object);
        } else if (user_choice == "2") {
            Car car_object;
            rentalSystem.register_car(car_object);
        } else if (user_choice == "3") {	
            Customer customer_rental_object;
            rentalSystem.create_rent(customer_rental_object);
        } else if (user_choice == "4") {
            Rent rent_object;
            Car car_object;
            rentalSystem.return_car(rent_object, car_object);
        } else if (user_choice == "5") {
            rentalSystem.display_all_customers();
        } else if (user_choice == "6") {
            rentalSystem.display_all_cars();
        } else if (user_choice == "0") {
            cout << "Thank you for using Car Rental Agency. Goodbye." << endl;
            leave = true;
        } else {
            cout << "That option is not available. Please choose 0 through 6." << endl;
        }

        system("pause");
        if (leave) break;
    }

    return 0;
}
