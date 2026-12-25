/*
 * ============================================================================
 *  Task 4 - Parcel Activity & Record Management Module
 *  Implementation file
 * ============================================================================
 */
#include "ActivityLog.h"
#include "ServiceRequest.h"   // reuse findParcelByID() for parcel lookup
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cctype>
using namespace std;

// ============================================================================
//  Small input / string helpers (local to this file, same style as Task 2)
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

static bool sameText(const string& a, const string& b) {
    return toUpperStr(trim(a)) == toUpperStr(trim(b));
}

static string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) return "";
    return trim(line);
}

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
//  Constructor / destructor
// ============================================================================
ActivityLogManager::ActivityLogManager()
    : topNode(nullptr), count(0), logCounter(0) {}

ActivityLogManager::~ActivityLogManager() {
    // free every node in the stack (pop until empty)
    ActivityRecord dummy;
    while (pop(dummy)) {
        // nodes are already deleted by pop()
    }
}

// ============================================================================
//  STACK OPERATIONS  (Lecture 9)
// ============================================================================

// push: put a new record on TOP of the stack (insert at head)
void ActivityLogManager::push(const ActivityRecord& rec) {
    ActivityNode* node = new ActivityNode;
    node->data = rec;
    node->below = topNode;   // new node sits on top of the old top
    topNode = node;
    count++;
}

// pop: remove the TOP record and hand it back
bool ActivityLogManager::pop(ActivityRecord& out) {
    if (topNode == nullptr) return false;        // stack underflow
    ActivityNode* oldTop = topNode;
    out = oldTop->data;
    topNode = oldTop->below;                      // the one below becomes top
    delete oldTop;
    count--;
    return true;
}

// peek: look at the TOP record without removing it
bool ActivityLogManager::peek(ActivityRecord& out) const {
    if (topNode == nullptr) return false;
    out = topNode->data;
    return true;
}

int ActivityLogManager::totalActivities() const {
    return count;
}

// Generate the next log ID, e.g. A0001
string ActivityLogManager::generateLogID() {
    logCounter++;
    stringstream ss;
    ss << "A" << setfill('0') << setw(4) << logCounter;
    return ss.str();
}

// ----------------------------------------------------------------------------
//  The one public entry point - any module can call record() to log an event
// ----------------------------------------------------------------------------
void ActivityLogManager::record(const string& parcelID,
                                const string& action,
                                const string& detail) {
    ActivityRecord r;
    r.logID     = generateLogID();
    r.timestamp = currentDateTime();
    r.parcelID  = parcelID.empty() ? string("SYSTEM") : parcelID;
    r.action    = action;
    r.detail    = detail;
    push(r);
}

// ============================================================================
//  MENU
// ============================================================================
void ActivityLogManager::runMenu(Parcel* parcelHead) {
    cin.ignore(1000, '\n');   // clear newline left by "cin >> choice" in main

    while (true) {
        cout << "\n========== PARCEL ACTIVITY & RECORD MANAGEMENT (Task 4) ==========\n";
        cout << "Total activity records: " << count << "\n";
        cout << "1. Record a New Activity\n";
        cout << "2. View Most Recent Activity (top of stack)\n";
        cout << "3. Undo / Remove Last Activity (pop)\n";
        cout << "4. View Full Activity History (newest first)\n";
        cout << "5. Search Activities by Parcel ID\n";
        cout << "6. Activity Summary / Statistics\n";
        cout << "7. Show Stack Structure (internal view)\n";
        cout << "0. Back to Main Menu\n";

        int choice = readInt("Enter your choice: ");
        if (!cin) return;

        switch (choice) {
            case 1: recordManualActivity(parcelHead);  break;
            case 2: viewTopActivity();                 break;
            case 3: undoLastActivity();                break;
            case 4: viewAllHistory();                 break;
            case 5: searchByParcel();                  break;
            case 6: showSummary();                    break;
            case 7: showStackStructure();             break;
            case 0: return;
            default: cout << "Invalid option! Please enter a number from 0 to 7.\n";
        }
    }
}

