/*
 * ============================================================================
 *  Task 2 - Parcel Service and Collection Management Module
 *  Implementation file
 * ============================================================================
 */
#include "ServiceRequest.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cctype>
using namespace std;

// ============================================================================
//  Small input / string helpers (local to this file)
// ============================================================================
static string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static string toUpperStr(const string& s) {
    string result = s;
    for (size_t i = 0; i < result.size(); i++)
        result[i] = (char)toupper((unsigned char)result[i]);
    return result;
}

// Case-insensitive comparison ("amy chan" == "Amy Chan")
static bool sameText(const string& a, const string& b) {
    return toUpperStr(trim(a)) == toUpperStr(trim(b));
}

static string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) return "";
    return trim(line);
}

// Returns -1 when the input is empty or not a whole number
static int readInt(const string& prompt) {
    string text = readLine(prompt);
    if (text.empty()) return -1;
    for (size_t i = 0; i < text.size(); i++)
        if (!isdigit((unsigned char)text[i])) return -1;
    if (text.size() > 6) return -1;
    int value;
    stringstream ss(text);
    ss >> value;
    return value;
}

static bool readYesNo(const string& prompt) {
    string ans = toUpperStr(readLine(prompt));
    return ans == "Y" || ans == "YES";
}

// ============================================================================
//  Conversions and service rules
// ============================================================================
ServiceRequest::ServiceRequest()
    : serviceType(SVC_COLLECTION), urgency(URG_NORMAL), sequenceNo(0),
      status(REQ_PENDING), routedByRequest(false) {}

string serviceTypeToString(ServiceType t) {
    switch (t) {
        case SVC_COLLECTION: return "Collection";
        case SVC_DELIVERY:   return "Campus Delivery";
        case SVC_SPECIAL:    return "Special Handling";
        case SVC_REDELIVERY: return "Re-delivery";
        case SVC_RETURN:     return "Return to Sender";
    }
    return "Unknown";
}

string urgencyToString(UrgencyLevel u) {
    switch (u) {
        case URG_NORMAL: return "Normal";
        case URG_HIGH:   return "High";
        case URG_URGENT: return "Urgent";
    }
    return "Unknown";
}

string requestStatusToString(RequestStatus s) {
    switch (s) {
        case REQ_PENDING:   return "Pending";
        case REQ_COMPLETED: return "Completed";
        case REQ_CANCELLED: return "Cancelled";
        case REQ_RETURNED:  return "Returned";
        case REQ_FAILED:    return "Failed";
    }
    return "Unknown";
}

/*
 * Service type weight (second priority key).
 *  Special handling : fragile / perishable items, risk of damage if delayed
 *  Re-delivery      : recipient already missed one attempt, avoid 2nd delay
 *  Delivery         : courier route must be planned
 *  Collection       : recipient comes to the counter, more flexible
 *  Return           : sender is not waiting on campus, lowest
 */
int serviceTypeWeight(ServiceType t) {
    switch (t) {
        case SVC_SPECIAL:    return 5;
        case SVC_REDELIVERY: return 4;
        case SVC_DELIVERY:   return 3;
        case SVC_COLLECTION: return 2;
        case SVC_RETURN:     return 1;
    }
    return 0;
}

// Parcel status the parcel must be in while the request is active
static ParcelStatus stageStatusFor(ServiceType t) {
    switch (t) {
        case SVC_COLLECTION: return PENDING_COLLECTION;
        case SVC_DELIVERY:   return OUT_FOR_DELIVERY;
        case SVC_REDELIVERY: return OUT_FOR_DELIVERY;
        case SVC_SPECIAL:    return SPECIAL_HANDLING;
        case SVC_RETURN:     return RETURN_TO_SENDER;
    }
    return ON_HOLD;
}

// Parcel status after the request is completed successfully
static ParcelStatus completionStatusFor(ServiceType t) {
    switch (t) {
        case SVC_COLLECTION: return COLLECTED;
        case SVC_DELIVERY:   return DELIVERED;
        case SVC_REDELIVERY: return DELIVERED;
        case SVC_SPECIAL:    return PENDING_COLLECTION;  // ready for pickup after handling
        case SVC_RETURN:     return RETURNED;
    }
    return ON_HOLD;
}

Parcel* findParcelByID(Parcel* head, const string& parcelID) {
    Parcel* current = head;
    while (current != nullptr) {
        if (sameText(current->parcelID, parcelID)) return current;
        current = current->next;
    }
    return nullptr;
}

