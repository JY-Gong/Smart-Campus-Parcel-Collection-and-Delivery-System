
#ifndef RESOURCE_H
#define RESOURCE_H

#include <iostream>
#include <string>
#include "ServiceRequest.h"

using namespace std;

// Resource types
enum ResourceType {
    COUNTER,
    DELIVERY_PERSONNEL
};

// Resource statuses
enum ResourceStatus {
    AVAILABLE,
    OCCUPIED,
    UNAVAILABLE
};

// Resource record
struct Resource {
    string resourceID;
    ResourceType type;
    ResourceStatus status;
    string assignedRequestID;
};

class ResourceManager {
private:
    static const int MAX_RESOURCES = 100;

    Resource resources[MAX_RESOURCES];
    int resourceCount;

    // Search for a resource using Linear Search
    int findResourceIndex(const string& resourceID) const;

    // Find the first available resource of a particular type
    int findAvailableResourceIndex(ResourceType type) const;

    // Convert resource information into readable text
    string getResourceTypeName(ResourceType type) const;
    string getResourceStatusName(ResourceStatus status) const;

    // Display one resource's information
    void displayResource(const Resource& resource) const;

    // Synchronise resource assignments with Task 2
    void synchronizeResources(ServiceRequestManager& requestManager);

    // Individual operations
    void registerResource();
    void displayResources() const;
    void searchResource() const;
    void assignResource(ServiceRequestManager& requestManager);
    void updateResourceStatus();
    void releaseResource(ServiceRequestManager& requestManager);

public:
    ResourceManager();

    // Display the Task 3 menu
    void runMenu(ServiceRequestManager& requestManager);
};

#endif
