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
#include <iostream>
#include <string>
#include <fstream>
#include <cctype>
#include <iomanip>
using namespace std;


//WEATHER MODULE

//Global Variables

const int MAX_DESTINATIONS = 100;
int destinationID[MAX_DESTINATIONS];
string destination[MAX_DESTINATIONS];
float minTemp[MAX_DESTINATIONS];
float maxTemp[MAX_DESTINATIONS];
float rainProb[MAX_DESTINATIONS];
int counter = 0;

// Temporary trip data
const int MAX_TRIPS = 200;

string tripID[MAX_TRIPS] = {
    "TRP001", "TRP002", "TRP003", "TRP004"
};

string tripUsername[MAX_TRIPS] = {
    "Ali", "Ali", "Ahmed", "Ali"
};

int tripDestinationID[MAX_TRIPS] = {
    37, 46, 19, 56
};

int tripCount = 4;

string currentUsername = "Ali";


string convertToLower(string name){
    for (int i=0 ; i < name.length() ; i++ ){
        name[i] = tolower(static_cast<unsigned char>(name[i]));
    }
    return name;
}

//Function to show weather for saved trips
void weatherForSavedTrip(){
    string searchTripID;
    int searchDestinationID = -1;
    bool found = false , hasTrips = false;
    cout << "Trip ID" << "\t\t" << "Destination ID" << "\n";
    for(int i = 0 ; i < tripCount ; i++){
        if(tripUsername[i] == currentUsername){
            cout << tripID[i] << "\t\t" << tripDestinationID[i] << "\n"; 
            hasTrips = true;
        }
    }
    if(hasTrips == false){
    cout << "You have no saved trips\n";
    return;
}
    cout << "\nEnter trip ID: ";cin >> searchTripID;
    for(int i=0 ; i < tripCount ; i++){
        if(tripID[i] != searchTripID || tripUsername[i] != currentUsername)
        continue;
        searchDestinationID = tripDestinationID[i];
        break;
    }
    if(searchDestinationID == -1){
        cout << "Trip not found\n";return;
    }
    for(int i = 0 ; i < counter ; i++){
         if(searchDestinationID == destinationID[i]){
            cout << "\nDestination ID: " << destinationID[i];
            cout << "\nDestination name: " << destination[i];
            cout << "\nMinimum Temperature: " << minTemp[i];
            cout << "\nMaximum Temperature: " << maxTemp[i];
            cout << "\nRain Probability: " << rainProb[i]  << "%" << endl;

            found = true;
            break;
        }
    }
    if(found == false){
        cout << "Weather Information Not Available\n";
        return;
    }
}

//Function to search weather by destination name
void searchWeatherByDestinations(){
    string searchName;
    bool found = false;
    cout << "Enter destination name for search: ";
    getline(cin >> ws , searchName);

    for(int i = 0 ; i < counter ; i++){
        if(convertToLower(searchName) == convertToLower(destination[i])){
            cout << "Destination ID: " << destinationID[i];
            cout << "\nDestination name: " << destination[i];
            cout << "\nMinimum Temperature: " << minTemp[i];
            cout << "\nMaximum Temperature: " << maxTemp[i];
            cout << "\nRain Probability: " << rainProb[i] << "%" << endl;

            found = true;
            break;
        }
    }
    if(found == false)
        cout << "Destination Not Found\n";

        return;
}


//Function to view weather of all destinations
void viewAllWeather(){
    cout << left << setw(10) << "ID" 
    << setw(20) << "DESTINATION " 
    << setw(15) << "MIN TEMP"
    << setw(15) << "MAX TEMP" 
    << setw(10) << "RAIN" << "\n";
    
    cout << string(70 , '-') << endl;

    for(int i = 0; i<counter; i++){
        cout << left << setw(10) << destinationID[i] 
                    << setw(20) << destination[i] 
                    << setw(15) << minTemp[i]
                    << setw(15) << maxTemp[i] 
                    << setw(10) << rainProb[i] << "\n";

    }
    cout << string(70, '-') << endl;

    /*int choice;
    cout << "1. View Weather Details of a Destination\n2. Search Weather by Destination\n3. Return to Weather Menu\n\nEnter your choice:";
    cin >> choice;
    switch(choice){
        case 1: 
        
    }*/
    return;
}