// ============================================================================
//  RequestPriorityQueue  (binary max-heap in a dynamic array)
//
//  For node at index i:  parent = (i-1)/2, left = 2i+1, right = 2i+2
// ============================================================================
RequestPriorityQueue::RequestPriorityQueue(int initialCapacity)
    : count(0), capacity(initialCapacity < 1 ? 1 : initialCapacity) {
    items = new ServiceRequest[capacity];
}

RequestPriorityQueue::RequestPriorityQueue(const RequestPriorityQueue& other)
    : count(other.count), capacity(other.capacity) {
    items = new ServiceRequest[capacity];
    for (int i = 0; i < count; i++) items[i] = other.items[i];
}

RequestPriorityQueue::~RequestPriorityQueue() {
    delete[] items;
}

bool RequestPriorityQueue::isEmpty() const { return count == 0; }
int  RequestPriorityQueue::size() const    { return count; }

bool RequestPriorityQueue::higherPriority(const ServiceRequest& a, const ServiceRequest& b) {
    if (a.urgency != b.urgency)                     // key 1: urgency
        return a.urgency > b.urgency;
    int wa = serviceTypeWeight(a.serviceType);      // key 2: service type
    int wb = serviceTypeWeight(b.serviceType);
    if (wa != wb)
        return wa > wb;
    return a.sequenceNo < b.sequenceNo;             // key 3: earlier first (FIFO)
}

void RequestPriorityQueue::swapItems(int i, int j) {
    ServiceRequest temp = items[i];
    items[i] = items[j];
    items[j] = temp;
}

void RequestPriorityQueue::grow() {
    int newCapacity = capacity * 2;
    ServiceRequest* bigger = new ServiceRequest[newCapacity];
    for (int i = 0; i < count; i++) bigger[i] = items[i];
    delete[] items;
    items = bigger;
    capacity = newCapacity;
}

// Move node up while it has higher priority than its parent
void RequestPriorityQueue::siftUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (!higherPriority(items[index], items[parent])) break;
        swapItems(index, parent);
        index = parent;
    }
}

// Move node down while one of its children has higher priority
void RequestPriorityQueue::siftDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int best = index;
        if (left < count && higherPriority(items[left], items[best]))   best = left;
        if (right < count && higherPriority(items[right], items[best])) best = right;
        if (best == index) break;
        swapItems(index, best);
        index = best;
    }
}

void RequestPriorityQueue::push(const ServiceRequest& request) {
    if (count == capacity) grow();
    items[count] = request;      // place at the end of the array
    siftUp(count);               // restore heap order
    count++;
}

const ServiceRequest& RequestPriorityQueue::peek() const {
    return items[0];             // caller must check isEmpty() first
}

ServiceRequest RequestPriorityQueue::pop() {
    return removeAt(0);
}

// Remove any node: replace it with the last node, then fix heap order
ServiceRequest RequestPriorityQueue::removeAt(int index) {
    ServiceRequest removed = items[index];
    count--;
    if (index != count) {
        items[index] = items[count];
        if (index > 0 && higherPriority(items[index], items[(index - 1) / 2]))
            siftUp(index);
        else
            siftDown(index);
    }
    return removed;
}

int RequestPriorityQueue::indexOfRequest(const string& requestID) const {
    for (int i = 0; i < count; i++)
        if (sameText(items[i].requestID, requestID)) return i;
    return -1;
}

int RequestPriorityQueue::indexOfParcel(const string& parcelID) const {
    for (int i = 0; i < count; i++)
        if (sameText(items[i].parcelID, parcelID)) return i;
    return -1;
}

ServiceRequest&       RequestPriorityQueue::at(int index)       { return items[index]; }
const ServiceRequest& RequestPriorityQueue::at(int index) const { return items[index]; }

// ============================================================================
//  RequestHistory  (singly linked list, newest first)
// ============================================================================
RequestHistory::RequestHistory() : head(nullptr), count(0) {}

RequestHistory::~RequestHistory() {
    while (head != nullptr) {
        ClosedRequestNode* nextNode = head->next;
        delete head;
        head = nextNode;
    }
}

void RequestHistory::addFront(const ServiceRequest& request) {
    ClosedRequestNode* node = new ClosedRequestNode;
    node->data = request;
    node->next = head;
    head = node;
    count++;
}

const ServiceRequest* RequestHistory::findByRequestID(const string& id) const {
    ClosedRequestNode* current = head;
    while (current != nullptr) {
        if (sameText(current->data.requestID, id)) return &current->data;
        current = current->next;
    }
    return nullptr;
}

bool RequestHistory::isEmpty() const { return head == nullptr; }
int  RequestHistory::size() const    { return count; }
ClosedRequestNode* RequestHistory::getHead() const { return head; }

