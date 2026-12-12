#include <iostream>
#include <string>
#include<fstream>
#include<ctime>
using namespace std;
const int MAX_DESTINATIONS = 100;

int destination_id[MAX_DESTINATIONS];
string destination[MAX_DESTINATIONS];
int destcount = 0;
string country[MAX_DESTINATIONS];
string region[MAX_DESTINATIONS];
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
void load_destinations(){
    ifstream file("sangatontop.txt");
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
    cout<<"=================================================="<<endl;
    cout<<"        CREATE YOUR TRIP PLAN          "<<endl;
    cout<<"=================================================="<<endl;
    for(int i=0;i<destcount;i++){
        cout<<destination_id[i]<<". "<<destination[i]<<" - "<<country[i]<<" - "<<region[i]<<endl;
    }
}
void selectdestination(){
    
     int entered_id;
    int found=-1;
    while(found==-1){
        cout<<"Enter the destination ID: ";
        cin>>entered_id;
        for(int i=0;i<destcount;i++){
            if(destination_id[i]==entered_id){
                found=i;
                break;
            }
        }
        if(found==-1){
            cout<<"Destination not found. Please enter a valid ID."<<endl;
        }
       
    }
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
   int months[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(isleapyear(y)){
        months[1]=29;
    }
    int m=0;
    while(days>=months[m]){
        days=days-months[m];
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
    cin>>year;
    cout<<"Enter the month of your trip: ";
    cin>>month;
    cout<<"Enter the date of your trip: ";
    cin>>date;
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
 cout<<"=================================================="<<endl;
    cout<<"Enter the number of days for your trip: ";
    cin>>days;
    cout<<"Enter the number of travellers for your trip: ";
    cin>>travellers;
    cout<<"Your trip is scheduled for "<<days<<" days with "<<travellers<<" travellers."<<endl;
    cout<<"Trip Date: "<<date<<"/"<<month<<"/"<<year<<endl;
   cout<<"=================================================="<<endl;
    cout<<"              TRIP DETAILS             "<<endl;
   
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
}
int main(){
    currentdate();
    load_destinations();
    destinationdisplay();
    selectdestination();
    dateselection();
   
    return 0;
}