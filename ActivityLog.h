#ifndef ACTIVITYLOG_H
#define ACTIVITYLOG_H

/*
 * ============================================================================
 *  Task 4 - Parcel Activity & Record Management Module
 * ============================================================================
 *  What this module does:
 *     It keeps a running "audit trail" (history log) of everything that
 *     happens in the parcel system - parcels being registered, status
 *     changes, service requests being created / completed, and any manual
 *     note the staff wants to write down.
 *
 *  Data structure : STACK (LIFO - Last In, First Out)
 *                   implemented with a singly linked list where the TOP of
 *                   the stack is the head node.
 *
 *  This matches Lecture 9 (Stacks):
 *     - push()  : add a new activity on top (insert at head)   O(1)
 *     - pop()   : remove the most recent activity (delete head) O(1)
 *     - top()   : look at the most recent activity (peek head)  O(1)
 *
 *  Why a stack fits activity logs:
 *     People usually want to see "what just happened" first, so the newest
 *     record belongs on top. Popping the top record also gives a simple
 *     "undo / remove a mistaken entry" feature.
 * ============================================================================
 */

#include <string>
#include "Parcel.h"
using namespace std;

// ---------------------------------------------------------------------------
// One single activity record
// ---------------------------------------------------------------------------
struct ActivityRecord {
    string logID;        // e.g. A0001 (auto-generated, unique)
    string timestamp;    // when the activity happened
    string parcelID;     // which parcel it relates to ("SYSTEM" for general events)
    string action;       // short label, e.g. "REGISTERED", "STATUS CHANGE"
    string detail;       // longer human description of what happened
};

// ---------------------------------------------------------------------------
// Stack node - each node remembers the activity below it (older activity)
// ---------------------------------------------------------------------------
struct ActivityNode {
    ActivityRecord data;
    ActivityNode* below;   // the next item deeper in the stack
};

// ---------------------------------------------------------------------------
// Module controller
// ---------------------------------------------------------------------------
class ActivityLogManager {
public:
    ActivityLogManager();
    ~ActivityLogManager();

    // Sub-menu called from main.cpp
    void runMenu(Parcel* parcelHead);

    // ---- Public API so other modules can log events automatically ----
    // Example of how ServiceRequest.cpp can use the existing logActivity()
    // stub:  activityManager.record(r.parcelID, "REQUEST CREATED",
    //                               "Request " + r.requestID + " created");
    void record(const string& parcelID, const string& action,
                const string& detail);

    int totalActivities() const;

private:
    ActivityNode* topNode;   // TOP of the stack (most recent activity)
    int count;               // how many records are currently in the stack
    int logCounter;          // used to generate A0001, A0002, ...

    // ---- Stack operations (as taught in Lecture 9) ----
    void push(const ActivityRecord& rec);     // put on top
    bool pop(ActivityRecord& out);           // take the top off
    bool peek(ActivityRecord& out) const;    // look at the top, keep it

    // ---- Menu actions ----
    void recordManualActivity(Parcel* head);
    void viewTopActivity() const;
    void undoLastActivity();
    void viewAllHistory() const;
    void searchByParcel() const;
    void showSummary() const;
    void showStackStructure() const;

    // ---- Small helpers ----
    string generateLogID();
    void printRecordLine(const ActivityRecord& r, int depth) const;
};

#endif
