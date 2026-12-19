#include <iostream>
<<<<<<< HEAD
using namespace std;  
=======
#include <fstream>
#include <string>
#include <random>
using namespace std;


void MainMenue(){
  int choice;
  cout<<"Welcome Dear User \n" ;
  cout<<"1. View All Destinations \n";
  cout<<"2. Search Destination \n";
  cout<<"3. Create a Trip \n";
  cout<<"4. View My Trips \n";
  cout<<"5. Delete a Trip \n ";
  cout<<"7. Weather Information \n";
  cout<<"8. Route Information \n";
  cout<<"9. Logout \n";  

  
  cout<<"Enter Your Choice: ";
  cin>>choice;
}
ofstream MyFile("Destinations.txt",ios::app) ;
default_random_engine generator;

 

void AddDestinations(){
string Destination ,Country ,Region; 
int Input ;
// ofstream MyFile("Destinations.txt",ios::app) ;
 uniform_int_distribution<int>disturb(0,100) ; 
 int number  = disturb(generator);
 string num = to_string(number) ; 
cout<<"Enter Destination Data: ";
cin>>Destination;
cout<<"Enter Country: " ;
cin>>Country;
cout<<"Enter Region: ";
cin>>Region;
string Location = num+" | "+Destination+" | "+Country+" | "+Region;
MyFile<<Location<<endl; 
cout<<"Press 1 to Continue: " ;
cin>>Input ;
while(Input!=1){
  MyFile.close() ;
  return ;
}
AddDestinations();
}

void DestinationDetail(){
  string mydata ;
  cout<<" ------------------------------------ \n" ;
  cout<<"         DESTINATION DETAILS  \n" ;
  cout<<" ------------------------------------ \n"; 
  cout<<endl;
  ofstream ReadFile("DestinationDetails.txt",ios::app);
  // ReadFile<<
  ifstream Read("Destination.txt",ios::app) ; 
  getline(Read,mydata) ; 
  





}



void Admin(){
  int choice ; 
  cout<<" --------------------------------------------------------------- \n";
  cout<<"             ADMIN PANEL \n";
  cout<<" --------------------------------------------------------------- \n";
  cout<<endl;
  do{
  cout<<"1. Add Destination \n";
  cout<<"2. Add Destination Detail \n";
  cout<<"3. Add Weather Information \n";
  cout<<"4. Add Route Information \n";
  cout<<"5. Exit \n";
  cout<<"Enter: ";
  cin>>choice ;
  switch(choice){
    case 1:
      AddDestinations();
      break ; 
    // case 2:
    //    DestinationDetail();
    //    break ; 
    // case 3:
    //   WeatherInfo() ;
    //   break ;
    // case 4:
    //    RouteInfo();
    //    break ;
  } 
} while(choice!= 5) ;
  return ;
}



int main(){
  int choice;
  cout<<"--------------------------------------------------"<<endl;
  cout<<"                 SAFAR SENSE             "<<endl;
  cout<< "         YOUR SMART TRAVEL PARTNER   "<<endl;
  cout<<" --------------------------------------------------"<<endl;


  string user , pas;
  ofstream MyFile("UserInfo.txt",ios::app);
  bool flag = false;
  do{
  cout<< " MAIN MENU "<<"\n"<<endl;
  cout<<" 1:SIGNUP"<<endl;
  cout<<" 2:LOGIN"<<endl;
  cout<<" 3:EXIT"<<endl<<"\n";
  cout<<" ---------------------------------------------\n ";
  cout<<"ENTER YOUR CHOICE: ";
  cin>>choice;
  while(choice != 1 && choice != 2 && choice != 3){
      cout<<"ENTER A VALID CHOICE: ";
      cin>>choice;
  }
     if(choice == 1){
       cout<<"ENTER A USERNAME: ";
       cin>>user;
       cout<<"ENTER A PASSWORD: ";
       cin>>pas;
       MyFile<<user<<endl;
       MyFile<<pas<<endl;
       cout<<"ACCOUNT CREATED SUCCESSFULLY! "<<endl;
       cout<<" WELCOME TO SAFAR SENSE, "<<user<<endl;
     }
     if(choice == 2){
      cout<<" --------------------------------"<<endl;
      cout<<"           USER LOGIN           "<<endl;
      cout<<" --------------------------------"<<endl;
      cout<<"ENTER USERNAME: ";
      cin>>user;
      cout<<"\n";
      cout<<"ENTER A PASSWORD: ";
      cin>>pas;
     bool flag = false;
      if(user == "Muizz" && pas == "1234"){
        cout<<"WELCOME ADMIN "<<user<<endl;  
        Admin();
        flag = true; 
      }
     ifstream MyReadFile("UserInfo.txt",ios::app);
     string  data ;
     getline(MyReadFile,data);
     while(data != "" && flag != true){ // I USED || INSTEAD OF && HERE
     if(user == data){
       getline(MyReadFile,data);
       if(pas == data){
         cout<<"LOGIN SUCCESSFULL"<<endl;
         // now use the function here
         MainMenue() ; 
         cout<<"Welcome back, "<<user<<endl;
         flag = true;

       }}
      else{
        getline(MyReadFile,data);
      }
      getline(MyReadFile,data);

  } if(flag!= true){
    if (user != data){
      cout<<endl;
      cout<< "USERNAME NOT FOUND"<<endl<<"\n";
      cout<<"LOGIN FAILED! "<<endl<<"\n";
      cout<<"PLEASE CHECK YOUR USERNAME AND TRY AGAIN"<<endl<<"\n";
    }
    else{
      cout<<"INCORRECT PASSWORD"<<endl;
    } 
  }}}
while(choice != 3 && flag != true); // use and here 

cout<<"Thank you for chosing Safar Sense "<<user;

}
>>>>>>> 65fd4dba4baf0d781775024e080949ae1f81f7c5




