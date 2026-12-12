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
