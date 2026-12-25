#include "SortParcel.h"
#include <iostream>
#include <string>

using namespace std;

void sortAndProcessParcels(Parcel* head) {
    if (head == nullptr) {
        cout << "System database is empty! No parcels to sort or process.\n";
        return;
    }

    cin.ignore(1000, '\n');

    string searchID;
    cout << "\n=============== 2. SORT AND PROCESS INCOMING PARCELS ===============" <<endl;
    cout << "Please enter the parcelID to process (e.g, P0001): ";
    getline(cin, searchID);

    Parcel* temp = head;
    bool found = false;
    while (temp != nullptr) {
        if (temp->parcelID == searchID) {
            found = true;
            break;
        }
        temp = temp->next;
    }

    if (!found || temp == nullptr) {
        cout << "Error: Parcel ID [" << searchID << "] not found!" << endl;
        return;
    }

    // Display the current status
    cout << "\n[Parcel Found!]" << endl;
    cout << "Current Status: " << temp->status << endl;
    cout << "Parcel Type:    " << temp->parcelType << endl;
    cout << "------------------------------------------------" << endl;

    // Categorized processing options
    cout << "Select next required action to route the parcel:\n";
    cout << "1. Prepare for Recipient Collection (PENDING_COLLECTION)\n";
    cout << "2. Assign for Campus Delivery      (OUT_FOR_DELIVERY)\n";
    cout << "3. Send for Special Handling       (SPECIAL_HANDLING)\n";
    cout << "4. Process for Return to Sender    (RETURN_TO_SENDER)\n";
    cout << "5. Place On Hold for Investigation (ON_HOLD)\n";
    cout << "Enter choice (1-5): ";

    int choice;
    cin >> choice;

    ParcelStatus nextStatusEnum;
    switch (choice) {
        case 1: nextStatusEnum = PENDING_COLLECTION; break;
        case 2: nextStatusEnum = OUT_FOR_DELIVERY; break;
        case 3: nextStatusEnum = SPECIAL_HANDLING; break;
        case 4: nextStatusEnum = RETURN_TO_SENDER; break;
        case 5: nextStatusEnum = ON_HOLD; break;
        default: cout << "Invalid choice! Absorting process.\n"; return;
    }

    ParcelStatus currentStatusEnum = stringToStatus(temp->status);
    if (statusTransition(currentStatusEnum, nextStatusEnum)) {
        temp->status = statusToString(nextStatusEnum);
        cout << "Success: Parcel " << temp->parcelID << " has been sorted and routed to [" << temp->status << "].\n";
    } else {
        cout << "Violation: Illegal routing from [" << temp->status << "] to [" << statusToString(nextStatusEnum) << "]!\n";
    }
}