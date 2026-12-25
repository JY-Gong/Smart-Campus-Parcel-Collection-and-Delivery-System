#ifndef SERVICEREQUEST_H
#define SERVICEREQUEST_H

/*
 * ============================================================================
 *  Task 2 - Parcel Service and Collection Management Module
 * ============================================================================
 *  Data structure : Priority Queue implemented as a BINARY MAX-HEAP
 *                   stored in a dynamic array (written from scratch,
 *                   no STL containers).
 *  Supporting     : Singly linked list for closed (completed / cancelled /
 *                   returned / failed) requests, used as request history.
 *
 *  Priority rule used to decide the next request to handle:
 *     1. Urgency level        (Urgent > High > Normal)
 *     2. Service type weight  (Special Handling > Re-delivery > Delivery
 *                              > Collection > Return to Sender)
 *     3. Request sequence no. (earlier request first = FIFO tie-break)
 *  Rule 3 guarantees that two requests with equivalent conditions are
 *  always handled in the order they were created (fair and predictable).
 * ============================================================================
 */

#include <string>
#include "Parcel.h"
using namespace std;

// ---------------------------------------------------------------------------
// Enumerations
// ---------------------------------------------------------------------------
enum ServiceType {
    SVC_COLLECTION = 1,   // recipient picks up parcel at a counter
    SVC_DELIVERY,         // parcel delivered to recipient on campus
    SVC_SPECIAL,          // fragile / large / special handling required
    SVC_REDELIVERY,       // previous delivery attempt failed
    SVC_RETURN            // parcel returned to the sender
};

enum UrgencyLevel {
    URG_NORMAL = 1,
    URG_HIGH   = 2,
    URG_URGENT = 3
};

enum RequestStatus {
    REQ_PENDING,          // active, waiting in the priority queue
    REQ_COMPLETED,
    REQ_CANCELLED,
    REQ_RETURNED,         // parcel sent back to sender instead
    REQ_FAILED            // delivery attempt failed
};

// ---------------------------------------------------------------------------
// Service request record
// ---------------------------------------------------------------------------
struct ServiceRequest {
    string        requestID;          // e.g. R0001 (auto-generated, unique)
    string        parcelID;           // links to Task 1 parcel record
    string        recipientName;      // confirmed against parcel record
    ServiceType   serviceType;
    UrgencyLevel  urgency;
    long          sequenceNo;         // creation order, used for FIFO tie-break
    string        requestTime;
    RequestStatus status;
    string        closedTime;
    string        remarks;            // notes / completion / cancellation info
    string        assignedResource;   // filled by Task 3 (counter / courier)
    string        prevParcelStatus;   // parcel status before this request
    bool          routedByRequest;    // true if creating the request changed parcel status

    ServiceRequest();
};

// ---------------------------------------------------------------------------
// Helper conversions
// ---------------------------------------------------------------------------
string serviceTypeToString(ServiceType t);
string urgencyToString(UrgencyLevel u);
string requestStatusToString(RequestStatus s);
int    serviceTypeWeight(ServiceType t);

// Locate a parcel in the Task 1 linked list (returns nullptr if not found).
// NOTE: can be moved into Parcel.cpp so other modules can share it.
Parcel* findParcelByID(Parcel* head, const string& parcelID);

// ---------------------------------------------------------------------------
// Binary max-heap priority queue of service requests
// ---------------------------------------------------------------------------
class RequestPriorityQueue {
public:
    explicit RequestPriorityQueue(int initialCapacity = 8);
    RequestPriorityQueue(const RequestPriorityQueue& other);   // deep copy
    ~RequestPriorityQueue();
    RequestPriorityQueue& operator=(const RequestPriorityQueue&) = delete;

    bool isEmpty() const;
    int  size() const;

    void                  push(const ServiceRequest& request);  // O(log n)
    const ServiceRequest& peek() const;                         // O(1)
    ServiceRequest        pop();                                // O(log n)
    ServiceRequest        removeAt(int index);                  // O(log n)

    int  indexOfRequest(const string& requestID) const;         // O(n)
    int  indexOfParcel(const string& parcelID) const;           // O(n)
    ServiceRequest&       at(int index);
    const ServiceRequest& at(int index) const;

    // a has higher priority than b ?
    static bool higherPriority(const ServiceRequest& a, const ServiceRequest& b);

private:
    ServiceRequest* items;
    int count;
    int capacity;

    void grow();                 // doubles array size when full
    void siftUp(int index);
    void siftDown(int index);
    void swapItems(int i, int j);
};

// ---------------------------------------------------------------------------
// Singly linked list storing closed requests (most recent first)
// ---------------------------------------------------------------------------
struct ClosedRequestNode {
    ServiceRequest     data;
    ClosedRequestNode* next;
};

class RequestHistory {
public:
    RequestHistory();
    ~RequestHistory();
    void  addFront(const ServiceRequest& request);                // O(1)
    const ServiceRequest* findByRequestID(const string& id) const; // O(n)
    bool  isEmpty() const;
    int   size() const;
    ClosedRequestNode* getHead() const;
private:
    ClosedRequestNode* head;
    int count;
};

// ---------------------------------------------------------------------------
// Module controller
// ---------------------------------------------------------------------------
class ServiceRequestManager {
public:
    ServiceRequestManager();

    // Sub-menu called from main.cpp
    void runMenu(Parcel* parcelHead);

    // ---- Integration API for other modules (Task 1 / 3 / 4) ----
    bool hasActiveRequestForParcel(const string& parcelID) const;
    bool peekNextRequest(ServiceRequest& out) const;
    bool getActiveRequest(const string& requestID, ServiceRequest& out) const;
    bool setAssignedResource(const string& requestID, const string& resourceID);
    int  activeCount() const;

private:
    RequestPriorityQueue activeRequests;
    RequestHistory       closedRequests;
    int                  requestCounter;
    long                 sequenceCounter;

    // menu operations
    void createRequest(Parcel* head);
    void displayActiveRequests() const;
    void viewNextRequest(Parcel* head) const;
    void processNextRequest(Parcel* head);
    void processRequestByID(Parcel* head);
    void cancelRequestByID(Parcel* head);
    void searchRequest() const;
    void displayClosedRequests() const;
    void displayHeapArray() const;

    // internal helpers
    void   handleRequestAt(int heapIndex, Parcel* head);
    void   closeRequest(int heapIndex, RequestStatus finalStatus, const string& remarks);
    string addRequest(const string& parcelID, const string& recipient,
                      ServiceType type, UrgencyLevel urgency,
                      const string& prevStatus, bool routed, const string& remarks);
    string generateRequestID();
    int    rankOf(int heapIndex) const;
    int    countSamePriority(const ServiceRequest& r) const;
    void   printRequestDetails(const ServiceRequest& r) const;
    void   printTableHeader() const;
    void   printTableRow(const ServiceRequest& r, int rank) const;
    void   logActivity(const ServiceRequest& r, const string& action) const;
};

#endif