// ============================================================================
//  ServiceRequestManager
// ============================================================================
ServiceRequestManager::ServiceRequestManager()
    : activeRequests(8), requestCounter(0), sequenceCounter(0) {}

// ---------------------------------------------------------------------------
//  Menu
// ---------------------------------------------------------------------------
void ServiceRequestManager::runMenu(Parcel* parcelHead) {
    cin.ignore(1000, '\n');      // clear newline left by "cin >> choice" in main

    while (true) {
        cout << "\n========== SERVICE REQUEST MANAGEMENT (Task 2) ==========\n";
        cout << "Active requests: " << activeRequests.size()
             << "   |   Closed requests: " << closedRequests.size() << "\n";
        cout << "1. Create Service Request\n";
        cout << "2. Display Active Requests (priority order)\n";
        cout << "3. View Next Request To Be Handled\n";
        cout << "4. Process Next Request\n";
        cout << "5. Process / Update a Request by Request ID\n";
        cout << "6. Cancel a Request\n";
        cout << "7. Search Request (Request ID or Parcel ID)\n";
        cout << "8. Display Closed Requests (history)\n";
        cout << "9. View Heap Array (internal structure)\n";
        cout << "0. Back to Main Menu\n";

        int choice = readInt("Enter your choice: ");
        if (!cin) return;    // input stream closed

        switch (choice) {
            case 1: createRequest(parcelHead);      break;
            case 2: displayActiveRequests();        break;
            case 3: viewNextRequest(parcelHead);    break;
            case 4: processNextRequest(parcelHead); break;
            case 5: processRequestByID(parcelHead); break;
            case 6: cancelRequestByID(parcelHead);  break;
            case 7: searchRequest();                break;
            case 8: displayClosedRequests();        break;
            case 9: displayHeapArray();             break;
            case 0: return;
            default: cout << "Invalid option! Please enter a number from 0 to 9.\n";
        }
    }
}

// ---------------------------------------------------------------------------
//  1. Create a service request
// ---------------------------------------------------------------------------
void ServiceRequestManager::createRequest(Parcel* head) {
    cout << "\n------------- CREATE SERVICE REQUEST -------------\n";
    if (head == nullptr) {
        cout << "Error: No parcels are registered. Register a parcel first (Main Menu option 1).\n";
        return;
    }

    // --- Parcel ID must exist ---
    string parcelID = toUpperStr(readLine("Parcel ID (e.g. P0001): "));
    if (parcelID.empty()) {
        cout << "Error: Parcel ID cannot be empty.\n";
        return;
    }
    Parcel* parcel = findParcelByID(head, parcelID);
    if (parcel == nullptr) {
        cout << "Error: Parcel ID [" << parcelID << "] does not exist.\n";
        return;
    }

    // --- Parcel must still be in an active state ---
    ParcelStatus current = stringToStatus(parcel->status);
    if (isFinalStatus(current)) {
        cout << "Error: Parcel " << parcel->parcelID << " is already [" << parcel->status
             << "]. Its process is finished, no new request allowed.\n";
        return;
    }
    if (current == MISSING) {
        cout << "Error: Parcel " << parcel->parcelID
             << " is reported MISSING. Resolve the investigation before creating a request.\n";
        return;
    }

    // --- Only one active request per parcel (duplicate prevention) ---
    int existing = activeRequests.indexOfParcel(parcel->parcelID);
    if (existing != -1) {
        cout << "Error: Parcel " << parcel->parcelID << " already has an active request ["
             << activeRequests.at(existing).requestID << "]. Duplicate request rejected.\n";
        return;
    }

    // --- Recipient information must match the parcel record ---
    string recipient = readLine("Confirm recipient name: ");
    if (recipient.empty()) {
        cout << "Error: Recipient name cannot be empty.\n";
        return;
    }
    if (!sameText(recipient, parcel->recipientName)) {
        cout << "Error: Incorrect recipient information. Name does not match parcel record.\n";
        return;
    }

    // --- Service type ---
    cout << "Service type:\n"
         << "  1. Collection        (recipient collects at counter)\n"
         << "  2. Campus Delivery   (deliver to recipient)\n"
         << "  3. Special Handling  (fragile / large / special care)\n"
         << "  4. Re-delivery       (only for parcels On Hold after a failed delivery)\n"
         << "  5. Return to Sender\n";
    int typeChoice = readInt("Choose service type (1-5): ");
    if (typeChoice < 1 || typeChoice > 5) {
        cout << "Error: Invalid service type.\n";
        return;
    }
    ServiceType type = (ServiceType)typeChoice;

    if (type == SVC_REDELIVERY && current != ON_HOLD) {
        cout << "Error: Re-delivery is only allowed for a parcel that is [On Hold]. Current status: ["
             << parcel->status << "].\n";
        return;
    }

    // --- Parcel status must be able to move to the stage needed by this service ---
    ParcelStatus stage = stageStatusFor(type);
    bool needRouting = (current != stage);
    if (needRouting && !statusTransition(current, stage)) {
        cout << "Error: Service [" << serviceTypeToString(type) << "] is not valid for a parcel in status ["
             << parcel->status << "].\n";
        return;
    }

    // --- Urgency ---
    int urgencyChoice = readInt("Urgency (1 = Normal, 2 = High, 3 = Urgent): ");
    if (urgencyChoice < 1 || urgencyChoice > 3) {
        cout << "Error: Invalid urgency level.\n";
        return;
    }

    string notes = readLine("Notes (optional, press Enter to skip): ");

    // --- All checks passed: route parcel and add request ---
    string previousStatus = parcel->status;
    if (needRouting) {
        parcel->status = statusToString(stage);
        cout << "Parcel " << parcel->parcelID << " status updated: [" << previousStatus
             << "] -> [" << parcel->status << "]\n";
    }

    string newID = addRequest(parcel->parcelID, parcel->recipientName, type,
                              (UrgencyLevel)urgencyChoice, previousStatus, needRouting, notes);

    int index = activeRequests.indexOfRequest(newID);
    cout << "Success: Request " << newID << " created for parcel " << parcel->parcelID
         << ". Queue position: " << rankOf(index) << " of " << activeRequests.size() << ".\n";
}

