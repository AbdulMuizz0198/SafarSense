// #include <iostream>
// #include <string>
// using namespace std;

// int main(){

//     string j = ""; 
//     string x = "hello yes";
//     int index  = 0;
//     char s = x[index] ;
//     while(s!=' '){
//     //   j = s+j;
//     j = j+s;
//       index+=1;
//       s = x[index] ;
//     }
// cout<<j;



// }
#include <iostream>
#include <fstream>
#include <string>
#include <random>

using namespace std;

// Global random generator
default_random_engine generator;

void MainMenu() {
    int choice;
    do {
        cout << "\n--------------------------------------------------\n";
        cout << "                   USER MENU                      \n";
        cout << "--------------------------------------------------\n";
        cout << "1. View All Destinations \n";
        cout << "2. Search Destination \n";
        cout << "3. Create a Trip \n";
        cout << "4. View My Trips \n";
        cout << "5. Delete a Trip \n";
        cout << "6. Weather Information \n";
        cout << "7. Route Information \n";
        cout << "8. Logout \n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        if (choice == 8) {
            cout << "Logging out...\n";
        } else {
            cout << "[Feature coming soon!]\n";
        }
    } while (choice != 8);
}

void AddDestinations() {
    string destination, country, region;
    int input;
    ofstream destFile("Destinations.txt", ios::app);
    uniform_int_distribution<int> disturb(0, 100);

    do {
        int number = disturb(generator);
        cout << "\nEnter Destination Name: ";
        getline(cin >> ws, destination); // Reads full line including spaces
        
        cout << "Enter Country: ";
        getline(cin >> ws, country);
        
        cout << "Enter Region: ";
        getline(cin >> ws, region);

        destFile << number << " | " << destination << " | " << country << " | " << region << endl;
        cout << "Destination saved with ID: " << number << endl;

        cout << "Press 1 to add another destination, or any other number to return: ";
        cin >> input;
    } while (input == 1);

    destFile.close();
}

void Admin() {
    int choice;
    do {
        cout << "\n---------------------------------------------------------------\n";
        cout << "                          ADMIN PANEL                          \n";
        cout << "---------------------------------------------------------------\n";
        cout << "1. Add Destination \n";
        cout << "2. Add Destination Detail \n";
        cout << "3. Add Weather Information \n";
        cout << "4. Add Route Information \n";
        cout << "5. Logout \n";
        cout << "Enter: ";
        cin >> choice;

        switch (choice) {
            case 1:
                AddDestinations();
                break;
            case 2:
            case 3:
            case 4:
                cout << "[Feature under construction]\n";
                break;
            case 5:
                cout << "Exiting Admin Panel...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);
}

int main() {
    int choice;
    cout << "--------------------------------------------------" << endl;
    cout << "                   SAFAR SENSE                    " << endl;
    cout << "             YOUR SMART TRAVEL PARTNER            " << endl;
    cout << "--------------------------------------------------" << endl;

    string user, pas;
    bool loggedIn = false;

    do {
        cout << "\n MAIN MENU \n" << endl;
        cout << " 1: SIGNUP" << endl;
        cout << " 2: LOGIN" << endl;
        cout << " 3: EXIT\n" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "ENTER YOUR CHOICE: ";
        cin >> choice;

        while (choice != 1 && choice != 2 && choice != 3) {
            cout << "ENTER A VALID CHOICE: ";
            cin >> choice;
        }

        if (choice == 1) {
            cout << "ENTER A USERNAME: ";
            cin >> user;
            cout << "ENTER A PASSWORD: ";
            cin >> pas;

            // Open and close immediately so data is saved to disk right away
            ofstream userFile("UserInfo.txt", ios::app);
            userFile << user << endl;
            userFile << pas << endl;
            userFile.close();

            cout << "ACCOUNT CREATED SUCCESSFULLY!" << endl;
            cout << "WELCOME TO SAFAR SENSE, " << user << endl;
        } 
        else if (choice == 2) {
            cout << "\n--------------------------------" << endl;
            cout << "           USER LOGIN           " << endl;
            cout << "--------------------------------" << endl;
            cout << "ENTER USERNAME: ";
            cin >> user;
            cout << "ENTER A PASSWORD: ";
            cin >> pas;

            // Admin Check
            if (user == "Muizz" && pas == "1234") {
                cout << "\nWELCOME ADMIN " << user << endl;
                Admin();
                continue; // Return to main menu after admin logs out
            }

            // Regular User Check
            ifstream readFile("UserInfo.txt");
            string savedUser, savedPass;
            bool userFound = false;

            while (getline(readFile, savedUser) && getline(readFile, savedPass)) {
                if (user == savedUser) {
                    userFound = true;
                    if (pas == savedPass) {
                        cout << "\nLOGIN SUCCESSFUL!" << endl;
                        cout << "Welcome back, " << user << endl;
                        loggedIn = true;
                        MainMenu();
                    } else {
                        cout << "INCORRECT PASSWORD!" << endl;
                    }
                    break;
                }
            }
            readFile.close();

            if (!userFound) {
                cout << "USERNAME NOT FOUND!" << endl;
                cout << "LOGIN FAILED! PLEASE CHECK YOUR USERNAME AND TRY AGAIN." << endl;
            }
        }
    } while (choice != 3 && !loggedIn);

    cout << "Thank you for using Safar Sense. Goodbye!" << endl;
    return 0;
}