//ABRAR'S PART


// A destination and its weather can be at different positions in their arrays.
int findWeatherIndex(int id){
    for(int i = 0; i < weatherCount; i++){
        if(weatherDestinationID[i] == id){
            return i;
        }
    }
    return -1;
}

int findDestinationIndex(int id){
    for(int i = 0; i < destinationCount; i++){
        if(destinationID[i] == id){
            return i;
        }
    }
    return -1;
}

void displayWeather(int id){
    int destinationIndex = findDestinationIndex(id);
    if(destinationIndex == -1){
        cout << "\nDestination Not Found\n";
        return;
    }

    int weatherIndex = findWeatherIndex(id);
    if(weatherIndex == -1){
        cout << "\nWeather Information Not Available\n";
        return;
    }

    cout << "\n" << string(50, '=') << "\n";
    cout << "                 WEATHER DETAILS\n";
    cout << string(50, '=') << "\n\n";
    cout << "Destination ID: " << id << "\n";
    cout << "Destination Name: " << destination[destinationIndex] << "\n";
    cout << "Minimum Temperature: " << minTemp[weatherIndex] << " C\n";
    cout << "Maximum Temperature: " << maxTemp[weatherIndex] << " C\n";
    cout << "Rain Probability: " << rainProb[weatherIndex] << "%\n";
    cout << string(50, '=') << "\n";
}

void viewWeatherDetails(){
    int searchID;
    string input;
    cout << "Enter destination ID: ";
    if(!getline(cin >> ws , input)){
        return;
    }
    if(input.length() == 0 || input.length() > 3){
        cout << "\nInvalid destination ID\n";
        return;
    }
    for(size_t i = 0; i < input.length(); i++){
        if(input[i] < '0' || input[i] > '9'){
            cout << "\nInvalid destination ID\n";
            return;
        }
    }
    searchID = stoi(input);

    if(searchID < 1 || searchID > 100){
        cout << "\nInvalid destination ID\n";
        return;
    }
    displayWeather(searchID);
}

string convertToLower(string name){
    for(size_t i = 0; i < name.length(); i++){
        name[i] = tolower(static_cast<unsigned char>(name[i]));
    }
    return name;
}

void printTripDate(int i){
    if(tripDay[i] < 10) cout << "0";
    cout << tripDay[i] << "/";
    if(tripMonth[i] < 10) cout << "0";
    cout << tripMonth[i] << "/" << tripYear[i];
}

// Both trip menus must check ownership when listing AND selecting a trip.
int selectSavedTrip(){
    bool hasTrips = false;
    cout << left << setw(14) << "Trip ID" << setw(24) << "Destination" << "Travel Date\n";
    cout << string(50, '-') << "\n";
    for(int i = 0; i < tripCount; i++){
        if(tripUsername[i] != currentUsername) continue;

        int destinationIndex = findDestinationIndex(tripDestinationID[i]);
        string name = "Unavailable";
        if(destinationIndex != -1) name = destination[destinationIndex];

        cout << left << setw(14) << tripID[i] << setw(24) << name;
        printTripDate(i);
        cout << "\n";
        hasTrips = true;
    }

    if(!hasTrips){
        cout << "\nYou have no saved trips\n";
        return -1;
    }

    string searchTripID;
    cout << "\nEnter trip ID: ";
    if(!getline(cin >> ws, searchTripID)) return -1;

    for(int i = 0; i < tripCount; i++){
        if(tripID[i] == searchTripID && tripUsername[i] == currentUsername){
            return i;
        }
    }
    cout << "\nTrip not found\n";
    return -1;
}

