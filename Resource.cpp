
#include "Resource.h"
#include <iomanip>
#include <limits>

// Constructor
ResourceManager::ResourceManager() {
    resourceCount = 0;
}

// Convert ResourceType into readable text
string ResourceManager::getResourceTypeName(ResourceType type) const {
    if (type == COUNTER) {
        return "Collection Counter";
    }
    else {
        return "Delivery Personnel";
    }
}

// Convert ResourceStatus into readable text
string ResourceManager::getResourceStatusName(ResourceStatus status) const {
    if (status == AVAILABLE) {
        return "Available";
    }
    else if (status == OCCUPIED) {
        return "Occupied";
    }
    else {
        return "Unavailable";
    }
}

// Linear Search: find Resource ID
int ResourceManager::findResourceIndex(
    const string& resourceID) const {

    for (int i = 0; i < resourceCount; i++) {
        if (resources[i].resourceID == resourceID) {
            return i;
        }
    }

    return -1;
}

// Linear Search: find an available resource of a specific type
int ResourceManager::findAvailableResourceIndex(
    ResourceType type) const {

    for (int i = 0; i < resourceCount; i++) {
        if (resources[i].type == type &&
            resources[i].status == AVAILABLE) {
            return i;
        }
    }

    return -1;
}

// Display one resource
void ResourceManager::displayResource(
    const Resource& resource) const {

    cout << "\nResource ID       : " << resource.resourceID;
    cout << "\nResource Type     : "
         << getResourceTypeName(resource.type);

    cout << "\nCurrent Status    : "
         << getResourceStatusName(resource.status);

    if (resource.assignedRequestID.empty()) {
        cout << "\nAssigned Request  : None";
    }
    else {
        cout << "\nAssigned Request  : "
             << resource.assignedRequestID;
    }

    cout << "\n-----------------------------------\n";
}

// Register a new resource
void ResourceManager::registerResource() {

    if (resourceCount >= MAX_RESOURCES) {
        cout << "\nError: Resource storage is full.\n";
        return;
    }

    string resourceID;
    int typeChoice;

    cout << "\n========== REGISTER RESOURCE ==========\n";

    cout << "Enter Resource ID (e.g. C001 / D001): ";
    getline(cin, resourceID);

    if (resourceID.empty()) {
        cout << "\nError: Resource ID cannot be empty.\n";
        return;
    }

    // Check duplicate Resource ID
    if (findResourceIndex(resourceID) != -1) {
        cout << "\nError: Resource ID already exists.\n";
        return;
    }

    cout << "\nSelect Resource Type:\n";
    cout << "1. Collection Counter\n";
    cout << "2. Delivery Personnel\n";
    cout << "Enter choice: ";

    if (!(cin >> typeChoice)) {
        cout << "\nInvalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (typeChoice != 1 && typeChoice != 2) {
        cout << "\nError: Invalid resource type.\n";
        return;
    }

    ResourceType selectedType;

    if (typeChoice == 1) {
        selectedType = COUNTER;

        if (resourceID[0] != 'C' && resourceID[0] != 'c') {
            cout << "\nError: Collection Counter ID should start with C.\n";
            return;
        }
    }
    else {
        selectedType = DELIVERY_PERSONNEL;

        if (resourceID[0] != 'D' && resourceID[0] != 'd') {
            cout << "\nError: Delivery Personnel ID should start with D.\n";
            return;
        }
    }

    // Insert resource into the next available array position
    resources[resourceCount].resourceID = resourceID;
    resources[resourceCount].type = selectedType;
    resources[resourceCount].status = AVAILABLE;
    resources[resourceCount].assignedRequestID = "";

    resourceCount++;

    cout << "\nResource registered successfully!\n";
}

// Display all resources
void ResourceManager::displayResources() const {

    cout << "\n========== RESOURCE AVAILABILITY ==========\n";

    if (resourceCount == 0) {
        cout << "\nNo resources have been registered.\n";
        return;
    }

    cout << left
         << setw(15) << "Resource ID"
         << setw(25) << "Resource Type"
         << setw(18) << "Status"
         << setw(20) << "Request ID"
         << "\n";

    cout << string(78, '-') << "\n";

    for (int i = 0; i < resourceCount; i++) {

        string requestID = resources[i].assignedRequestID;

        if (requestID.empty()) {
            requestID = "None";
        }

        cout << left
             << setw(15) << resources[i].resourceID
             << setw(25) << getResourceTypeName(resources[i].type)
             << setw(18) << getResourceStatusName(resources[i].status)
             << setw(20) << requestID
             << "\n";
    }

    cout << "\nTotal Resources: " << resourceCount << "\n";
}