void weatherMenu(){
    int choice;
    while(true){
    cout << "------------------------------------------\n";
    cout << "             WEATHER INFORMATION             \n";
    cout << "------------------------------------------\n\n";

    cout << "1. View Weather of All Destinations\n"
        <<  "2. Search Weather by Destination\n"
        <<  "3. View Weather for My Saved Trip\n"
        <<  "4. Return to Main Menu\n"
        <<  "\nEnter your choice: ";
    cin >> choice;

if(cin.fail()){
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Invalid Input\n";
    continue;
}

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
        default: 
        cout << "Invalid Input\n";
        break;
    }


}
    return;
}

void loadWeatherData(){
        string  id, name, min, max, rain;
    ifstream MyFile("weather.txt");

    if (!MyFile.is_open()){
        cout << "File Not Found";
        return ;

    }
        counter = 0;

    while(counter < MAX_DESTINATIONS && getline(MyFile,id,'|')){
        getline(MyFile,name,'|');
        getline(MyFile,min,'|');
        getline(MyFile,max,'|');
        getline(MyFile,rain);
        
        destinationID[counter] = stoi(id);
        destination[counter] = name.substr(1,name.length()-2);
        minTemp[counter] = stof(min);
        maxTemp[counter] = stof(max);
        rainProb[counter] = stof(rain);

        counter++;
        
    
    }
    MyFile.close();
    return;
}


//DELETE TRIP MODULE


void deleteTrip(){
    int deleteIndex = -1 , searchDestinationID = -1;
    string searchTripID;
   
    bool found = false , hasTrips = false;
    cout << "Trip ID" << "\t\t" << "Destination ID" << "\n";
    for(int i = 0 ; i < tripCount ; i++){
        if(tripUsername[i] == currentUsername){
            cout << tripID[i] << "\t\t" << tripDestinationID[i] << "\n"; 
            hasTrips = true;
        }
    }
    if(hasTrips == false){
    cout << "You have no saved trips\n";
    return;
}
    cout << "\nEnter trip ID: ";cin >> searchTripID;
    for(int i=0 ; i < tripCount ; i++){
        if(tripID[i] != searchTripID || tripUsername[i] != currentUsername)
        continue;
        deleteIndex = i;
        break;
    }
    if(deleteIndex == -1){
        cout << "Trip not found\n";return;
    }
    int choice;

    while(true){
    cout << "Are you sure you want to delete this trip?\n"
        <<  "1. Yes\n2. No\n\nEnter your choice: ";
    cin >> choice;

    
    if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid Input\n";
        continue;
    }

    
        switch(choice){
            case 1:
                for(int i = deleteIndex; i < tripCount - 1; i++){
                    tripID[i] = tripID[i+1];
                    tripUsername[i] = tripUsername[i+1];
                    tripDestinationID[i] = tripDestinationID[i+1];
                }

                tripCount--;
                cout << "Trip deleted successfully\n";
                return;
            case 2: 
                cout << "Deletion cancelled\n";
                return;
            default: 
                cout << "Invalid Input\n\n";
                break;
        }
    }
    return;
}
    
int main(){
    loadWeatherData();
    weatherMenu();
    return 0;
}
void weatherMenu(){
    int choice;
    cout << "------------------------------------------\n";
    cout << "             WEATHER INFORMATION             \n";
    cout << "------------------------------------------\n\n";

    cout << "1. View Weather of All Destinations\n2. Search Weather by Destination\n3. View Weather for My Saved Trip\n4. Return to Main Menu\n\nEnter your choice: "; cin >> choice;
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
        default: 
        cout << "Invalid Input\n";
        weatherMenu();
    }
}

void loadWeatherData(){
        string  id, name, min, max, rain;
    ifstream MyFile("weather.txt");

    if (!MyFile.is_open()){
        cout << "File Not Found";
        return ;

    }
        counter = 0;

    while(counter < MAX_DESTINATIONS && getline(MyFile,id,'|')){
        getline(MyFile,name,'|');
        getline(MyFile,min,'|');
        getline(MyFile,max,'|');
        getline(MyFile,rain);
        
        destinationID[counter] = stoi(id);
        destination[counter] = name.substr(1,name.length()-2);
        minTemp[counter] = stof(min);
        maxTemp[counter] = stof(max);
        rainProb[counter] = stof(rain);

        counter++;
        
    
    }
    MyFile.close();
    return;
}

    
int main(){
    loadWeatherData();
    weatherMenu();
    return 0;
}