#include <iostream>
#include <string>
#include<fstream>
using namespace std;
const int MAX_DESTINATIONS = 100;
int destination_id[MAX_DESTINATIONS];
string destination[MAX_DESTINATIONS];
int destcount = 0;
string country[MAX_DESTINATIONS];
string region[MAX_DESTINATIONS];
  
 
int temperature;
 int choice;
int date;
int month;
int year;
int current_year = 2026;
int current_month = 12;
int current_date = 31;
string selected_destination;
string selected_country;
string selected_region;
int days,travellers;
long group_budget;
int per_person_budget;
void load_destinations(){
    ifstream file("Destinations.txt");
    if (!file){
        cout << "Error opening file." << endl;
        return;
    }
    string idText;
    while(destcount<MAX_DESTINATIONS && getline(file, idText,'|') && getline(file, destination[destcount],'|')&& getline(file, country[destcount],'|') && getline(file, region[destcount])){
        destination_id[destcount] = stoi(idText);
        destcount++;
    }
    file.close();
}
void destinationdisplay(){
    int entered_id;
    int found=-1;
    while(found==-1){
        cout<<"Enter the destination ID to view the details: ";
        cin>>entered_id;
        for(int i=0;i<destcount;i++){
            if(destination_id[i]==entered_id){
                cout<<"Destination: "<<destination[i]<<endl;
                cout<<"Country: "<<country[i]<<endl;
                cout<<"Region: "<<region[i]<<endl;
                found=1;
                break;
            }
        }
        if(found==-1){
            cout<<"Destination not found. Please enter a valid ID."<<endl;
        }
    }
}

void selectdestination(){
    
    int destination_id;
    cout<<"Enter the destination ID:";
    cin>>destination_id;
    cout<<endl;
    if(destination_id>=1 &&  destination_id<=destcount){
       
         selected_destination=destination[destination_id-1];
         selected_country=country[destination_id-1];
         selected_region=region[destination_id-1];
        cout<<"You have selected: "<<selected_destination<<endl;
        cout<<"Country: "<<selected_country<<endl;
        cout<<"Region: "<<selected_region<<endl;
    }
    else{
        cout<<"Invalid destination ID. Please select a valid ID."<<endl;
    }
    cout<<"=================================================="<<endl;
    cout<<"              TRIP DETAILS             "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Enter the date of your trip: ";
    cin>>date;
    cout<<endl;
    cout<<"Enter the month of your trip: ";
    cin>>month;
    cout<<endl;
    cout<<"Enter the year of your trip: ";
    cin>>year;
    cout<<endl;
}
void dateselection(){
    do{
    if(year<current_year){
        cout<<"Invalid year. Please select a valid year."<<endl;
        cout<<"Enter the year of your trip: ";
        cin>>year;
    }
    else if(year==current_year && month<current_month){
        cout<<"Invalid month. Please select a valid month."<<endl;
        cout<<"Enter the month of your trip: ";
        cin>>month;
    }
    else if(year==current_year && month==current_month && date<current_date){
        cout<<"Invalid date. Please select a valid date."<<endl;
        cout<<"Enter the date of your trip: ";
        cin>>date;
    }
    
        
    
}while(year<current_year || (year==current_year && month<current_month) || (year==current_year && month==current_month && date<current_date));
  cout<<"Your trip is scheduled for: "<<date<<"/"<<month<<"/"<<year<<endl;
   cout<<"=================================================="<<endl;
    cout<<"              TRIP DETAILS             "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Enter the number of days for your trip: ";
    cin>>days;
    cout<<"Enter the number of travellers for your trip: ";
    cin>>travellers;
    cout<<"Your trip is scheduled for "<<days<<" days with "<<travellers<<" travellers."<<endl;
    
}
void budgetestimation(){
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
    cin>>choice;
}
void tripconfirmation(){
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
    cout<<"Weather Information are available for your selected destination. Please check the weather forecast before your trip."<<endl;
    cout<<"1. Check Weather Forecast"<<endl;
    cout<<"2. Packing advice"<<endl;
    cout<<"3. Route Information"<<endl;
    cout<<"4. Return to Main Menu"<<endl;
    cout<<"Enter your choice: ";
    cin>>choice;
}
void packingadvice(){
    cout<<"=================================================="<<endl;
    cout<<"                 PACKING ADVICE          "<<endl;
    cout<<"=================================================="<<endl;
    cout<<"Enter the expected temperature for your trip destination: ";
    cin>>temperature;
    if(temperature<0){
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
    else if(temperature>=0 && temperature<=20){
        cout<<"CLOTHING RECOMMENDATIONS FOR COOL WEATHER:"<<endl;
        cout<<"1. Warm jacket"<<endl;
        cout<<"2. Sweaters or hoodies"<<endl;
        cout<<"3. Long-sleeve shirts"<<endl;
        cout<<"4. Jeans or pants"<<endl;
        cout<<"5. "<<endl;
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
        
else if(temperature>20){
    cout<<"1. T-shirts"<<endl;
    cout<<"2. Shorts or skirts"<<endl;
    cout<<"3. Sandals or flip-flops"<<endl;
    cout<<"4. Sunglasses"<<endl;
    cout<<"5. Sunscreen"<<endl;
    cout<<"6. Light cotton socks"<<endl;


     

}
}
int main(){
    load_destinations();
    destinationdisplay();
    selectdestination();
    dateselection();
    budgetestimation();
    tripconfirmation();
    packingadvice();
    return 0;
}