// Search for a resource
void ResourceManager::searchResource() const {

    string resourceID;

    cout << "\n========== SEARCH RESOURCE ==========\n";
    cout << "Enter Resource ID: ";
    getline(cin, resourceID);

    int index = findResourceIndex(resourceID);

    if (index == -1) {
        cout << "\nError: Resource ID not found.\n";
        return;
    }

    cout << "\nResource found:\n";
    displayResource(resources[index]);
}

// Assign a resource to an active Service Request
void ResourceManager::assignResource(
    ServiceRequestManager& requestManager) {

    string requestID;
    string resourceID;

    ServiceRequest request;

    cout << "\n========== ASSIGN RESOURCE ==========\n";

    cout << "Enter Request ID: ";
    getline(cin, requestID);

    // Check whether the request exists and is active
    if (!requestManager.getActiveRequest(requestID, request)) {
        cout << "\nError: Active Service Request not found.\n";
        return;
    }

    // Prevent duplicate active assignment
    if (!request.assignedResource.empty()) {
        cout << "\nError: This request is already assigned to Resource "
             << request.assignedResource << ".\n";
        return;
    }

    // Determine the required resource type
    ResourceType requiredType;

    if (request.serviceType == SVC_COLLECTION) {
        requiredType = COUNTER;
    }
    else if (request.serviceType == SVC_DELIVERY ||
             request.serviceType == SVC_REDELIVERY) {
        requiredType = DELIVERY_PERSONNEL;
    }
    else {
        cout << "\nNo matching resource type is configured for this "
             << "service request.\n";
        cout << "Special Handling and Return are not supported by "
             << "the current resource allocation rules.\n";
        return;
    }

    // Check whether a suitable available resource exists
    if (findAvailableResourceIndex(requiredType) == -1) {
        cout << "\nError: No suitable available resource.\n";
        cout << "Required Type: "
             << getResourceTypeName(requiredType) << "\n";
        return;
    }

    cout << "\nSuitable Available Resources:\n";

    for (int i = 0; i < resourceCount; i++) {
        if (resources[i].type == requiredType &&
            resources[i].status == AVAILABLE) {

            cout << "- " << resources[i].resourceID << "\n";
        }
    }

    cout << "\nEnter Resource ID to assign: ";
    getline(cin, resourceID);

    int index = findResourceIndex(resourceID);

    // Check Resource ID
    if (index == -1) {
        cout << "\nError: Resource ID not found.\n";
        return;
    }

    // Check resource type
    if (resources[index].type != requiredType) {
        cout << "\nError: This resource is not suitable for the request.\n";
        return;
    }

    // Check resource availability
    if (resources[index].status != AVAILABLE) {
        cout << "\nError: This resource is not available.\n";
        return;
    }

    // Update Task 2 request information
    if (!requestManager.setAssignedResource(requestID, resourceID)) {
        cout << "\nError: Unable to update Service Request assignment.\n";
        return;
    }

    // Update Task 3 resource information
    resources[index].status = OCCUPIED;
    resources[index].assignedRequestID = requestID;

    cout << "\nResource assigned successfully!\n";
    cout << "Request ID  : " << requestID << "\n";
    cout << "Resource ID : " << resourceID << "\n";
    cout << "Status      : Occupied\n";
}

// Update resource status
void ResourceManager::updateResourceStatus() {

    string resourceID;
    int index;
    int choice;

    cout << "\n========== UPDATE RESOURCE STATUS ==========\n";

    cout << "Enter Resource ID: ";
    getline(cin, resourceID);

    index = findResourceIndex(resourceID);

    if (index == -1) {
        cout << "\nError: Resource ID not found.\n";
        return;
    }

    cout << "\nCurrent Status: "
         << getResourceStatusName(resources[index].status) << "\n";

    cout << "\nSelect New Status:\n";
    cout << "1. Available\n";
    cout << "2. Unavailable\n";
    cout << "Enter choice: ";

    if (!(cin >> choice)) {
        cout << "\nInvalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (choice != 1 && choice != 2) {
        cout << "\nError: Invalid status selection.\n";
        return;
    }

    // A resource with an active assignment cannot be made available directly
    if (!resources[index].assignedRequestID.empty()) {

        if (choice == 1) {
            cout << "\nError: This resource still has an active assignment.\n";
            cout << "Please release the assignment first.\n";
            return;
        }

        // Allow an occupied resource to become unavailable
        // while keeping its current assignment
        resources[index].status = UNAVAILABLE;

        cout << "\nResource status updated to Unavailable.\n";
        cout << "The current assignment has been retained.\n";
        return;
    }

    if (choice == 1) {
        resources[index].status = AVAILABLE;
    }
    else {
        resources[index].status = UNAVAILABLE;
    }

    cout << "\nResource status updated successfully!\n";
}