// Builds the record and pushes it into the heap. Returns the new Request ID.
string ServiceRequestManager::addRequest(const string& parcelID, const string& recipient,
                                         ServiceType type, UrgencyLevel urgency,
                                         const string& prevStatus, bool routed,
                                         const string& remarks) {
    ServiceRequest r;
    r.requestID        = generateRequestID();
    r.parcelID         = parcelID;
    r.recipientName    = recipient;
    r.serviceType      = type;
    r.urgency          = urgency;
    r.sequenceNo       = ++sequenceCounter;
    r.requestTime      = currentDateTime();
    r.status           = REQ_PENDING;
    r.remarks          = remarks;
    r.prevParcelStatus = prevStatus;
    r.routedByRequest  = routed;

    activeRequests.push(r);
    logActivity(r, "REQUEST CREATED");
    return r.requestID;
}

string ServiceRequestManager::generateRequestID() {
    string id;
    do {   // loop guarantees uniqueness even if IDs are ever loaded from elsewhere
        requestCounter++;
        stringstream ss;
        ss << "R" << setfill('0') << setw(4) << requestCounter;
        id = ss.str();
    } while (activeRequests.indexOfRequest(id) != -1 ||
             closedRequests.findByRequestID(id) != nullptr);
    return id;
}

// ---------------------------------------------------------------------------
//  2. Display active requests in priority order
//     Copy the heap and pop every item: O(n log n), original heap untouched.
// ---------------------------------------------------------------------------
void ServiceRequestManager::displayActiveRequests() const {
    cout << "\n------------- ACTIVE SERVICE REQUESTS (highest priority first) -------------\n";
    if (activeRequests.isEmpty()) {
        cout << "No active service requests.\n";
        return;
    }
    RequestPriorityQueue copy(activeRequests);
    printTableHeader();
    int rank = 1;
    while (!copy.isEmpty()) {
        printTableRow(copy.pop(), rank);
        rank++;
    }
    cout << string(118, '-') << "\n";
}

// ---------------------------------------------------------------------------
//  3. View the next request (root of the heap) - O(1)
// ---------------------------------------------------------------------------
void ServiceRequestManager::viewNextRequest(Parcel* head) const {
    cout << "\n------------- NEXT REQUEST TO BE HANDLED -------------\n";
    if (activeRequests.isEmpty()) {
        cout << "No active service requests. Nothing to handle.\n";
        return;
    }
    const ServiceRequest& next = activeRequests.peek();
    printRequestDetails(next);

    Parcel* parcel = findParcelByID(head, next.parcelID);
    cout << "Current parcel status : "
         << (parcel ? parcel->status : string("[Parcel record not found]")) << "\n";

    cout << "Reason                : Urgency [" << urgencyToString(next.urgency)
         << "], service weight [" << serviceTypeWeight(next.serviceType) << "]";
    int ties = countSamePriority(next) - 1;
    if (ties > 0)
        cout << "\n                        " << ties
             << " other request(s) have the same urgency and service type;"
             << "\n                        this one was created first (FIFO tie-break).";
    cout << "\n";
}

