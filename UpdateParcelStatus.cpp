#include "Parcel.h"
#include <string>
#include <iostream>
#include <iomanip>
using namespace std;

void updateParcelStatus (Parcel* head) {
    if (head == nullptr) {
        cout << "System database is empty! No parcels to update.\n";
        return;
    }

    cin.ignore(1000,'\n');

    string searchID;
    cout << "\n====== 3. UPDATE PARCEL STATUS ======" << endl;
    cout << "Please enter the parcelID to update (e.g., P0001): ";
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

    cout << "\n[Parcel Found!]" << endl;
    cout << "Current Status: " << temp->status << endl;
    cout << "\nChoose New Status to trigger:\n";
    cout << "1. Ready for Collection (PENDING_COLLECTION)\n";
    cout << "2. Out for Delivery      (OUT_FOR_DELIVERY)\n";
    cout << "3. Cancelled             (CANCELLED)\n";
    cout << "4. Missing               (MISSING)\n";
    cout << "5. Delivered             (DELIVERED)\n";
    cout << "6. Collected             (COLLECTED)\n";
    cout << "7. Returned              (RETURNED)\n";
    cout << "Please enter the number (1-7): ";

    int choice;
    cin >> choice;

    ParcelStatus nextStatusEnum;
    switch (choice) {
        case 1: nextStatusEnum = PENDING_COLLECTION; break;
        case 2: nextStatusEnum = OUT_FOR_DELIVERY; break;
        case 3: nextStatusEnum = CANCELLED; break;
        case 4: nextStatusEnum = MISSING; break;
        case 5: nextStatusEnum = DELIVERED; break;
        case 6: nextStatusEnum = COLLECTED; break;
        case 7: nextStatusEnum = RETURNED; break;
        default: cout << "Invalid choice!" << endl; return;
    }

    ParcelStatus currentStatusEnum = stringToStatus(temp->status);
    if (statusTransition(currentStatusEnum, nextStatusEnum)) {
        temp->status = statusToString(nextStatusEnum);
        cout << " Success: Status updated to [" << temp->status << "]" << endl;
    } else {
        cout << "Violation: Illegal status transition from [" << temp->status << "] to [" << statusToString(nextStatusEnum) <<"]!" << endl;
    }
}

void displayAllParcels (Parcel* head) {
    if (head == nullptr) {
        cout << "No records found in the system.\n";
        return;
    }

    cout << "\n======================================= ALL PARCEL RECORDS =======================================\n";
    cout << left << setw(10) << "Parcel ID"
         << "| " << setw(18) << "Recipient Name" 
         << "| " << setw(18) << "Delivery Comp" 
         << "| " << setw(15) << "Parcel Type" 
         << "| " << setw(22) << "Arrival Date & Time" 
         << "| " << setw(15) << "Status" << endl;
    cout << string(110, '-') << endl;

    Parcel* temp = head;
    while (temp != nullptr) {
        cout << left << setw(10) << temp->parcelID 
             << "| " << setw(18) << temp->recipientName 
             << "| " << setw(18) << temp->deliveryInfo 
             << "| " << setw(15) << temp->parcelType 
             << "| " << setw(22) << temp->arrivalDateTime 
             << "| " << setw(15) << temp->status << endl;
        temp = temp->next;
    }
    cout << "=================================================================================================\n\n";
}