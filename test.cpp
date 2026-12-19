// SafarSense
#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <cstdio>
#include <iomanip>
#include <cctype>
#include <ctime>
#include <sstream>
#include <limits>
using namespace std;

const int MAX_DESTINATIONS = 100;
const int MAX_TRIPS = 200;

string currentUsername;

// Destination arrays
int destinationID[MAX_DESTINATIONS];
string destination[MAX_DESTINATIONS];
string country[MAX_DESTINATIONS];
string region[MAX_DESTINATIONS];
int destinationCount = 0;

// Weather arrays
int weatherDestinationID[MAX_DESTINATIONS];
float minTemp[MAX_DESTINATIONS];
float maxTemp[MAX_DESTINATIONS];
float rainProb[MAX_DESTINATIONS];
int weatherCount = 0;

// Trip arrays
string tripID[MAX_TRIPS];
string tripUsername[MAX_TRIPS];
int tripDestinationID[MAX_TRIPS];
int tripDay[MAX_TRIPS];
int tripMonth[MAX_TRIPS];
int tripYear[MAX_TRIPS];
int tripDuration[MAX_TRIPS];
int tripTravellers[MAX_TRIPS];
long long tripPerPersonBudget[MAX_TRIPS];
long long tripGroupBudget[MAX_TRIPS];
int tripCount = 0;
bool tripsLoadedSuccessfully = false;
bool lastTripNeedsNewLine = false;

int date;
int month;
int year;
int current_year;
int current_month;
int current_date;
string selected_destination;
string selected_country;
string selected_region;
int days,travellers;
int choice;
long long per_person_budget;
long long group_budget;
int selected_destinationID;

int findDestinationIndex(int id);
int findWeatherIndex(int id);
string convertToLower(string name);
void loadDestinations();
void loadWeatherData();
void loadTrips();
void viewAllDestinations();
void createTrip();
void viewMyTrips();
void deleteTrip();
void packingMenu();
void weatherMenu();
void packingadvice(float minimum,float maximum,float rain);

// Check one number at a time so letters don't leave cin stuck.
bool readNumber(int *number, int low, int high){
    string input;
    while(getline(cin >> ws, input)){
        stringstream ss(input);
        char extra;
        if((ss >> *number) && !(ss >> extra) && *number >= low && *number <= high)
            return true;
        cout<<"Enter a whole number from "<<low<<" to "<<high<<": ";
    }
    return false;
}

bool readField(string &value){
    while(getline(cin >> ws, value)){
        if(value.find('|') == string::npos) return true;
        cout<<"Please enter again without | : ";
    }
    return false;
}

// Each line must have the right number of fields before we copy it to the arrays.
bool splitRecord(string line, string fields[], int count){
    stringstream ss(line);
    for(int i=0; i<count; i++){
        if(!getline(ss,fields[i],'|') || fields[i].empty()) return false;
    }
    return ss.eof();
}

bool validInt(string text, int &value){
    stringstream ss(text);
    char extra;
    if(!(ss >> value) || (ss >> extra)) return false;
    return true;
}

// Existing account and admin code. Muizz will update this section.
void MainMenue(){
  int choice;
  do{
    cout<<"Welcome Dear User \n" ;
    cout<<"1. View All Destinations \n";
    cout<<"2. Search Destination (pending) \n";
    cout<<"3. Create a Trip \n";
    cout<<"4. View My Trips \n";
    cout<<"5. Delete a Trip \n";
    cout<<"6. Packing Advice \n";
    cout<<"7. Weather Information \n";
    cout<<"8. Logout \n";
    cout<<"Enter Your Choice: ";
    if(!readNumber(&choice,1,8)) return;
    if(choice!=8 && destinationCount==0){
      cout<<"No destinations loaded. Check Destinations.txt."<<endl;
      continue;
    }
    switch(choice){
      case 1: viewAllDestinations(); break;
      case 2: cout<<"Destination search is pending."<<endl; break;
      case 3: createTrip(); break;
      case 4: viewMyTrips(); break;
      case 5: deleteTrip(); break;
      case 6: packingMenu(); break;
      case 7: weatherMenu(); break;
    }
  }while(choice!=8 && cin);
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
if(!(cin>>Input)) return;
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
  ifstream Read("Destinations.txt") ;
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
  cout<<"2. Add Destination Detail (pending) \n";
  cout<<"3. Add Weather Information (pending) \n";

  cout<<"4. Exit \n";
  cout<<"Enter: ";
  if(!readNumber(&choice,1,4)) return;
  switch(choice){
    case 1:
      AddDestinations();
      break ;
    case 2:
    case 3:
      cout<<"Pending admin integration."<<endl;
      break;
  }
} while(choice!= 4 && cin) ;
  return ;
}

