
#include <iostream>
#include "Parcel.h"
#include "SortParcel.h"
#include "RemoveParcel.h"
#include "UpdateParcelStatus.h"
#include "ServiceRequest.h"
#include "Resource.h"
#include "ActivityLog.h"
#include "ParcelBST.h"

using namespace std;

int main() {

    Parcel* parcelListHead = nullptr;

    ServiceRequestManager requestManager;   // Task 2
    ResourceManager resourceManager;        // Task 3
    ActivityLogManager activityManager;    // Task 4
    ParcelBST parcelTree;                 //Task 5

    int choice;

    while (true) {

        cout << "\n========================================" << endl;
        cout << "       WELCOME TO PARCEL SYSTEM" << endl;
        cout << "========================================" << endl;

        cout << "1. Register A New Parcel" << endl;
        cout << "2. Sort And Process Incoming Parcels" << endl;
        cout << "3. Update Parcel Status" << endl;
        cout << "4. Update Parcel Information" << endl;
        cout << "5. Remove Parcel Record" << endl;
        cout << "6. Display All Parcel Records" << endl;
        cout << "7. Service Request Management (Task 2)" << endl;
        cout << "8. Collection Counter & Delivery Resource Management (Task 3)" << endl;
        cout << "9. Parcel Activity & Record Management (Task 4)" << endl;
        cout << "10. Parcel Category Organisation (Task 5)" << endl;
        cout << "11. Exit" << endl;

        cout << "\nEnter your choice: ";

        cin >> choice;

        if (cin.eof()) {
            break;
        }

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "\nInvalid input! Please enter a number (1-10).\n"
                 << endl;

            continue;
        }

        if (choice == 1) {

            parcelListHead = registerNewParcel(parcelListHead);

        }
        else if (choice == 2) {

            sortAndProcessParcels(parcelListHead);

        }
        else if (choice == 3) {

            updateParcelStatus(parcelListHead);

        }
        else if (choice == 4) {

            updateParcelInfo(parcelListHead);

        }
        else if (choice == 5) {

            parcelListHead = removeParcelRecord(parcelListHead);

        }
        else if (choice == 6) {

            displayAllParcels(parcelListHead);

        }
        else if (choice == 7) {

            requestManager.runMenu(parcelListHead);

        }
        else if (choice == 8) {

            resourceManager.runMenu(requestManager);

        }
        else if (choice == 9) {

            activityManager.runMenu(parcelListHead);

        }
        else if (choice == 10) {

            parcelTree.runMenu(parcelListHead);

        }
        else if (choice == 11) {

            break;

        }
        else {

            cout << "\nInvalid option, please try again!\n" << endl;

        }
    }

    // Free the memory used by Task 1's linked list
    Parcel* current = parcelListHead;

    while (current != nullptr) {

        Parcel* nextNode = current->next;

        delete current;

        current = nextNode;
    }

    cout << "\nSystem shutdown safely. Goodbye!" << endl;

    return 0;
}
