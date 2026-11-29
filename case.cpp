#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

// Class 1: Resident
class Resident {
private:
    int residentId;
    string name;
    string apartmentNumber;

    static int totalResidents;

public:
    // Parameterized constructor
    Resident(int id, string n, string apt) {
        residentId = id;
        name = n;
        apartmentNumber = apt;
        totalResidents++;
    }

    void display() const {
        cout << "Resident ID: " << residentId
             << "\nName: " << name
             << "\nApartment: " << apartmentNumber << endl;
    }

    int getId() const {
        return residentId;
    }

    // Static member function
    static int getTotalResidents() {
        return totalResidents;
    }
};

// Definition of static data member
int Resident::totalResidents = 0;


// Class 2: Maintenance Request
class MaintenanceRequest {
private:
    int requestId;
    int residentId;
    string category;
    string description;
    string status;

public:
    // Parameterized constructor
    MaintenanceRequest(int rid, int resident,
                       string cat, string desc) {
        requestId = rid;
        residentId = resident;
        category = cat;
        description = desc;
        status = "Pending";
    }

    void display() const {
        cout << "\nRequest ID: " << requestId
             << "\nResident ID: " << residentId
             << "\nCategory: " << category
             << "\nDescription: " << description
             << "\nStatus: " << status << endl;
    }

    int getRequestId() const {
        return requestId;
    }

    void updateStatus(string newStatus) {
        status = newStatus;
    }

    string getStatus() const {
        return status;
    }
};


// Class 3: Maintenance Manager
class MaintenanceManager {
private:
    vector<Resident> residents;
    vector<MaintenanceRequest> requests;
    int nextRequestId = 1001;

    int findResident(int id) const {
        for (int i = 0; i < residents.size(); i++) {
            if (residents[i].getId() == id)
                return i;
        }
        return -1;
    }

public:

    void registerResident() {
        int id;
        string name, apartment;

        cout << "Enter Resident ID: ";
        cin >> id;

        if (findResident(id) != -1) {
            cout << "Resident ID already exists.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Apartment Number: ";
        getline(cin, apartment);

        // Creating Resident object
        Resident r(id, name, apartment);
        residents.push_back(r);

        cout << "Resident registered successfully!\n";
    }

    void submitRequest() {
        int residentId;
        string category, description;

        cout << "Enter Resident ID: ";
        cin >> residentId;

        if (findResident(residentId) == -1) {
            cout << "Resident not found!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Issue Category: ";
        getline(cin, category);

        cout << "Enter Description: ";
        getline(cin, description);

        // Creating MaintenanceRequest object
        MaintenanceRequest m(nextRequestId++,
                             residentId, category, description);

        requests.push_back(m);

        cout << "Maintenance request submitted successfully!\n";
    }

    void showResidents() const {
        if (residents.empty()) {
            cout << "No residents registered.\n";
            return;
        }

        for (const Resident &r : residents)
            r.display();

        cout << "\nTotal Registered Residents: "
             << Resident::getTotalResidents() << endl;
    }

    void showRequests() const {
        if (requests.empty()) {
            cout << "No maintenance requests found.\n";
            return;
        }

        for (const MaintenanceRequest &m : requests)
            m.display();
    }

    void updateRequestStatus() {
        int id, choice;

        cout << "Enter Request ID: ";
        cin >> id;

        for (MaintenanceRequest &m : requests) {
            if (m.getRequestId() == id) {
                cout << "1. Pending\n";
                cout << "2. In Progress\n";
                cout << "3. Completed\n";
                cout << "Enter choice: ";
                cin >> choice;

                if (choice == 1)
                    m.updateStatus("Pending");
                else if (choice == 2)
                    m.updateStatus("In Progress");
                else if (choice == 3)
                    m.updateStatus("Completed");
                else {
                    cout << "Invalid choice!\n";
                    return;
                }

                cout << "Status updated successfully!\n";
                return;
            }
        }

        cout << "Request not found!\n";
    }

    void showSummary() const {
        int pending = 0, progress = 0, completed = 0;

        for (const MaintenanceRequest &m : requests) {
            if (m.getStatus() == "Pending")
                pending++;
            else if (m.getStatus() == "In Progress")
                progress++;
            else if (m.getStatus() == "Completed")
                completed++;
        }

        cout << "\n===== MAINTENANCE SUMMARY =====\n";
        cout << "Total Requests: " << requests.size() << endl;
        cout << "Pending: " << pending << endl;
        cout << "In Progress: " << progress << endl;
        cout << "Completed: " << completed << endl;
    }
};


// Main Function
int main() {

    // Creating MaintenanceManager object
    MaintenanceManager manager;

    int choice;

    do {
        cout << "\n===== APARTMENT MAINTENANCE MANAGEMENT SYSTEM =====\n";
        cout << "1. Register Resident\n";
        cout << "2. Submit Maintenance Request\n";
        cout << "3. View Residents\n";
        cout << "4. View Maintenance Requests\n";
        cout << "5. Update Request Status\n";
        cout << "6. View Maintenance Summary\n";
        cout << "7. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                manager.registerResident();
                break;

            case 2:
                manager.submitRequest();
                break;

            case 3:
                manager.showResidents();
                break;

            case 4:
                manager.showRequests();
                break;

            case 5:
                manager.updateRequestStatus();
                break;

            case 6:
                manager.showSummary();
                break;

            case 7:
                cout << "Thank you! Program terminated.\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 7);

    return 0;
}