# SafarSense

**Smart Travel Planning and Destination Discovery System**

We built SafarSense for our CS-101 semester project at GIKI. It's a C++ console program that helps travellers explore places in Pakistan, estimate trip costs and decide what to pack.

The three modules share one C++ source file, [test.cpp](test.cpp). The example below uses the included sample data.

## What the demo does

Travellers can sign up, log in and plan a trip.

- Browse destinations or search by name to see the best season to visit and suggested clothing.
- Choose a destination, start date, trip length and number of travellers.
- Review the cost per person and for the whole group, then change the details, confirm or cancel.
- View saved trips and delete their own trips.
- Check the weather for a destination or saved trip and get packing advice.

The admin can add destinations, enter details and generate sample weather for places that have no weather record. The program reads weather from a local file. It doesn't give a live forecast for the travel date.

## A three-day trip to Shogran

In our demo, two travellers chose Shogran for 3 February 2027. We used the same rates for every destination.

| Expense | Rate per person | Cost for 3 days |
| --- | ---: | ---: |
| Accommodation | PKR 2,500 per day | PKR 7,500 |
| Food | PKR 1,200 per day | PKR 3,600 |
| Transport | PKR 3,000 per trip | PKR 3,000 |
| **Total per person** | | **PKR 14,100** |

The total for two people was **PKR 28,200**. The [sample weather for Shogran](screenshots/shogran-weather.png) showed temperatures from -2°C to 8°C and a 65% chance of rain, so the program suggested a winter jacket, a raincoat and waterproof footwear.

| Trip budget | Packing advice |
| --- | --- |
| ![Three-day budget for two travellers in Shogran](screenshots/shogran-budget.png) | ![Clothing and footwear for cold, rainy weather](screenshots/shogran-packing.png) |

## Project files

Keep the text files in the same folder as the program.

| File | What it contains |
| --- | --- |
| [test.cpp](test.cpp) | The C++ code shared by all three team members |
| `Destinations.txt` | Destination IDs, names, countries and regions |
| `DestinationDetails.txt` | Descriptions, best seasons, typical temperatures and clothing suggestions |
| `WeatherInfo.txt` | Destination ID, minimum temperature, maximum temperature and rain probability |
| `trips.txt` | Saved trips with the username, destination ID, date, duration, group size and costs |
| `UserInfo.txt` | Usernames and passwords stored in plain text |

SafarSense creates `UserInfo.txt` and `trips.txt` locally on first run. Both are ignored by Git. Use a made-up password for this classroom demo. Passwords are visible while typing and stored in plain text. Keep the files private and run one copy of the program at a time.

Admin login is disabled by default. To try the admin menu, set `$env:SAFARSENSE_ADMIN_PASSWORD` in PowerShell before launching the program, then log in as `Muizz` with that value. For example, use `$env:SAFARSENSE_ADMIN_PASSWORD = Read-Host "Demo admin password"` in the same terminal. This setting only controls the local demo menu.

## How to build and run

Open PowerShell in the project folder. You'll need a C++11 compiler such as g++ from MinGW. To check the source for errors without creating an executable, run

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic -fsyntax-only test.cpp
```

Once the check passes, build and run the program from the same folder so it can find the text files.

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic test.cpp -o SafarSense.exe
.\SafarSense.exe
```

## C++ concepts we used

- Loops and `switch` statements handle menu choices.
- Parallel arrays store destination and weather records. We match them by destination ID.
- A two-dimensional array stores the days in each month for regular and leap years.
- File streams read and save records. We use `stringstream` to check numeric input.
- Functions use pointers and references to return input through parameters. `AddDestinations()` calls itself when the admin wants to add another place.

## Our team

| Team member | Main responsibilities |
| --- | --- |
| Abdul Muizz | Accounts, menus, destination management and administration |
| Shaheryar Ikram | Trip planning, budget estimates, saved trips and packing advice |
| Abrar Akbar | Weather lookup and trip deletion |

We write our code in VS Code and share it through Git and GitHub. Each team member reviews and commits their own changes to `test.cpp`.

## Future improvements

We'd like to let travellers set their own daily budget and adjust transport costs based on the destination.
