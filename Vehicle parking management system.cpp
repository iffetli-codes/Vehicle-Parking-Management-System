#include <iostream>
#include <string>
#include <fstream>
using namespace std;


// ================= VEHICLE CLASS =================

class Vehicle
{
protected:
    string ownerName;
    string vehicleNumber;
    int slotNumber;
    int parkingHours;

public:

    Vehicle(string owner, string number, int slot, int hours)
    {
        ownerName = owner;
        vehicleNumber = number;
        slotNumber = slot;
        parkingHours = hours;
    }

    string getVehicleNumber()
    {
        return vehicleNumber;
    }

    string getOwnerName()
    {
        return ownerName;
    }

    void setOwnerName(string name)
    {
        ownerName = name;
    }

    void setParkingHours(int hours)
    {
        parkingHours = hours;
    }

    void display()
    {
        cout << "Owner Name: " << ownerName << endl;
        cout << "Vehicle Number: " << vehicleNumber << endl;
        cout << "Slot Number: " << slotNumber << endl;
    }

    virtual int calculateFee() = 0;

    virtual string getType() = 0;

    virtual ~Vehicle()
    {
    }
};


// ================= CAR CLASS =================

class Car : public Vehicle
{
public:

    Car(string owner, string number, int slot, int hours)
        : Vehicle(owner, number, slot, hours)
    {
    }

    int calculateFee()
    {
        return parkingHours * 50;
    }

    string getType()
    {
        return "Car";
    }
};


// ================= BIKE CLASS =================

class Bike : public Vehicle
{
public:

    Bike(string owner, string number, int slot, int hours)
        : Vehicle(owner, number, slot, hours)
    {
    }

    int calculateFee()
    {
        return parkingHours * 20;
    }

    string getType()
    {
        return "Bike";
    }
};


// ================= TRUCK CLASS =================

class Truck : public Vehicle
{
public:

    Truck(string owner, string number, int slot, int hours)
        : Vehicle(owner, number, slot, hours)
    {
    }

    int calculateFee()
    {
        return parkingHours * 100;
    }

    string getType()
    {
        return "Truck";
    }
};


// ================= PARKING SLOT CLASS =================

class ParkingSlot
{
private:

    int slotNumber;
    bool isOccupied;

public:

    ParkingSlot()
    {
        slotNumber = 0;
        isOccupied = false;
    }

    void setSlotNumber(int number)
    {
        slotNumber = number;
    }

    int getSlotNumber()
    {
        return slotNumber;
    }

    bool checkAvailability()
    {
        return !isOccupied;
    }

    void occupySlot()
    {
        isOccupied = true;
    }

    void freeSlot()
    {
        isOccupied = false;
    }
};


// ================= PARKING SYSTEM CLASS =================

class ParkingSystem
{
private:

    ParkingSlot slots[10];

    Vehicle* vehicles[10];

    int totalVehicles;


public:

    // Constructor

    ParkingSystem()
    {
        totalVehicles = 0;

        for (int i = 0; i < 10; i++)
        {
            slots[i].setSlotNumber(i + 1);
            vehicles[i] = NULL;
        }

        loadRecords();
    }


    // Destructor

    ~ParkingSystem()
    {
        for (int i = 0; i < 10; i++)
        {
            delete vehicles[i];
        }
    }


    // SAVE ACTIVE VEHICLES

    void saveRecords()
    {
        ofstream file("vehicles.txt");

        for (int i = 0; i < 10; i++)
        {
            if (vehicles[i] != NULL)
            {
                file << vehicles[i]->getType() << endl;
                file << vehicles[i]->getOwnerName() << endl;
                file << vehicles[i]->getVehicleNumber() << endl;
                file << i + 1 << endl;
            }
        }

        file.close();
    }


    // LOAD ACTIVE VEHICLES

    void loadRecords()
    {
        ifstream file("vehicles.txt");

        string type, owner, number;
        int slot;

        while (getline(file, type))
        {
            if (!getline(file, owner))
                break;

            if (!getline(file, number))
                break;

            if (!(file >> slot))
                break;

            file.ignore(1000, '\n');

            if (slot < 1 || slot > 10)
                continue;

            int i = slot - 1;

            if (vehicles[i] != NULL)
                continue;

            if (type == "Car")
                vehicles[i] = new Car(owner, number, slot, 0);

            else if (type == "Bike")
                vehicles[i] = new Bike(owner, number, slot, 0);

            else if (type == "Truck")
                vehicles[i] = new Truck(owner, number, slot, 0);

            else
                continue;

            slots[i].occupySlot();
            totalVehicles++;
        }

        file.close();
    }


    // VEHICLE ENTRY