// ---------------------------------------------------------------------------
//  4. Process the request at the root of the heap
// ---------------------------------------------------------------------------
void ServiceRequestManager::processNextRequest(Parcel* head) {
    cout << "\n------------- PROCESS NEXT REQUEST -------------\n";
    if (activeRequests.isEmpty()) {
        cout << "No active service requests to process.\n";
        return;
    }
    handleRequestAt(0, head);
}

// ---------------------------------------------------------------------------
//  5. Process a selected request by Request ID
// ---------------------------------------------------------------------------
void ServiceRequestManager::processRequestByID(Parcel* head) {
    cout << "\n------------- PROCESS REQUEST BY ID -------------\n";
    if (activeRequests.isEmpty()) {
        cout << "No active service requests to process.\n";
        return;
    }
    string id = toUpperStr(readLine("Request ID (e.g. R0001): "));
    int index = activeRequests.indexOfRequest(id);
    if (index == -1) {
        const ServiceRequest* closed = closedRequests.findByRequestID(id);
        if (closed != nullptr)
            cout << "Error: Request " << closed->requestID << " is already ["
                 << requestStatusToString(closed->status) << "] since " << closed->closedTime
                 << ". It cannot be processed again.\n";
        else
            cout << "Error: Request ID [" << id << "] does not exist.\n";
        return;
    }
    handleRequestAt(index, head);
}

// ---------------------------------------------------------------------------
//  Core processing logic shared by options 4 and 5
// ---------------------------------------------------------------------------
void ServiceRequestManager::handleRequestAt(int heapIndex, Parcel* head) {
    ServiceRequest req = activeRequests.at(heapIndex);   // copy (heap may change later)
    printRequestDetails(req);

    // Parcel removed by Task 1 while request was waiting
    Parcel* parcel = findParcelByID(head, req.parcelID);
    if (parcel == nullptr) {
        cout << "Warning: Parcel " << req.parcelID << " no longer exists in the system.\n";
        closeRequest(heapIndex, REQ_CANCELLED, "Auto-cancelled: parcel record removed");
        cout << "Request " << req.requestID << " has been cancelled automatically.\n";
        return;
    }

    ParcelStatus current = stringToStatus(parcel->status);
    cout << "Current parcel status : " << parcel->status << "\n";

    // Parcel already finished through another module
    if (isFinalStatus(current)) {
        closeRequest(heapIndex, REQ_CANCELLED,
                     "Auto-closed: parcel already " + parcel->status);
        cout << "Parcel is already [" << parcel->status << "]. Request " << req.requestID
             << " closed automatically.\n";
        return;
    }

    bool isDeliveryType = (req.serviceType == SVC_DELIVERY || req.serviceType == SVC_REDELIVERY);

    cout << "\nAction:\n";
    cout << "  1. Complete request (" << serviceTypeToString(req.serviceType) << " -> parcel ["
         << statusToString(completionStatusFor(req.serviceType)) << "])\n";
    if (isDeliveryType)
        cout << "  2. Delivery attempt failed (parcel -> [On Hold])\n";
    if (req.serviceType != SVC_RETURN)
        cout << "  3. Return parcel to sender\n";
    cout << "  4. Cancel request\n";
    cout << "  0. Back (keep request in queue)\n";
    int action = readInt("Choose action: ");

    if (action == 0) {
        cout << "No change. Request " << req.requestID << " remains in the queue.\n";
        return;
    }

    // ---------- 1. Complete ----------
    if (action == 1) {
        ParcelStatus target = completionStatusFor(req.serviceType);
        if (!statusTransition(current, target)) {
            cout << "Error: Parcel status [" << parcel->status << "] cannot change to ["
                 << statusToString(target) << "]. Request not completed.\n";
            return;
        }
        // Collection: verify the person collecting the parcel
        if (req.serviceType == SVC_COLLECTION) {
            string collector = readLine("Name of person collecting: ");
            if (!sameText(collector, parcel->recipientName)) {
                cout << "Error: Incorrect collection information. Collector does not match recipient ["
                     << parcel->recipientName << "]. Parcel NOT released.\n";
                return;
            }
        }
        string note = readLine("Completion remarks (optional): ");
        parcel->status = statusToString(target);
        closeRequest(heapIndex, REQ_COMPLETED, note.empty() ? "Completed" : note);
        cout << "Success: Request " << req.requestID << " completed. Parcel " << parcel->parcelID
             << " is now [" << parcel->status << "].\n";
        return;
    }

    // ---------- 2. Failed delivery ----------
    if (action == 2 && isDeliveryType) {
        if (!statusTransition(current, ON_HOLD)) {
            cout << "Error: Parcel status [" << parcel->status << "] cannot change to [On Hold].\n";
            return;
        }
        string reason = readLine("Reason for failed delivery: ");
        if (reason.empty()) reason = "Recipient not available";
        parcel->status = statusToString(ON_HOLD);
        closeRequest(heapIndex, REQ_FAILED, "Delivery failed: " + reason);
        cout << "Request " << req.requestID << " marked as Failed. Parcel is now [On Hold].\n";

        if (readYesNo("Create a Re-delivery request with HIGH urgency now? (Y/N): ")) {
            string prev = parcel->status;
            parcel->status = statusToString(OUT_FOR_DELIVERY);
            string newID = addRequest(parcel->parcelID, parcel->recipientName, SVC_REDELIVERY,
                                      URG_HIGH, prev, true, "Follow-up of " + req.requestID);
            cout << "Success: Re-delivery request " << newID << " created. Parcel is now ["
                 << parcel->status << "].\n";
        }
        return;
    }

    // ---------- 3. Return to sender ----------
    if (action == 3 && req.serviceType != SVC_RETURN) {
        if (!statusTransition(current, RETURN_TO_SENDER)) {
            cout << "Error: Parcel status [" << parcel->status
                 << "] cannot change to [Returning to Sender].\n";
            return;
        }
        string reason = readLine("Reason for return: ");
        if (reason.empty()) reason = "Not stated";
        parcel->status = statusToString(RETURN_TO_SENDER);
        closeRequest(heapIndex, REQ_RETURNED, "Returned to sender: " + reason);
        string newID = addRequest(parcel->parcelID, parcel->recipientName, SVC_RETURN,
                                  URG_NORMAL, parcel->status, false, "Follow-up of " + req.requestID);
        cout << "Request " << req.requestID << " closed as Returned. Parcel is now ["
             << parcel->status << "].\nReturn request " << newID << " created automatically.\n";
        return;
    }

    // ---------- 4. Cancel ----------
    if (action == 4) {
        string reason = readLine("Reason for cancellation: ");
        if (reason.empty()) reason = "Not stated";
        // Undo the routing done when the request was created
        if (req.routedByRequest && current == stageStatusFor(req.serviceType)) {
            parcel->status = req.prevParcelStatus;
            cout << "Parcel " << parcel->parcelID << " status restored to [" << parcel->status << "].\n";
        }
        closeRequest(heapIndex, REQ_CANCELLED, "Cancelled: " + reason);
        cout << "Request " << req.requestID << " cancelled.\n";
        return;
    }

    cout << "Error: Invalid action for this request. No change made.\n";
}

