#include "RemoveParcel.h"
#include <iostream>
#include <string>

using namespace std;

void updateParcelInfo (Parcel* head) {
    if (head == nullptr) {
        cout << "System database is empty! No parcels to sort or process.\n";
        return;
    }

    cin.ignore(1000, '\n');

    string searchID;
    cout << "\n=============== 4. UPDATE PARCEL INFORMATION ===============" <<endl;
    cout << "Please enter the parcelID to update (e.g, P0001): ";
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

    ParcelStatus currentEnum = stringToStatus(temp->status);
    if (isFinalStatus(currentEnum)) {
        cout << "Invalid Operation: Cannot update info for a parcel in a final state [" << temp->status <<"]!\n";
        return;
    }

    cout << "\n[Parcel Found!] Current Details:" << endl;
    cout << "Recipient: " << temp->recipientName << " | Company: " << temp->deliveryInfo << " | Type: " << temp->parcelType << endl;
    cout << "--------------------------------------------------------" << endl;
    cout << "(Leave blank and press Enter to keep current value)\n";

    string newName, newComp, newType;
    cout << "New Recipient Name [" << temp->recipientName << "]: ";
    getline(cin, newName);
    if (!newName.empty()) temp->recipientName = newName;

    cout << "New Delivery Company [" << temp->deliveryInfo << "]: ";
    getline(cin, newComp);
    if (!newComp.empty()) temp->deliveryInfo = newComp;

    cout << "New Parcel Type [" << temp->parcelType << "]: ";
    getline(cin, newType);
    if (!newType.empty()) temp->parcelType = newType;

    cout << "Success: Parcel information updated successfully!\n";
}

Parcel* removeParcelRecord(Parcel* head) {
    if (head == nullptr) {
        cout << "System database is empty! No parcels to sort or process.\n";
        return head;
    }

    cin.ignore(1000, '\n');

    string searchID;
    cout << "\n=============== 5. REMOVE PARCEL RECORD ===============" <<endl;
    cout << "Please enter the parcelID to remove permanently (e.g, P0001): ";
    getline(cin, searchID);

    Parcel* temp = head;
    Parcel* prev = nullptr;
    bool found = false;
    while (temp != nullptr) {
        if (temp->parcelID == searchID) {
            found = true;
            break;
        }
        prev = temp;
        temp = temp->next;
    }

    if (!found || temp == nullptr) {
        cout << "Error: Parcel ID [" << searchID << "] not found!" << endl;
        return head;
    }

    ParcelStatus currentEnum = stringToStatus(temp->status);
    if (currentEnum == OUT_FOR_DELIVERY) {
        cout << "Invalid Operation: Cannot remove a parcel that is actively [Out for Delivery]!\n";
        return head;
    }

    if (temp == head) {
        head = head->next;
    } else {
        prev->next = temp->next;
    }

    delete temp;
    cout << "Success: Parcel [" << searchID << "] has been permanently remove from the system.\n";

    return head;
}