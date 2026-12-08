// #include <iostream>
// #include <fstream>
// #include <string>

// using namespace std;

// int main() {
//     int x = 1;
    
//     // Use ofstream to create and write to the file
//     ofstream MyFile("file.txt"); 
//     while (x != 8) {
//         MyFile << "New thing to do" << endl;
//         x += 1;
//     }
//     MyFile.close();

//     string data;
    
//     // Use ifstream to read from the file
//     ifstream MyReadFile("file.txt"); 
//     getline(MyReadFile, data);
//     while ( data != "") {
//         cout << data << endl; // Add endl to preserve line breaks
//         getline(MyReadFile, data);
//     }
//     MyReadFile.close();

//     return 0;
// }
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    int choice;
    string user, pas;

    cout << "--------------------------------------------------" << endl;
    cout << "                   SAFAR SENSE                    " << endl;
    cout << "             YOUR SMART TRAVEL PARTNER            " << endl;
    cout << "--------------------------------------------------" << endl;

    do {
        cout << "\n                   MAIN MENU                      \n" << endl;
        cout << " 1: SIGNUP" << endl;
        cout << " 2: LOGIN" << endl;
        cout << " 3: EXIT\n" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << "ENTER YOUR CHOICE: ";
        cin >> choice;

        if (choice == 1) {
            cout << "ENTER A USERNAME: ";
            cin >> user;
            cout << "ENTER A PASSWORD: ";
            cin >> pas;

            // Open in append mode so old users are not erased
            ofstream MyFile("UserInfo.txt", ios::app);
            MyFile << user << endl;
            MyFile << pas << endl;
            MyFile.close(); // Close immediately to save data to disk

            cout << "ACCOUNT CREATED SUCCESSFULLY!" << endl;
            cout << "WELCOME TO SAFAR SENSE, " << user << endl;
        }
        else if (choice == 2) {
            cout << "--------------------------------" << endl;
            cout << "           USER LOGIN           " << endl;
            cout << "--------------------------------" << endl;
            cout << "ENTER USERNAME: ";
            cin >> user;
            cout << "ENTER A PASSWORD: ";
            cin >> pas;

            ifstream MyReadFile("UserInfo.txt");
            string fileUser, filePas;
            bool userFound = false;

            // Read username and password pairs line by line
            while (getline(MyReadFile, fileUser) && getline(MyReadFile, filePas)) {
                if (user == fileUser) {
                    userFound = true;
                    if (pas == filePas) {
                        cout << "LOGIN SUCCESSFUL!" << endl;
                        cout << "Welcome back, " << user << endl;
                        // Call your travel dashboard function here
                    } else {
                        cout << "INCORRECT PASSWORD!" << endl;
                    }
                    break; // Stop searching once the user is found
                }
            }

            if (!userFound) {
                cout << "USERNAME NOT FOUND" << endl;
                cout << "LOGIN FAILED! PLEASE CHECK YOUR USERNAME AND TRY AGAIN." << endl;
            }

            MyReadFile.close();
        }
        else if (choice != 3) {
            cout << "INVALID CHOICE! PLEASE ENTER 1, 2, OR 3." << endl;
        }

    } while (choice != 3);

    cout << "THANK YOU FOR USING SAFAR SENSE!" << endl;
    return 0;
}