// ----------------------------------------------------------------------------
//  1. Manually log an activity (staff writes a note about something that happened)
// ----------------------------------------------------------------------------
void ActivityLogManager::recordManualActivity(Parcel* head) {
    cout << "\n------------- RECORD NEW ACTIVITY -------------\n";

    // Which parcel is this about?
    string parcelID;
    if (head == nullptr) {
        cout << "No parcels registered yet. This will be logged as a SYSTEM event.\n";
        parcelID = "SYSTEM";
    } else {
        parcelID = toUpperStr(readLine("Parcel ID (e.g. P0001), or press Enter for SYSTEM event: "));
        if (parcelID.empty()) {
            parcelID = "SYSTEM";
        } else {
            Parcel* parcel = findParcelByID(head, parcelID);
            if (parcel == nullptr) {
                cout << "Note: Parcel ID [" << parcelID
                     << "] is not in the system - it will still be logged.\n";
            }
        }
    }

    // Action type
    cout << "Action type:\n"
         << "  1. Status Update\n"
         << "  2. Service Request\n"
         << "  3. Collection / Delivery\n"
         << "  4. Staff Note\n"
         << "  5. Other\n";
    int typeChoice = readInt("Choose action type (1-5): ");
    string action;
    switch (typeChoice) {
        case 1: action = "STATUS UPDATE";   break;
        case 2: action = "SERVICE REQUEST"; break;
        case 3: action = "COLLECTION";     break;
        case 4: action = "STAFF NOTE";      break;
        case 5: action = "OTHER";          break;
        default:
            cout << "Invalid action type. Cancelled.\n";
            return;
    }

    string detail = readLine("Describe what happened: ");
    if (detail.empty()) {
        cout << "Error: Description cannot be empty.\n";
        return;
    }

    record(parcelID, action, detail);

    // show the ID of the record we just pushed (it is now on top)
    ActivityRecord latest;
    peek(latest);
    cout << "Success: Activity " << latest.logID
         << " recorded. (Stack size now: " << count << ")\n";
}

// ----------------------------------------------------------------------------
//  2. View the most recent activity (top / peek)
// ----------------------------------------------------------------------------
void ActivityLogManager::viewTopActivity() const {
    cout << "\n------------- MOST RECENT ACTIVITY (TOP OF STACK) -------------\n";
    ActivityRecord r;
    if (!peek(r)) {
        cout << "The activity stack is empty. Nothing has been logged yet.\n";
        return;
    }
    printRecordLine(r, 1);
    cout << "\n(This record is still kept on the stack - use option 3 to remove it.)\n";
}

// ----------------------------------------------------------------------------
//  3. Pop the top record off the stack (undo a mistaken entry)
// ----------------------------------------------------------------------------
void ActivityLogManager::undoLastActivity() {
    cout << "\n------------- UNDO / REMOVE LAST ACTIVITY -------------\n";
    ActivityRecord r;
    if (!pop(r)) {
        cout << "The activity stack is empty. Nothing to remove.\n";
        return;
    }

    cout << "About to remove the most recent record:\n";
    printRecordLine(r, 1);

    if (!readYesNo("\nAre you sure you want to remove this record? (Y/N): ")) {
        // put it back on top so the data is not lost
        push(r);
        cout << "Cancelled. Record " << r.logID << " is kept.\n";
    } else {
        cout << "Record " << r.logID << " has been removed. (Stack size now: "
             << count << ")\n";
    }
}

// ----------------------------------------------------------------------------
//  4. Traverse the whole stack from TOP to BOTTOM (newest first)
// ----------------------------------------------------------------------------
void ActivityLogManager::viewAllHistory() const {
    cout << "\n------------- FULL ACTIVITY HISTORY (newest first) -------------\n";
    if (topNode == nullptr) {
        cout << "No activity records yet.\n";
        return;
    }

    cout << left << setw(7) << "Depth" << setw(8) << "LogID" << setw(20)
         << "Timestamp" << setw(10) << "Parcel" << setw(18) << "Action"
         << "Detail\n";
    cout << string(100, '-') << "\n";

    int depth = 1;
    ActivityNode* cur = topNode;
    while (cur != nullptr) {
        const ActivityRecord& r = cur->data;
        cout << left << setw(7) << depth
             << setw(8) << r.logID
             << setw(20) << r.timestamp
             << setw(10) << r.parcelID
             << setw(18) << r.action
             << r.detail << "\n";
        cur = cur->below;
        depth++;
    }
    cout << string(100, '-') << "\n";
    cout << "Total: " << count << " record(s). Depth 1 = most recent.\n";
}

