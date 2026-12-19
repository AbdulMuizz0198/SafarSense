

void loadDestinations(){
    ifstream file("Destinations.txt");
    if (!file){
        cout << "Error opening Destinations.txt. Run from the TeamVersion folder." << endl;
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