// Remove from heap, stamp closing info, store in history
void ServiceRequestManager::closeRequest(int heapIndex, RequestStatus finalStatus,
                                         const string& remarks) {
    ServiceRequest r = activeRequests.removeAt(heapIndex);
    r.status     = finalStatus;
    r.closedTime = currentDateTime();
    r.remarks    = remarks;
    closedRequests.addFront(r);
    logActivity(r, "REQUEST " + toUpperStr(requestStatusToString(finalStatus)));
}

// ---------------------------------------------------------------------------
//  6. Cancel a request by ID
// ---------------------------------------------------------------------------
void ServiceRequestManager::cancelRequestByID(Parcel* head) {
    cout << "\n------------- CANCEL REQUEST -------------\n";
    if (activeRequests.isEmpty()) {
        cout << "No active service requests to cancel.\n";
        return;
    }
    string id = toUpperStr(readLine("Request ID to cancel: "));
    int index = activeRequests.indexOfRequest(id);
    if (index == -1) {
        const ServiceRequest* closed = closedRequests.findByRequestID(id);
        if (closed != nullptr)
            cout << "Error: Request " << closed->requestID << " is already ["
                 << requestStatusToString(closed->status) << "]. Cannot cancel.\n";
        else
            cout << "Error: Request ID [" << id << "] does not exist.\n";
        return;
    }

    ServiceRequest req = activeRequests.at(index);
    printRequestDetails(req);
    if (!readYesNo("Confirm cancel this request? (Y/N): ")) {
        cout << "Cancellation aborted.\n";
        return;
    }
    string reason = readLine("Reason for cancellation: ");
    if (reason.empty()) reason = "Not stated";

    Parcel* parcel = findParcelByID(head, req.parcelID);
    if (parcel != nullptr && req.routedByRequest &&
        stringToStatus(parcel->status) == stageStatusFor(req.serviceType)) {
        parcel->status = req.prevParcelStatus;
        cout << "Parcel " << parcel->parcelID << " status restored to [" << parcel->status << "].\n";
    }
    closeRequest(index, REQ_CANCELLED, "Cancelled: " + reason);
    cout << "Request " << req.requestID << " cancelled.\n";
}

