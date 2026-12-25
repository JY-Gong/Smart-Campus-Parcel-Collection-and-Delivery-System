#include "Parcel.h"
#include <string>
#include <ctime>
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

Parcel* registerNewParcel(Parcel* head){
    cin.ignore(1000,'\n');
    
    Parcel* newParcel = new Parcel();
    newParcel->next = nullptr; 

    static int parcelCounter = 0;
    parcelCounter++;
    stringstream p;
    p << "P" << setfill('0') << setw(4) << parcelCounter;   
    newParcel->parcelID = p.str();
    
    // system automatically generate the time
    newParcel->arrivalDateTime = currentDateTime();
    newParcel->status = statusToString(REGISTERED);


    cout << "ParcelID (Auto-generated): " << newParcel->parcelID << endl;
    cout << "Arrival Date (Auto-generated): " << newParcel->arrivalDateTime << endl;
    cout << "Status (Auto-generated): " << newParcel->status << endl;

    cout << "Recipient Name: ";
    getline(cin, newParcel->recipientName);
    while (newParcel->recipientName.empty()) {
        cout << "Error: Recipient Name cannot be empty! Please re-enter: ";
        getline(cin,newParcel->recipientName);
    }

    cout << "Delivery Company: ";
    getline(cin, newParcel->deliveryInfo);
    while (newParcel->deliveryInfo.empty()) {
        cout << "Error: Delivery Company cannot be empty! Please re-enter: ";
        getline(cin, newParcel->deliveryInfo);
    }

    cout << "Parcel Type (Standard/Fragile/Large/Document): ";
    getline(cin, newParcel->parcelType);
    while (newParcel->parcelType.empty()) {
        cout << "Error: Parcel Type cannot be empty! Please re-enter: ";
        getline(cin,newParcel->parcelType);
    }

    if (head == nullptr) {
        head = newParcel;
    } else {
        Parcel* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newParcel;
    }

    cout << "\nParcel " << newParcel->parcelID << " successfully recorded!\n";
    return head;
}

string statusToString(ParcelStatus s) {
    switch (s) {
        case REGISTERED: return "Registered";
        case PENDING_COLLECTION: return "Ready for Collection";
        case OUT_FOR_DELIVERY: return "Out for Delivery";
        case SPECIAL_HANDLING: return "Special Handling";
        case RETURN_TO_SENDER: return "Returning to Sender";
        case ON_HOLD: return "On Hold";
        case COLLECTED: return "Collected";
        case DELIVERED: return "Delivered";
        case RETURNED: return "Returned";
        case CANCELLED: return "Cancelled";
        case MISSING: return "Missing";
    }
    return "Unknown";
}

ParcelStatus stringToStatus(const string& statusStr) {
    if (statusStr == "Registered") return REGISTERED;
    if (statusStr == "Ready for Collection") return PENDING_COLLECTION;
    if (statusStr == "Out for Delivery") return OUT_FOR_DELIVERY;
    if (statusStr == "Special Handling") return SPECIAL_HANDLING;
    if (statusStr == "Returning to Sender") return RETURN_TO_SENDER;
    if (statusStr == "On Hold") return ON_HOLD;
    if (statusStr == "Collected") return COLLECTED;
    if (statusStr == "Delivered") return DELIVERED;
    if (statusStr == "Returned") return RETURNED;
    if (statusStr == "Cancelled") return CANCELLED;
    return MISSING;
}

string currentDateTime(){
    time_t now = time(nullptr);
    char result[32];
    strftime(result, sizeof(result), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(result);
}

string generateParcelID(int number) {
    char result[16];
    snprintf(result, sizeof(result), "PC%04d", number);
    return string(result);
}

bool isFinalStatus(ParcelStatus s) { 
    return s == COLLECTED || 
    s == DELIVERED || 
    s == RETURNED || 
    s == CANCELLED;}

bool statusTransition(ParcelStatus from, ParcelStatus to) { 
    if (isFinalStatus(from) || from == to) { 
        return false; 
    } 
    switch (from) { 
        case REGISTERED: 
            return to == PENDING_COLLECTION || 
                to == OUT_FOR_DELIVERY || 
                to == SPECIAL_HANDLING || 
                to == RETURN_TO_SENDER || 
                to == ON_HOLD || 
                to == CANCELLED || 
                to == MISSING; 
        
        case PENDING_COLLECTION: 
            return to == COLLECTED || 
                   to == RETURN_TO_SENDER || 
                   to == CANCELLED || 
                   to == MISSING; 
        
        case OUT_FOR_DELIVERY: 
            return to == DELIVERED || 
                   to == ON_HOLD || 
                   to == RETURN_TO_SENDER || 
                   to == CANCELLED ||
                   to == MISSING; 
        
        case SPECIAL_HANDLING: 
            return to == PENDING_COLLECTION || 
                   to == OUT_FOR_DELIVERY || 
                   to == RETURN_TO_SENDER || 
                   to == ON_HOLD || 
                   to == CANCELLED ||
                   to == MISSING; 
        
        case RETURN_TO_SENDER: 
            return to == RETURNED || 
                   to == ON_HOLD || 
                   to == MISSING; 
        
        case ON_HOLD: 
            return to == PENDING_COLLECTION || 
                   to == OUT_FOR_DELIVERY|| 
                   to == RETURN_TO_SENDER || 
                   to == CANCELLED || 
                   to == MISSING; 
        
        case MISSING: 
            return to == ON_HOLD || 
                   to == CANCELLED; 
        
        default: 
            return false; 
    }
}
    