void weatherForSavedTrip(){
    cout << "\nWEATHER FOR MY SAVED TRIP\n";
    int tripIndex = selectSavedTrip();
    if(tripIndex == -1) return;

    displayWeather(tripDestinationID[tripIndex]);
}

void searchWeatherByDestinations(){
    string searchName;
    cout << "Enter destination name for search: ";
    if(!getline(cin >> ws, searchName)) return;

    searchName = convertToLower(searchName);
    for(int i = 0; i < destinationCount; i++){
        if(searchName == convertToLower(destination[i])){
            displayWeather(destinationID[i]);
            return;
        }
    }
    cout << "\nDestination Not Found\n";
}

void viewAllWeather(){
    if(weatherCount == 0){
        cout << "\nWeather Information Not Available\n";
        return;
    }

    cout << left << setw(10) << "ID"
         << setw(20) << "DESTINATION"
         << setw(15) << "MIN TEMP(C)"
         << setw(15) << "MAX TEMP(C)"
         << setw(10) << "RAIN%" << "\n";
    cout << string(70, '-') << "\n";

    for(int i = 0; i < weatherCount; i++){
        int destinationIndex = findDestinationIndex(weatherDestinationID[i]);
        string name = "Unavailable";
        if(destinationIndex != -1) name = destination[destinationIndex];

        cout << left << setw(10) << weatherDestinationID[i]
             << setw(20) << name
             << setw(15) << minTemp[i]
             << setw(15) << maxTemp[i]
             << setw(10) << rainProb[i] << "\n";
    }
    cout << string(70, '-') << "\n";

    int choice;

    while(true){
        cout << "\n1. View Weather Details of a Destination\n"
            << "2. Search Weather by Destination\n"
            << "3. Return to Weather Menu\n"
            << "\nEnter your choice: ";

        string input;

        if(!getline(cin >> ws , input)){
            return;
        }

        if(input.length() != 1 || input[0] < '1' || input[0] > '3'){
            cout << "\nInvalid Input\n";
            continue;
        }

        choice = input[0] - '0';

        switch(choice){
            case 1:
                viewWeatherDetails();
                break;

            case 2:
                searchWeatherByDestinations();
                break;

            case 3:
                return;
        }
    }
}

void weatherMenu(){
    while(true){
        cout << "\n------------------------------------------\n";
        cout << "             WEATHER INFORMATION\n";
        cout << "------------------------------------------\n\n";
        cout << "1. View Weather of All Destinations\n"
             << "2. Search Weather by Destination\n"
             << "3. View Weather for My Saved Trip\n"
             << "4. Return to Main Menu\n"
             << "\nEnter your choice: ";

        string input;
        if(!getline(cin >> ws, input)) return;
        if(input.length() != 1 || input[0] < '1' || input[0] > '4'){
            cout << "\nInvalid Input\n";
            continue;
        }

        int choice = input[0] - '0';
        switch(choice){
            case 1:
                viewAllWeather();
                break;
            case 2:
                searchWeatherByDestinations();
                break;
            case 3:
                weatherForSavedTrip();
                break;
            case 4:
                return;
        }
    }
}