// Release a resource from its assigned request
void ResourceManager::releaseResource(
    ServiceRequestManager& requestManager) {

    string resourceID;

    cout << "\n========== RELEASE RESOURCE ==========\n";
    cout << "Enter Resource ID: ";
    getline(cin, resourceID);

    int index = findResourceIndex(resourceID);

    if (index == -1) {
        cout << "\nError: Resource ID not found.\n";
        return;
    }

    if (resources[index].assignedRequestID.empty()) {
        cout << "\nError: This resource has no assignment to release.\n";
        return;
    }

    string requestID = resources[index].assignedRequestID;

    ServiceRequest request;

    // If the request is still active, clear its assigned Resource ID
    if (requestManager.getActiveRequest(requestID, request)) {

        if (request.assignedResource != resourceID) {
            cout << "\nError: Assignment information is inconsistent.\n";
            cout << "Please synchronise the resources before releasing.\n";
            return;
        }

        if (!requestManager.setAssignedResource(requestID, "")) {
            cout << "\nError: Unable to clear Service Request assignment.\n";
            return;
        }
    }

    // Clear local assignment information
    resources[index].assignedRequestID = "";

    // If the resource was marked unavailable, keep it unavailable
    // Otherwise, make it available again
    if (resources[index].status == OCCUPIED) {
        resources[index].status = AVAILABLE;
    }

    cout << "\nResource released successfully!\n";
    cout << "Request ID: " << requestID << "\n";
    cout << "Resource Status: "
         << getResourceStatusName(resources[index].status) << "\n";
}

// Synchronise Task 3 resources with Task 2 active requests
void ResourceManager::synchronizeResources(
    ServiceRequestManager& requestManager) {

    for (int i = 0; i < resourceCount; i++) {

        if (resources[i].assignedRequestID.empty()) {
            continue;
        }

        string requestID = resources[i].assignedRequestID;

        ServiceRequest request;

        // Request no longer exists in the active request structure
        if (!requestManager.getActiveRequest(requestID, request)) {

            resources[i].assignedRequestID = "";

            if (resources[i].status == OCCUPIED) {
                resources[i].status = AVAILABLE;
            }

            continue;
        }

        // Check whether both modules still contain matching assignment data
        if (request.assignedResource != resources[i].resourceID) {

            resources[i].assignedRequestID = "";

            if (resources[i].status == OCCUPIED) {
                resources[i].status = AVAILABLE;
            }
        }
    }
}

// Main Task 3 menu
void ResourceManager::runMenu(
    ServiceRequestManager& requestManager) {

    int choice;

    do {
        // Synchronise before showing the menu
        synchronizeResources(requestManager);

        cout << "\n============================================\n";
        cout << " COLLECTION COUNTER & DELIVERY RESOURCE\n";
        cout << "============================================\n";

        cout << "1. Register New Resource\n";
        cout << "2. Display All Resources\n";
        cout << "3. Search Resource\n";
        cout << "4. Assign Resource to Service Request\n";
        cout << "5. Update Resource Status\n";
        cout << "6. Release Resource\n";
        cout << "7. Synchronize Resource Assignments\n";
        cout << "0. Back to Main Menu\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {

            case 1:
                registerResource();
                break;

            case 2:
                displayResources();
                break;

            case 3:
                searchResource();
                break;

            case 4:
                assignResource(requestManager);
                break;

            case 5:
                updateResourceStatus();
                break;

            case 6:
                releaseResource(requestManager);
                break;

            case 7:
                synchronizeResources(requestManager);
                cout << "\nResource assignments synchronised.\n";
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid menu choice. Please try again.\n";
        }

    } while (choice != 0);
}