    void vehicleEntry()
    {
        if (totalVehicles == 10)
        {
            cout << "\nParking is Full!\n";
            return;
        }

        int choice;
        string owner, number;

        cout << "\n1. Car";
        cout << "\n2. Bike";
        cout << "\n3. Truck";

        cout << "\nSelect Vehicle Type: ";
        cin >> choice;

        if (choice < 1 || choice > 3)
        {
            cout << "Invalid Choice!\n";
            return;
        }

        cin.ignore(1000, '\n');

        cout << "Enter Owner Name: ";
        getline(cin, owner);

        cout << "Enter Vehicle Number: ";
        getline(cin, number);

        // Check duplicate vehicle

        for (int i = 0; i < 10; i++)
        {
            if (vehicles[i] != NULL &&
                vehicles[i]->getVehicleNumber() == number)
            {
                cout << "Vehicle Already Parked!\n";
                return;
            }
        }

        int slotIndex = -1;

        for (int i = 0; i < 10; i++)
        {
            if (slots[i].checkAvailability())
            {
                slotIndex = i;
                break;
            }
        }

        if (slotIndex == -1)
        {
            cout << "No Slot Available!\n";
            return;
        }

        if (choice == 1)
            vehicles[slotIndex] =
                new Car(owner, number, slotIndex + 1, 0);

        else if (choice == 2)
            vehicles[slotIndex] =
                new Bike(owner, number, slotIndex + 1, 0);

        else
            vehicles[slotIndex] =
                new Truck(owner, number, slotIndex + 1, 0);


        slots[slotIndex].occupySlot();

        totalVehicles++;

        saveRecords();

        cout << "\nVehicle Successfully Parked!";
        cout << "\nAssigned Slot: " << slotIndex + 1 << endl;
    }


    // AVAILABLE SLOTS

    void showAvailableSlots()
    {
        cout << "\n========== AVAILABLE SLOTS ==========\n";

        for (int i = 0; i < 10; i++)
        {
            if (slots[i].checkAvailability())
                cout << "Slot " << i + 1 << " Available\n";
        }

        cout << "=====================================\n";
    }


    // VEHICLE EXIT

    void vehicleExit()
    {
        string number;
        int hours;

        cin.ignore(1000, '\n');

        cout << "\nEnter Vehicle Number: ";
        getline(cin, number);

        for (int i = 0; i < 10; i++)
        {
            if (vehicles[i] != NULL &&
                vehicles[i]->getVehicleNumber() == number)
            {
                cout << "Enter Parking Hours: ";
                cin >> hours;

                if (hours <= 0)
                {
                    cout << "Invalid Parking Hours!\n";
                    return;
                }

                vehicles[i]->setParkingHours(hours);

                int fee = vehicles[i]->calculateFee();

                // Receipt

                cout << "\n========== PARKING RECEIPT ==========\n";

                vehicles[i]->display();

                cout << "Parking Hours: " << hours << endl;
                cout << "Total Payment: Rs. " << fee << endl;

                cout << "=====================================\n";

                cout << "Payment Received Successfully!\n";


                // Save History

                ofstream history("history.txt", ios::app);

                history << "Owner: "
                        << vehicles[i]->getOwnerName()
                        << " | Vehicle: "
                        << vehicles[i]->getVehicleNumber()
                        << " | Slot: "
                        << i + 1
                        << " | Hours: "
                        << hours
                        << " | Fee: Rs. "
                        << fee << endl;

                history.close();


                // Save Revenue

                ofstream revenue("revenue.txt", ios::app);

                revenue << fee << endl;

                revenue.close();


                delete vehicles[i];

                vehicles[i] = NULL;

                slots[i].freeSlot();

                totalVehicles--;

                saveRecords();

                cout << "Vehicle Exited Successfully!\n";

                return;
            }
        }

        cout << "Vehicle Not Found!\n";
    }


    // SEARCH BY VEHICLE NUMBER

    void searchVehicle(string number)
    {
        for (int i = 0; i < 10; i++)
        {
            if (vehicles[i] != NULL &&
                vehicles[i]->getVehicleNumber() == number)
            {
                cout << "\nVehicle Found!\n";

                vehicles[i]->display();

                return;
            }
        }

        cout << "\nVehicle Not Found!\n";
    }


    // SEARCH BY SLOT NUMBER

    void searchVehicle(int slot)
    {
        if (slot < 1 || slot > 10)
        {
            cout << "Invalid Slot Number!\n";
            return;
        }

        if (vehicles[slot - 1] != NULL)
        {
            cout << "\nVehicle Found!\n";

            vehicles[slot - 1]->display();
        }
        else
        {
            cout << "\nSlot is Empty!\n";
        }
    }


