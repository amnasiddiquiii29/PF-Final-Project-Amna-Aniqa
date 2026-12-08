//this is the third component including arrays

#include <iostream>
#include <string>
#include<iomanip>
using namespace std;

const int maxTravellers = 10;
const int maxDuration = 30;
const int totaldestinations = 4;
const int totalactivities = 5;


// displays the menu for user
void displayMenu()
{
	cout << "Choose an option" << endl;
	cout << "1. Plan a trip" << endl;
	cout << "2.View available destinations" << endl;
	cout << "3.Look up activity costs" << endl;
	cout << "4.exit" << endl;
}


// shows list of available destinations with prices
void viewDestination(const string destinationNames[], const int accomodationRate[], const int transportRate[], const int foodRate[])
{
	cout << "No.\tDestination\tAccomodation\tTransport\tFood" << endl;
	for (int i = 0;i < totaldestinations;i++)
	{
		cout << i + 1 << "\t" << destinationNames[i] << "\t\t" << accomodationRate[i] << "\t\t" << transportRate[i] << "\t\t" << foodRate[i] << endl;
	}
}
//(for lookup activity)
int linearsearch(const string arr[], int size, string key)
{
	for (int i = 0;i < size;i++)
	{
		if (arr[i] == key)
			return i;
	}
	return -1;
}
//shows avaialable activities and lets the user choose
void lookupactivityCost(const string destinationNames[], const string activityNames[], const int activityCost[][totalactivities])
{
	string destination, activity;
	cout << "Enter destination(Murree, Hunza, Swat, Naran): ";
	cin >> destination;
	cout << "Enter activity(Sightseeing, Hiking, Boating, Museum, Adventure): ";
	cin >> activity;
	int desindex = linearsearch(destinationNames, totaldestinations, destination);
	int actindex = linearsearch(activityNames, totalactivities, activity);
	if (desindex != -1 && actindex != -1)
		cout << activity << " in " << destination << " PKR " << activityCost[desindex][actindex] << " per person" << endl;
	else
	{
		if (desindex == -1)
			cout << "Destination not found" << endl;
		if (actindex == -1)
			cout << "Activity not found" << endl;
	}
}

// takes input (trip details) from user and validates input
void planTrip(int& travellers, int& duration, int& destination)
{
	cout << " Enter Destination:\t (1=Murree, 2=Hunza, 3=Swat, 4=Naran)" << endl;
	cin >> destination;
	while (destination<1 || destination>totaldestinations)
	{
		cout << "Invalid destination please enter again" << endl;
		cin >> destination;
	}

	cout << "Enter no. of travellers (1-10)" << endl;
	cin >> travellers;
	while (travellers < 1 || travellers > maxTravellers)
	{
		cout << "Invalid no. please enter again" << endl;
		cin >> travellers;
	}

	cout << "enter duration in days" << endl;
	cin >> duration;
	while (duration < 1 || duration > maxDuration)
	{
		cout << "Invalid input please enter again";
		cin >> duration;
	}
}

// calculate the costs
//transport rate is the array whereas transport is the variable storing the result 
void calculateCost(int travellers, int duration, int destination, const int accomodationeRate[], const int transportRate[], const int foodRae[],
	 double& accomodation,  double& transport, double& food, double& total)
{
	int i = destination - 1;
	double rooms = (travellers + 1) / 2;
	double nights = (duration > 1) ? (duration - 1) : 0;
	accomodation = rooms * nights * accomodationeRate[i];
	transport = travellers * transportRate[i];
	food = travellers * duration * foodRae[i];
	total = accomodation + transport + food;
}