int main(){
  loadDestinations();
  if(destinationCount==0)
    cout<<"Check Destinations.txt. Each place needs a unique ID from 1 to 100 and four fields separated by |."<<endl;
  loadWeatherData();
  loadTrips();
  int choice;
  cout<<"--------------------------------------------------"<<endl;
  cout<<"                 SAFAR SENSE             "<<endl;
  cout<< "         YOUR SMART TRAVEL PARTNER   "<<endl;
  cout<<" --------------------------------------------------"<<endl;


  string user , pas;
  ofstream MyFile("UserInfo.txt",ios::app);
  do{
  cout<< " MAIN MENU "<<"\n"<<endl;
  cout<<" 1:SIGNUP"<<endl;
  cout<<" 2:LOGIN"<<endl;
  cout<<" 3:EXIT"<<endl<<"\n";
  cout<<" ---------------------------------------------\n ";
  cout<<"ENTER YOUR CHOICE: ";
  if(!readNumber(&choice,1,3)) return 0;
     if(choice == 1){
       cout<<"ENTER A USERNAME: ";
       if(!readField(user)) return 0;
       cout<<"ENTER A PASSWORD: ";
       if(!getline(cin >> ws,pas)) return 0;
       // Saved trips belong to a username, so two accounts cannot share it.
       ifstream accounts("UserInfo.txt");
       string name, password;
       bool taken = (user == "Muizz");
       while(getline(accounts,name) && getline(accounts,password)){
         if(name == user) taken = true;
       }
       if(taken){
         cout<<"Username already taken."<<endl;
         continue;
       }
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
      if(!readField(user)) return 0;
      cout<<"\n";
      cout<<"ENTER A PASSWORD: ";
      if(!getline(cin >> ws,pas)) return 0;
     bool flag = false;
      if(user == "Muizz" && pas == "1234"){
        cout<<"WELCOME ADMIN "<<user<<endl;
        Admin();
        flag = true;
      }
     ifstream MyReadFile("UserInfo.txt");
     string  data ;
     getline(MyReadFile,data);
     while(data != "" && flag != true){ // I USED || INSTEAD OF && HERE
     if(user == data){
       getline(MyReadFile,data);
       if(pas == data){
         cout<<"LOGIN SUCCESSFULL"<<endl;
         currentUsername = user;
         MainMenue() ;
         currentUsername.clear();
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
while(choice != 3 && cin);

cout<<"Thank you for chosing Safar Sense "<<user;

}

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

// SHAHERYAR'S PART

void loadDestinations(){
    ifstream file("Destinations.txt");
    if (!file){
        cout << "Error opening Destinations.txt. Run from the SafarSense folder." << endl;
        return;
    }
    string line, fields[4];
    destinationCount=0;
    while(getline(file,line)){
        int id;
        if(!splitRecord(line,fields,4) || !validInt(fields[0],id) ||
           id<1 || id>MAX_DESTINATIONS || findDestinationIndex(id)!=-1){
            cout<<"Invalid or duplicate destination ID."<<endl;
            destinationCount=0;
            return;
        }
        destinationID[destinationCount]=id;
        destination[destinationCount]=fields[1];
        country[destinationCount]=fields[2];
        region[destinationCount]=fields[3];
        destinationCount++;
    }
    file.close();
}

void viewAllDestinations(){
    for(int i=0;i<destinationCount;i++){
        cout<<destinationID[i]<<". "<<destination[i]<<" - "<<country[i]<<" - "<<region[i]<<endl;
    }
}

void destinationdisplay(){
    cout<<"=================================================="<<endl;
    cout<<"        CREATE YOUR TRIP PLAN          "<<endl;
    cout<<"=================================================="<<endl;
    viewAllDestinations();
}
void selectdestination(){

     int entered_id;
    int found=-1;
    while(found==-1){
        cout<<"Enter the destination ID: ";
        if(!readNumber(&entered_id,1,100)) return;
        for(int i=0;i<destinationCount;i++){
            if(destinationID[i]==entered_id){
                found=i;
                break;
            }
        }
        if(found==-1){
            cout<<"Destination not found. Please enter a valid ID."<<endl;
        }

    }
     selected_destinationID=destinationID[found];
     selected_destination=destination[found];
        selected_country=country[found];
        selected_region=region[found];
        cout<<"You have selected: "<<selected_destination<<endl;
        cout<<"Country: "<<selected_country<<endl;
        cout<<"Region: "<<selected_region<<endl;

    cout<<"=================================================="<<endl;

}
bool isleapyear(int y){
   return ( y%4==0 && y%100!=0) || y%400==0;
}

int daysInMonth(int m,int y){
    int months[2][12]={
        {31,28,31,30,31,30,31,31,30,31,30,31},
        {31,29,31,30,31,30,31,31,30,31,30,31}
    };
    if(m<1 || m>12) return 0;
    if(isleapyear(y)) return months[1][m-1];
    return months[0][m-1];
}

void currentdate(){
    long long seconds=time(0);
    long long days=seconds/(24*60*60);
    int y=1970;
    while(true){
        int days_in_year=isleapyear(y)?366:365;
        if(days>=days_in_year){
            days=days-days_in_year;
            y++;
        }
        else {
            break;
        }
    }
    int m=0;
    while(days>=daysInMonth(m+1,y)){
        days=days-daysInMonth(m+1,y);
        m++;
    }
    current_year=y;
    current_month=m+1;
    current_date=days+1;

}
void dateselection(){
 cout<<"=================================================="<<endl;
    cout<<"              SELECT TRIP DATE          "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Enter the year of your trip: ";
    if(!readNumber(&year,1,9999)) return;
    cout<<"Enter the month of your trip: ";
    if(!readNumber(&month,1,12)) return;
    cout<<"Enter the date of your trip: ";
    if(!readNumber(&date,1,31)) return;
    do{
    if(year<current_year){
        cout<<"Invalid year. Please select a valid year."<<endl;
        cout<<"Enter the year of your trip: ";
        if(!readNumber(&year,1,9999)) return;
    }
    else if(year==current_year && month<current_month){
        cout<<"Invalid month. Please select a valid month."<<endl;
        cout<<"Enter the month of your trip: ";
        if(!readNumber(&month,1,12)) return;
    }
    else if(date>daysInMonth(month,year) ||
            (year==current_year && month==current_month && date<current_date)){
        cout<<"Invalid date. Please select a valid date."<<endl;
        cout<<"Enter the date of your trip: ";
        if(!readNumber(&date,1,daysInMonth(month,year))) return;
    }
}while(year<current_year || (year==current_year && month<current_month) ||
       date>daysInMonth(month,year) ||
       (year==current_year && month==current_month && date<current_date));
 cout<<"=================================================="<<endl;
    cout<<"Enter the number of days for your trip: ";
    if(!readNumber(&days,1,3650)) return;
    cout<<"Enter the number of travellers for your trip: ";
    if(!readNumber(&travellers,1,10000)) return;
    cout<<"Your trip is scheduled for "<<days<<" days with "<<travellers<<" travellers."<<endl;
    cout<<"Trip Date: "<<date<<"/"<<month<<"/"<<year<<endl;
   cout<<"=================================================="<<endl;
    cout<<"              TRIP DETAILS             "<<endl;

}
void budgetestimation(){
   do{
    cout<<"=================================================="<<endl;
    cout<<"              BUDGET ESTIMATION          "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Destination: "<<selected_destination<<endl;
    cout<<"Trip Date: "<<date<<"/"<<month<<"/"<<year<<endl;
    cout<<"Number of Days: "<<days<<endl;
    cout<<"Number of Travellers: "<<travellers<<endl;
    cout<<"Estimated expenses per person: "<<endl;
    cout<<"Accommodation:  PKR"<<2500*days<<endl;
    cout<<"Food:  PKR"<<1200*days<<endl;
        cout<<"Transportation:  PKR"<<3000<<endl;
      per_person_budget = (2500*days + 1200*days + 3000);
    cout<<"Total Estimated Expense per person:  PKR"<<per_person_budget<<endl;
     group_budget = per_person_budget * travellers;
    cout<<"Total Group Budget:  PKR"<<group_budget<<endl;
    cout<<"=================================================="<<endl;
    cout<<"1. Confirm Trip"<<endl;
    cout<<"2. Change Trip Details"<<endl;
    cout<<"3. Cancel Trip"<<endl;
    cout<<"Enter your choice: ";
    if(!readNumber(&choice,1,3)) return;
    if (choice == 2)
        {
            cout << "1.Change Destination"<<endl;
            cout << "2.Change Trip Date and Duration"<<endl;
            cout << "3.Change Number of Travellers"<<endl;
            cout << "Enter your choice: ";
            int change;
            if(!readNumber(&change,1,3)) return;

            if (change == 1)
            {
                destinationdisplay();
                selectdestination();
            }
            else if (change == 2)
            {
                dateselection();
            }
            else if (change == 3)
            {
                cout << "Enter number of travellers: ";
                if(!readNumber(&travellers,1,10000)) return;
            }
            else
            {
                cout << "Invalid choice." << endl;
            }
        }

    } while (choice == 2 && cin);
}

bool tripExists(string id){
    for(int i=0;i<tripCount;i++){
        if(tripID[i]==id) return true;
    }
    return false;
}

bool validBudget(string text,long long &amount){
    stringstream ss(text);
    char extra;
    if(!(ss>>amount) || (ss>>extra) || amount<0) return false;
    return true;
}

void loadTrips(){
    ifstream file("trips.txt");
    tripCount=0;
    tripsLoadedSuccessfully=file.is_open();
    lastTripNeedsNewLine=false;
    string line, data[10];
    while(getline(file,line)){
        // A text file can end immediately after the last budget.
        lastTripNeedsNewLine=file.eof();
        int i=tripCount;
        if(i>=MAX_TRIPS || !splitRecord(line,data,10) || tripExists(data[0])){
            tripsLoadedSuccessfully=false;
            continue;
        }
        if(!validInt(data[2],tripDestinationID[i]) || findDestinationIndex(tripDestinationID[i])==-1 ||
           !validInt(data[3],tripDay[i]) || !validInt(data[4],tripMonth[i]) ||
           !validInt(data[5],tripYear[i]) || !validInt(data[6],tripDuration[i]) ||
           !validInt(data[7],tripTravellers[i]) || !validBudget(data[8],tripPerPersonBudget[i]) ||
           !validBudget(data[9],tripGroupBudget[i])){
            tripsLoadedSuccessfully=false;
            continue;
        }
        if(tripDay[i]<1 || tripDay[i]>daysInMonth(tripMonth[i],tripYear[i]) ||
           tripYear[i]<1 || tripYear[i]>9999 || tripDuration[i]<1 || tripTravellers[i]<1){
            tripsLoadedSuccessfully=false;
            continue;
        }
        tripID[i]=data[0];
        tripUsername[i]=data[1];
        tripCount++;
    }
    if(file.bad()) tripsLoadedSuccessfully=false;
    if(!tripsLoadedSuccessfully)
        cout<<"Check trips.txt. Saving and deleting trips are disabled."<<endl;
}

string generateTripID(){
    for(int i=1;i<=999;i++){
        stringstream id;
        id<<"TRP"<<setfill('0')<<setw(3)<<i;
        if(!tripExists(id.str())) return id.str();
    }
    return "";
}

bool savetrip(){
    if(!tripsLoadedSuccessfully || tripCount>=MAX_TRIPS) return false;
    ofstream file("trips.txt",ios::app);
    if(!file){
        cout<<"Error opening file."<<endl;
        return false;
    }
    string tripid=generateTripID();
    if(lastTripNeedsNewLine) file<<endl;
    file<<tripid<<"|"<<currentUsername<<"|"<<selected_destinationID<<"|"
        <<date<<"|"<<month<<"|"<<year<<"|"
        <<days<<"|"<<travellers<<"|"<<per_person_budget<<"|"<<group_budget<<endl;
    file.close();
    if(!file) return false;
    loadTrips();
    if(!tripsLoadedSuccessfully || !tripExists(tripid)) return false;
    cout<<"Trip ID: "<<tripid<<endl;
    return true;
}

void packingForDestination(int id){
    int i=findWeatherIndex(id);
    if(i==-1){
        cout<<"Weather Information Not Available"<<endl;
        return;
    }
    packingadvice(minTemp[i],maxTemp[i],rainProb[i]);
}

void packingMenu(){
    int option;
    cout<<"1. Select destination"<<endl;
    cout<<"2. Select saved trip"<<endl;
    cout<<"3. Return to Main Menu"<<endl;
    cout<<"Enter your choice: ";
    if(!readNumber(&option,1,3)) return;
    if(option==1){
        viewAllDestinations();
        selectdestination();
        if(cin) packingForDestination(selected_destinationID);
    }
    else if(option==2){
        int i=selectSavedTrip();
        if(i!=-1) packingForDestination(tripDestinationID[i]);
    }
}

void tripconfirmation(){
    if(!savetrip()){
        cout<<"Trip could not be saved."<<endl;
        return;
    }
      cout<<"=================================================="<<endl;
    cout<<"              TRIP CONFIRMATION          "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Destination: "<<selected_destination<<endl;
    cout<<"Country: "<<selected_country<<endl;
    cout<<"Region: "<<selected_region<<endl;
    cout<<"Trip Date: "<<date<<"/"<<month<<"/"<<year<<endl;
    cout<<"Number of Days: "<<days<<endl;
    cout<<"Number of Travellers: "<<travellers<<endl;
    cout<<"Estimated Expense per person:  PKR "<<per_person_budget<<endl;
    cout<<"Total Group Budget:  PKR "<<group_budget<<endl;
    cout<<"Your trip has been confirmed. Have a safe journey!"<<endl;
    cout<<"=================================================="<<endl;
    do{
        cout<<"1. Check Weather Information"<<endl;
        cout<<"2. Packing advice"<<endl;
        cout<<"3. Return to Main Menu"<<endl;
        cout<<"Enter your choice: ";
        if(!readNumber(&choice,1,3)) return;
        if(choice==1) displayWeather(selected_destinationID);
        else if(choice==2) packingForDestination(selected_destinationID);
    }while(choice!=3);
}

void packingadvice(float minimum,float maximum,float rain){

    cout<<"=================================================="<<endl;
    cout<<"                 PACKING ADVICE          "<<endl;
    cout<<"=================================================="<<endl;

    if(minimum<0){
        cout<<"CLOTHING RECOMMENDATIONS FOR COLD WEATHER:"<<endl;
        cout<<"1. Insulated winter jacket"<<endl;
        cout<<"2.Thermal base layers"<<endl;
        cout<<"3. Warm hat and gloves"<<endl;
        cout<<"4. Scarf or neck warmer"<<endl;
        cout<<"5. Hand warmers"<<endl;
        cout<<"FOOTWEAR RECOMMENDATIONS FOR COLD WEATHER:"<<endl;
        cout<<"1. Insulated waterproof boots"<<endl;
        cout<<"2. Thick wool socks"<<endl;
        cout<<"3. Extra warm  socks"<<endl;
        cout<<"ESSENTIAL ACCESSORIES: "<<endl;
        cout<<"1.Thermos or insulated water bottles"<<endl;
        cout<<"2.Lip balm and moisturizer"<<endl;
        cout<<"3. Power Bank"<<endl;
        cout<<"4. Flash light or headlamp"<<endl;
        cout<<"TRAVEL PRECAUTIONS: "<<endl;
        cout<<"Check road conditions before departure."<<endl;
        cout<<"Be prepared for possible snowfall"<<endl;
        cout<<"Keep extra warm clothing"<<endl;
    }
    else if(minimum<10){
        cout<<"CLOTHING RECOMMENDATIONS FOR COOL WEATHER:"<<endl;
        cout<<"1. Warm jacket"<<endl;
        cout<<"2. Sweaters or hoodies"<<endl;
        cout<<"3. Long-sleeve shirts"<<endl;
        cout<<"4. Jeans or pants"<<endl;

        cout<<"FOOTWEAR RECOMMENDATIONS FOR COOL WEATHER:"<<endl;
        cout<<"1. Comfortable shoes"<<endl;
        cout<<"2. Normal socks"<<endl;
        cout<<"ESSENTIAL ACCESSORIES:"<<endl;
        cout<<"1. Thermos or insulated water bottles"<<endl;
        cout<<"2. Lip balm and moisturizer"<<endl;
        cout<<"3. Power Bank"<<endl;
        cout<<"4. Flashlight or headlamp"<<endl;
        cout<<"TRAVEL PRECAUTIONS:"<<endl;
        cout<<"Check road conditions before departure."<<endl;
        cout<<"Be prepared for possible rainfall"<<endl;
        cout<<"Carry warm clothing for cooler evenings"<<endl;
    }

else if(minimum<20){
    cout<<"1. T-shirts"<<endl;
    cout<<"2. Shorts or skirts"<<endl;
    cout<<"3. Sandals or flip-flops"<<endl;
    cout<<"4. Sunglasses"<<endl;
    cout<<"5. Sunscreen"<<endl;
    cout<<"6. Light cotton socks"<<endl;

}
else{
    cout<<"Hot Weather "<<endl;
    cout<<"1.Lightweight clothing "<<endl;
    cout << "2.Cotton shirts"<<endl;
    cout << "3.Light footwear"<<endl;
}
if(maximum>30){
      cout << "HOT WEATHER EXTRAS"<<endl;
        cout << "1.Sunglasses"<<endl;
        cout << "2.Sunscreen"<<endl;
        cout << "3.Water bottle"<<endl;
}
if(rain>=60){
     cout << "HIGH RAIN PROBABILITY"<<endl;
        cout << "1.Raincoat"<<endl;
        cout << "2.Waterproof footwear"<<endl;
        cout << "3.Waterproof bag cover"<<endl;
}
else if(rain>=30){
     cout << "1.MODERATE RAIN PROBABILITY"<<endl;
        cout << "2.Umbrella or raincoat"<<endl;
}
 cout << "GENERAL ESSENTIALS"<<endl;
    cout << "- Power bank\n";
    cout << "- Personal medicines\n";
    cout << "- Identification documents\n";
    cout << "- Flashlight\n";
    cout << "- Water bottle\n";

}
void viewMyTrips(){
    bool found=false;
    for(int i=0;i<tripCount;i++){
        if(tripUsername[i]==currentUsername){
            int j=findDestinationIndex(tripDestinationID[i]);
            if(j==-1) continue;
            cout << "Trip ID: " << tripID[i]<<endl;
            cout << "Destination: " << destination[j]<<endl;
            cout << "Country: " << country[j]<<endl;
            cout << "Region: " << region[j]<<endl;
            cout << "Date: ";
            printTripDate(i);
            cout << endl;
            cout << "Days: " << tripDuration[i]<<endl;
            cout << "Travellers: " << tripTravellers[i]<<endl;
            cout << "Per Person Budget: PKR " << tripPerPersonBudget[i]<<endl;
            cout << "Group Budget: PKR " << tripGroupBudget[i]<<endl;
            cout << "-----------------------------"<<endl;
            found=true;
        }
    }
    if(found==false){
        cout<<"You have no saved trips"<<endl;
    }
}

void createTrip(){
    if(!tripsLoadedSuccessfully || tripCount>=MAX_TRIPS){
        cout<<"Check trips.txt and the limit of 200 trips."<<endl;
        return;
    }
    currentdate();
    destinationdisplay();
    selectdestination();
    if(!cin) return;
    dateselection();
    if(!cin) return;
    budgetestimation();
    if(!cin) return;
    if(choice==1){
    tripconfirmation();}
    else if(choice==3){
        cout<<"Trip cancelled"<<endl;
    }
}