    // UPDATE OWNER NAME

    void updateOwner()
    {
        string number, newName;

        cin.ignore(1000, '\n');

        cout << "\nEnter Vehicle Number: ";
        getline(cin, number);

        for (int i = 0; i < 10; i++)
        {
            if (vehicles[i] != NULL &&
                vehicles[i]->getVehicleNumber() == number)
            {
                cout << "Enter New Owner Name: ";
                getline(cin, newName);

                vehicles[i]->setOwnerName(newName);

                saveRecords();

                cout << "Owner Name Updated Successfully!\n";

                return;
            }
        }

        cout << "Vehicle Not Found!\n";
    }


    // DELETE VEHICLE

    void deleteVehicle()
    {
        string number;

        cin.ignore(1000, '\n');

        cout << "\nEnter Vehicle Number: ";
        getline(cin, number);

        for (int i = 0; i < 10; i++)
        {
            if (vehicles[i] != NULL &&
                vehicles[i]->getVehicleNumber() == number)
            {
                delete vehicles[i];

                vehicles[i] = NULL;

                slots[i].freeSlot();

                totalVehicles--;

                saveRecords();

                cout << "Vehicle Record Deleted Successfully!\n";

                return;
            }
        }

        cout << "Vehicle Not Found!\n";
    }


    // PARKING HISTORY

    void showHistory()
    {
        ifstream file("history.txt");

        string record;

        cout << "\n========== PARKING HISTORY ==========\n";

        if (!file)
        {
            cout << "No History Available!\n";
            return;
        }

        while (getline(file, record))
        {
            cout << record << endl;
        }

        file.close();
    }


    // REVENUE REPORT

    void revenueReport()
    {
        ifstream file("revenue.txt");

        int fee;
        int totalRevenue = 0;

        while (file >> fee)
        {
            totalRevenue += fee;
        }

        file.close();

        cout << "\n========== REVENUE REPORT ==========\n";

        cout << "Total Revenue: Rs. "
             << totalRevenue << endl;

        cout << "====================================\n";
    }


    // VIEW PARKED VEHICLES

    void showParkedVehicles()
    {
        cout << "\n========== PARKED VEHICLES ==========\n";

        bool found = false;

        for (int i = 0; i < 10; i++)
        {
            if (vehicles[i] != NULL)
            {
                vehicles[i]->display();

                cout << "Vehicle Type: "
                     << vehicles[i]->getType() << endl;

                cout << "-------------------------\n";

                found = true;
            }
        }

        if (!found)
            cout << "No Vehicles Currently Parked!\n";
    }


    // MAIN MENU

    void run()
    {
        int choice;

        do
        {
            cout << "\n\n====================================";
            cout << "\n     VEHICLE PARKING MANAGEMENT";
            cout << "\n====================================";

            cout << "\n1. Vehicle Entry";
            cout << "\n2. Vehicle Exit";
            cout << "\n3. View Parked Vehicles";
            cout << "\n4. View Available Slots";
            cout << "\n5. Search by Vehicle Number";
            cout << "\n6. Search by Slot Number";
            cout << "\n7. Update Owner Name";
            cout << "\n8. Delete Vehicle";
            cout << "\n9. Parking History";
            cout << "\n10. Revenue Report";
            cout << "\n0. Save and Exit";

            cout << "\n\nEnter Your Choice: ";

            if (!(cin >> choice))
            {
                cin.clear();
                cin.ignore(1000, '\n');

                cout << "Invalid Input!\n";

                continue;
            }

            switch (choice)
            {
                case 1:
                    vehicleEntry();
                    break;

                case 2:
                    vehicleExit();
                    break;

                case 3:
                    showParkedVehicles();
                    break;

                case 4:
                    showAvailableSlots();
                    break;

                case 5:
                {
                    string number;

                    cin.ignore(1000, '\n');

                    cout << "Enter Vehicle Number: ";
                    getline(cin, number);

                    searchVehicle(number);

                    break;
                }

                case 6:
                {
                    int slot;

                    cout << "Enter Slot Number: ";
                    cin >> slot;

                    searchVehicle(slot);

                    break;
                }

                case 7:
                    updateOwner();
                    break;

                case 8:
                    deleteVehicle();
                    break;

                case 9:
                    showHistory();
                    break;

                case 10:
                    revenueReport();
                    break;

                case 0:
                    saveRecords();

                    cout << "\nRecords Saved Successfully!";
                    cout << "\nThank You For Using Our System!\n";

                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 0);
    }

};


// ================= MAIN FUNCTION =================

int main()
{
    ParkingSystem p;

    p.run();

    return 0;
}