// ---------------------------------------------------------------------------
//  7. Search by Request ID or Parcel ID (active + history)
// ---------------------------------------------------------------------------
void ServiceRequestManager::searchRequest() const {
    cout << "\n------------- SEARCH REQUEST -------------\n";
    if (activeRequests.isEmpty() && closedRequests.isEmpty()) {
        cout << "No service requests in the system yet.\n";
        return;
    }
    string key = toUpperStr(readLine("Enter Request ID (R....) or Parcel ID (P....): "));
    if (key.empty()) {
        cout << "Error: Search key cannot be empty.\n";
        return;
    }

    bool found = false;
    if (key[0] == 'R') {
        int index = activeRequests.indexOfRequest(key);
        if (index != -1) {
            printRequestDetails(activeRequests.at(index));
            cout << "Queue position        : " << rankOf(index) << " of " << activeRequests.size() << "\n";
            found = true;
        } else {
            const ServiceRequest* closed = closedRequests.findByRequestID(key);
            if (closed != nullptr) { printRequestDetails(*closed); found = true; }
        }
    } else {
        int index = activeRequests.indexOfParcel(key);
        if (index != -1) {
            cout << "[Active request]\n";
            printRequestDetails(activeRequests.at(index));
            found = true;
        }
        ClosedRequestNode* node = closedRequests.getHead();
        while (node != nullptr) {
            if (sameText(node->data.parcelID, key)) {
                cout << "[Closed request]\n";
                printRequestDetails(node->data);
                found = true;
            }
            node = node->next;
        }
    }
    if (!found) cout << "No request found for [" << key << "].\n";
}

// ---------------------------------------------------------------------------
//  8. Closed request history
// ---------------------------------------------------------------------------
void ServiceRequestManager::displayClosedRequests() const {
    cout << "\n------------- CLOSED REQUESTS (most recent first) -------------\n";
    if (closedRequests.isEmpty()) {
        cout << "No completed, cancelled or returned requests yet.\n";
        return;
    }
    cout << left << setw(8) << "ReqID" << "| " << setw(8) << "Parcel" << "| "
         << setw(18) << "Service" << "| " << setw(10) << "Result" << "| "
         << setw(20) << "Closed At" << "| " << "Remarks\n";
    cout << string(110, '-') << "\n";
    ClosedRequestNode* node = closedRequests.getHead();
    while (node != nullptr) {
        const ServiceRequest& r = node->data;
        cout << left << setw(8) << r.requestID << "| " << setw(8) << r.parcelID << "| "
             << setw(18) << serviceTypeToString(r.serviceType) << "| "
             << setw(10) << requestStatusToString(r.status) << "| "
             << setw(20) << r.closedTime << "| " << r.remarks << "\n";
        node = node->next;
    }
}

// ---------------------------------------------------------------------------
//  9. Show the raw heap array (useful to explain the data structure)
// ---------------------------------------------------------------------------
void ServiceRequestManager::displayHeapArray() const {
    cout << "\n------------- HEAP ARRAY (index order, not sorted) -------------\n";
    if (activeRequests.isEmpty()) {
        cout << "Heap is empty.\n";
        return;
    }
    cout << left << setw(7) << "Index" << setw(8) << "ReqID" << setw(10) << "Urgency"
         << setw(8) << "Weight" << setw(6) << "Seq" << setw(8) << "Parent"
         << setw(7) << "Left" << setw(7) << "Right" << "\n";
    int n = activeRequests.size();
    for (int i = 0; i < n; i++) {
        const ServiceRequest& r = activeRequests.at(i);
        int leftChild = 2 * i + 1, rightChild = 2 * i + 2;
        cout << left << setw(7) << i << setw(8) << r.requestID
             << setw(10) << urgencyToString(r.urgency)
             << setw(8) << serviceTypeWeight(r.serviceType)
             << setw(6) << r.sequenceNo
             << setw(8) << (i == 0 ? string("-") : activeRequests.at((i - 1) / 2).requestID)
             << setw(7) << (leftChild < n ? activeRequests.at(leftChild).requestID : string("-"))
             << setw(7) << (rightChild < n ? activeRequests.at(rightChild).requestID : string("-"))
             << "\n";
    }
    cout << "Root (index 0) is always the highest priority request.\n";
}