void loadWeatherData(){
    ifstream MyFile("WeatherInfo.txt");
    weatherCount = 0;
    if(!MyFile.is_open()){
        cout << "WeatherInfo.txt not found\n";
        return;
    }
    string line;

    while(getline(MyFile, line)){
        int pipeCount = 0;
        stringstream ss(line);

        for(size_t i = 0; i < line.length(); i++){
            if(line[i] == '|'){
                pipeCount++;
            }
        }
        if(pipeCount != 3){
            cout << "Invalid Record\n";
            continue;
        }

        string id, minimum, maximum, rain;
        if(!getline(ss, id, '|') ||
            !getline(ss, minimum, '|') ||
            !getline(ss, maximum, '|') ||
            !getline(ss, rain)){

            cout << "Incomplete records\n";
            continue;
        }

        stringstream idStream(id);
        stringstream minStream(minimum);
        stringstream maxStream(maximum);
        stringstream rainStream(rain);

        int tempID;
        float tempMinimum , tempMaximum , tempRain;
        char extra;

        //Validate destination ID
        if(!(idStream >> tempID) || (idStream >> extra)){
            cout << "Invalid Destination ID\n";
            continue;
        }

        // Validate Minimum Temperature
        if(!(minStream >> tempMinimum) || (minStream >> extra)){
            cout << "Invalid Minimum Temperature\n";
            continue;
        }

        // Validate Maximum Temperature
        if(!(maxStream >> tempMaximum) || (maxStream >> extra)){
            cout << "Invalid Maximum Temperature\n";
            continue;
        }

        // Validate Rain Probability
        if(!(rainStream >> tempRain) || (rainStream >> extra)){
            cout << "Invalid Rain Probability\n";
            continue;
        }

        // Destination ID validation
        if(tempID < 1 || tempID > 100){
            cout << "Destination ID Out of Range\n";
            continue;
        }

        // Temperature validation
        if(tempMinimum > tempMaximum){
            cout << "Invalid Temperature Range\n";
            continue;
        }

        // Rain probability validation
        if(tempRain < 0 || tempRain > 100){
            cout << "Invalid Rain Probability\n";
            continue;
        }

        if(findDestinationIndex(tempID) == -1){
            cout << "Destination Does Not Exist\n";
            continue;
        }

        if(findWeatherIndex(tempID) != -1){
            cout << "Duplicate Weather Record\n";
            continue;
        }
        if(weatherCount >= MAX_DESTINATIONS){
            cout << "Storage Capacity Reached\n";
            break;
        }

        weatherDestinationID[weatherCount] = tempID;
        minTemp[weatherCount] = tempMinimum;
        maxTemp[weatherCount] = tempMaximum;
        rainProb[weatherCount] = tempRain;
        weatherCount++;

    }
    MyFile.close();
    return;
}

// Write all remaining trips, including those of the other users.
bool saveAllTrips(){
    if(!tripsLoadedSuccessfully) return false;

    ofstream file("trips.tmp");
    if(!file) return false;
    for(int i=0; i<tripCount; i++){
        file << tripID[i] << "|" << tripUsername[i] << "|" << tripDestinationID[i]
             << "|" << tripDay[i] << "|" << tripMonth[i] << "|" << tripYear[i]
             << "|" << tripDuration[i] << "|" << tripTravellers[i]
             << "|" << tripPerPersonBudget[i] << "|" << tripGroupBudget[i] << "\n";
    }
    file.close();
    if(!file) return false;

    // Keep the original until the replacement is ready.
    ifstream backup("trips.bak");
    if(backup || rename("trips.txt","trips.bak") != 0) return false;
    if(rename("trips.tmp","trips.txt") != 0){
        if(rename("trips.bak","trips.txt") != 0)
            cout << "Recover your trips from trips.bak\n";
        return false;
    }
    if(remove("trips.bak") != 0) cout << "Backup kept in trips.bak\n";
    lastTripNeedsNewLine = false;
    return true;
}

void deleteTrip(){
    cout << "\nDELETE A TRIP\n";
    if(!tripsLoadedSuccessfully){
        cout << "Cannot delete until trips.txt loads completely.\n";
        return;
    }
    int deleteIndex = selectSavedTrip();
    if(deleteIndex == -1) return;

    int destinationIndex = findDestinationIndex(tripDestinationID[deleteIndex]);
    cout << "\nTrip ID: " << tripID[deleteIndex] << "\n";
    cout << "Destination: ";
    if(destinationIndex == -1) cout << "Unavailable";
    else cout << destination[destinationIndex];
    cout << "\nTravel Date: ";
    printTripDate(deleteIndex);
    cout << "\n";

    while(true){
        cout << "Delete this trip permanently?\n"
             << "1. Yes\n2. No\n\nEnter your choice: ";
        string input;
        if(!getline(cin >> ws, input)) return;

        if(input == "2"){
            cout << "\nDeletion cancelled\n";
            return;
        }
        if(input != "1"){
            cout << "\nInvalid Input\n";
            continue;
        }

        // Keep all ten fields of each trip together as we close the gap.
        for(int i = deleteIndex; i < tripCount - 1; i++){
            tripID[i] = tripID[i+1];
            tripUsername[i] = tripUsername[i+1];
            tripDestinationID[i] = tripDestinationID[i+1];
            tripDay[i] = tripDay[i+1];
            tripMonth[i] = tripMonth[i+1];
            tripYear[i] = tripYear[i+1];
            tripDuration[i] = tripDuration[i+1];
            tripTravellers[i] = tripTravellers[i+1];
            tripPerPersonBudget[i] = tripPerPersonBudget[i+1];
            tripGroupBudget[i] = tripGroupBudget[i+1];
        }
        tripCount--;
        if(saveAllTrips()){
            cout << "\nTrip deleted successfully\n";
        }else{
            cout << "\nCould not save changes. Reloading trips.\n";
            loadTrips();
        }
        return;
    }
}