// ----------------------------------------------------------------------------
//  5. Search all activities linked to one Parcel ID
// ----------------------------------------------------------------------------
void ActivityLogManager::searchByParcel() const {
    cout << "\n------------- SEARCH ACTIVITIES BY PARCEL ID -------------\n";
    if (topNode == nullptr) {
        cout << "No activity records yet.\n";
        return;
    }
    string key = toUpperStr(readLine("Enter Parcel ID (e.g. P0001): "));
    if (key.empty()) {
        cout << "Error: Parcel ID cannot be empty.\n";
        return;
    }

    cout << "\nActivities for [" << key << "]:\n";
    cout << left << setw(8) << "LogID" << setw(20) << "Timestamp"
         << setw(18) << "Action" << "Detail\n";
    cout << string(90, '-') << "\n";

    int found = 0;
    ActivityNode* cur = topNode;
    while (cur != nullptr) {
        if (sameText(cur->data.parcelID, key)) {
            const ActivityRecord& r = cur->data;
            cout << left << setw(8) << r.logID
                 << setw(20) << r.timestamp
                 << setw(18) << r.action
                 << r.detail << "\n";
            found++;
        }
        cur = cur->below;
    }

    if (found == 0)
        cout << "(none)\n";
    else
        cout << "\nFound " << found << " activity record(s) for " << key << ".\n";
}

// ----------------------------------------------------------------------------
//  6. Simple statistics: how many of each action type
// ----------------------------------------------------------------------------
void ActivityLogManager::showSummary() const {
    cout << "\n------------- ACTIVITY SUMMARY -------------\n";
    if (topNode == nullptr) {
        cout << "No activity records yet.\n";
        return;
    }

    int statusUpdates = 0, serviceReqs = 0, collections = 0;
    int staffNotes = 0, others = 0;
    int systemEvents = 0;

    ActivityNode* cur = topNode;
    while (cur != nullptr) {
        const ActivityRecord& r = cur->data;
        if (sameText(r.action, "STATUS UPDATE"))   statusUpdates++;
        else if (sameText(r.action, "SERVICE REQUEST")) serviceReqs++;
        else if (sameText(r.action, "COLLECTION"))  collections++;
        else if (sameText(r.action, "STAFF NOTE"))   staffNotes++;
        else                                        others++;

        if (sameText(r.parcelID, "SYSTEM")) systemEvents++;
        cur = cur->below;
    }

    cout << "Total records in stack : " << count << "\n";
    cout << "Status updates         : " << statusUpdates << "\n";
    cout << "Service requests       : " << serviceReqs << "\n";
    cout << "Collection / delivery  : " << collections << "\n";
    cout << "Staff notes            : " << staffNotes << "\n";
    cout << "Other / uncategorised : " << others << "\n";
    cout << "General (SYSTEM) events: " << systemEvents << "\n";
}

// ----------------------------------------------------------------------------
//  7. Show the raw stack - good for explaining the data structure
// ----------------------------------------------------------------------------
void ActivityLogManager::showStackStructure() const {
    cout << "\------------- STACK STRUCTURE (top -> bottom) -------------\n";
    if (topNode == nullptr) {
        cout << "Stack is empty (top = NULL).\n";
        return;
    }

    cout << "TOP (head) -> ";
    ActivityNode* cur = topNode;
    int depth = 1;
    while (cur != nullptr) {
        cout << "[" << cur->data.logID << "]";
        if (cur->below != nullptr) cout << " -> ";
        cur = cur->below;
        depth++;
    }
    cout << " -> NULL (bottom)\n\n";

    cout << "Stack size (count) : " << count << "\n";
    cout << "Top node holds     : " << topNode->data.logID
         << " (" << topNode->data.timestamp << ")\n";
    cout << "Push adds on the left (new head).\n";
    cout << "Pop removes from the left (current head).\n";
}

// ----------------------------------------------------------------------------
//  Print one record nicely
// ----------------------------------------------------------------------------
void ActivityLogManager::printRecordLine(const ActivityRecord& r, int depth) const {
    (void)depth;
    cout << "Log ID       : " << r.logID << "\n"
         << "Timestamp    : " << r.timestamp << "\n"
         << "Parcel ID    : " << r.parcelID << "\n"
         << "Action       : " << r.action << "\n"
         << "Detail       : " << r.detail << "\n";
}