// ---------------------------------------------------------------------------
//  Display helpers
// ---------------------------------------------------------------------------
int ServiceRequestManager::rankOf(int heapIndex) const {
    if (heapIndex < 0) return -1;
    const ServiceRequest& target = activeRequests.at(heapIndex);
    int rank = 1;
    for (int i = 0; i < activeRequests.size(); i++)
        if (RequestPriorityQueue::higherPriority(activeRequests.at(i), target)) rank++;
    return rank;
}

int ServiceRequestManager::countSamePriority(const ServiceRequest& r) const {
    int same = 0;
    for (int i = 0; i < activeRequests.size(); i++) {
        const ServiceRequest& other = activeRequests.at(i);
        if (other.urgency == r.urgency &&
            serviceTypeWeight(other.serviceType) == serviceTypeWeight(r.serviceType))
            same++;
    }
    return same;
}

void ServiceRequestManager::printRequestDetails(const ServiceRequest& r) const {
    cout << "Request ID            : " << r.requestID << "\n"
         << "Parcel ID             : " << r.parcelID << "\n"
         << "Recipient             : " << r.recipientName << "\n"
         << "Service Type          : " << serviceTypeToString(r.serviceType) << "\n"
         << "Urgency               : " << urgencyToString(r.urgency) << "\n"
         << "Requested At          : " << r.requestTime << "\n"
         << "Request Status        : " << requestStatusToString(r.status) << "\n";
    if (!r.assignedResource.empty())
        cout << "Assigned Resource     : " << r.assignedResource << "\n";
    if (!r.closedTime.empty())
        cout << "Closed At             : " << r.closedTime << "\n";
    if (!r.remarks.empty())
        cout << "Remarks               : " << r.remarks << "\n";
}

void ServiceRequestManager::printTableHeader() const {
    cout << left << setw(5) << "No." << "| " << setw(7) << "ReqID" << "| "
         << setw(7) << "Parcel" << "| " << setw(18) << "Recipient" << "| "
         << setw(17) << "Service" << "| " << setw(8) << "Urgency" << "| "
         << setw(20) << "Requested At" << "| " << setw(10) << "Resource" << "\n";
    cout << string(118, '-') << "\n";
}

void ServiceRequestManager::printTableRow(const ServiceRequest& r, int rank) const {
    cout << left << setw(5) << rank << "| " << setw(7) << r.requestID << "| "
         << setw(7) << r.parcelID << "| " << setw(18) << r.recipientName << "| "
         << setw(17) << serviceTypeToString(r.serviceType) << "| "
         << setw(8) << urgencyToString(r.urgency) << "| "
         << setw(20) << r.requestTime << "| "
         << setw(10) << (r.assignedResource.empty() ? string("-") : r.assignedResource) << "\n";
}

// ---------------------------------------------------------------------------
//  Integration hook for Task 4 (Activity & Record Management).
//  Task 4 can call its own "record activity" function here so every
//  request creation / completion / cancellation is logged automatically.
// ---------------------------------------------------------------------------
void ServiceRequestManager::logActivity(const ServiceRequest& r, const string& action) const {
    (void)r;
    (void)action;
    // e.g. activityLog.record(r.parcelID, r.requestID, action, currentDateTime());
}

// ---------------------------------------------------------------------------
//  Integration API
// ---------------------------------------------------------------------------
bool ServiceRequestManager::hasActiveRequestForParcel(const string& parcelID) const {
    return activeRequests.indexOfParcel(parcelID) != -1;
}

bool ServiceRequestManager::peekNextRequest(ServiceRequest& out) const {
    if (activeRequests.isEmpty()) return false;
    out = activeRequests.peek();
    return true;
}

bool ServiceRequestManager::getActiveRequest(const string& requestID, ServiceRequest& out) const {
    int index = activeRequests.indexOfRequest(requestID);
    if (index == -1) return false;
    out = activeRequests.at(index);
    return true;
}

// Used by Task 3 after a counter / courier is allocated to a request
bool ServiceRequestManager::setAssignedResource(const string& requestID, const string& resourceID) {
    int index = activeRequests.indexOfRequest(requestID);
    if (index == -1) return false;
    activeRequests.at(index).assignedResource = resourceID;   // not a priority key, heap stays valid
    return true;
}

int ServiceRequestManager::activeCount() const {
    return activeRequests.size();
}
