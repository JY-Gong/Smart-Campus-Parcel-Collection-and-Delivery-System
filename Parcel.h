#ifndef PARCEL_H
#define PARCEL_H

#include <string>
using namespace std;

string registerNewParcel();

enum ParcelStatus {
    REGISTERED,
    PENDING_COLLECTION,
    OUT_FOR_DELIVERY,
    SPECIAL_HANDLING,
    RETURN_TO_SENDER,
    ON_HOLD,
    COLLECTED,
    DELIVERED,
    RETURNED,
    CANCELLED,
    MISSING
};

enum ParcelType {
    STANDARD,
    FRAGILE,
    LARGE,
    DOCUMENT
};

enum NextAction {
    ACTION_COLLECTION,
    ACTION_DELIVERY,
    ACTION_SPECIAL,
    ACTION_RETURN,
    ACTION_HOLD
};

struct Parcel {
    string parcelID;
    string recipientName;
    string deliveryInfo;
    string parcelType;
    string status;
    string arrivalDateTime;

    Parcel* next;
};

Parcel* registerNewParcel(Parcel* head);
void updateParcelStatus(Parcel* head);
void displayAllParcels(Parcel* head);
ParcelStatus stringToStatus(const string& statusStr);
string statusToString(ParcelStatus s);
string currentDateTime();
string generateParcelID(int number);
bool statusTransition(ParcelStatus from, ParcelStatus to);
bool isFinalStatus(ParcelStatus s);
#endif