// ask user to enter activities and calculate activity cost
void selectActivities(double& cost, int travellers, int destination,
	const string activityNames[], const int activityCost[][totalactivities], bool selected[])
{
	int d = destination - 1;      //  so it doesnt start from zero like the array
	cost = 0;
//this loop resets the selected activity
	for (int j = 0; j < totalactivities; j++)
		{
		selected[j] = false;     
		}
	cout << "Activity prices" << endl;
	//this loop shows the activity menu
	for (int j = 0; j < totalactivities; j++)
		cout << j + 1 << ". " << activityNames[j] << " (" << activityCost[d][j] << ")" << endl;
	int choice = -1;
	while (choice != 0)
	{
		cout << "Select no. of activities (1-5), or 0 for none/to exit): " << endl;
		cin >> choice;

		if (choice >= 1 && choice <= totalactivities)
		{
			if (selected[choice - 1])
				cout << "Already added" << endl;
			else
			{
				selected[choice - 1] = true;
				cost = cost + activityCost[d][choice - 1];
				cout << "Added" << endl;
			}
		}
		else if (choice != 0)
			cout << "Invalid choice" << endl;
	}

	cost = cost * travellers;     // prices are per person
}

// checks whether the total is within the budget or not
void checkBudget(double total, double cost, double& totalBill)
{
	double budget = 0;
	totalBill = total + cost;

	cout << "Enter your budget: " << endl;
	cin >> budget;
	while (budget <= 0)
	{
		cout << "Invalid budget. Please enter a value greater than 0 ";
		cin >> budget;
	}

	if (budget >= totalBill)
		cout << "WITHIN BUDGET - remaining PKR " << budget - totalBill << endl;
	else
		cout << "OVER BUDGET - exceeded by PKR " << totalBill - budget << endl;
}

// displays the output
void displayresult(double accomodation, double transport, double food, double activitiesCost, double totalBill)
{
	cout << "accomodation cost=" << accomodation << endl;
	cout << "transport cost=" << transport << endl;
	cout << "food cost=" << food << endl;
	cout << "activities cost=" << activitiesCost << endl;
	cout << "total cost=" << totalBill << endl;
}

int main()
{
	cout << fixed << setprecision(0);
	string destinationNames[totaldestinations] = { "Murree","Hunza","Swat","Naran" };
	int accomodationRate[totaldestinations] = { 9000,12000,8000,10000 };
	int transportRate[totaldestinations] = { 4000,15000,6000,8000 };
	int foodRate[totaldestinations] = { 3000,3000,2000,2500 };
	string activityNames[totalactivities] = { "Sightseeing","Hiking","Boating","Museum","Adventure" };
	int activityCost[totaldestinations][totalactivities] = 
	{
	{500,1000,800,300,1500},
	{ 700,1200,1500,400,2000 },
	{400,900,1000,350,1800},
	{600,1500,1200,300,2200}
	};
	bool selected[totalactivities] = { false };
	int choice = 0;
	while (choice != 4) //choice 4 will exit the program
	{
		displayMenu();
		cin >> choice;

		if (choice == 1) //plan trip
		{
			int travellers = 0, duration = 0, destination = 0; //input from user
			double accomodation = 0, transport = 0, food = 0, total = 0, cost = 0, totalBill = 0; //variables to store the results

			planTrip(travellers, duration, destination);
			calculateCost(travellers, duration, destination, accomodationRate, transportRate, foodRate,
				 accomodation,  transport, food, total);
			cout << "Accommodation: " << accomodation << endl;
			cout << "Food: " << food << endl;
			cout << "Transport: " << transport << endl;
			cout << "Total: " << total << endl;
			selectActivities(cost, travellers, destination, activityNames, activityCost, selected);
			checkBudget(total, cost, totalBill);
			displayresult(accomodation, transport, food, cost, totalBill);
		}
		else if (choice == 2)
			viewDestination(destinationNames, accomodationRate, transportRate, foodRate);
		else if (choice == 3)
			lookupactivityCost(destinationNames, activityNames, activityCost);
		else if (choice != 4)
			cout << "Invalid choice" << endl;
	}

	cout << " Thank you for using the trip planner." << endl;
	return 0;
}


