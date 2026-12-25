# Smart Campus Parcel Collection and Delivery Management System

## Project Overview

The Smart Campus Parcel Collection and Delivery Management System is a C++ console-based application developed as an academic group project.

The system is designed to manage campus parcel operations, including parcel registration, status tracking, service request processing, resource allocation, activity logging, and parcel organisation.

It demonstrates the practical application of data structures and algorithms to solve parcel management problems.

## Features

- **Parcel Management:** Register, update, search, display, and remove parcel records.
- **Parcel Processing:** Sort and route incoming parcels based on their required actions.
- **Status Management:** Update parcel statuses with validation of status transitions.
- **Service Request Management:** Create, prioritise, process, cancel, and track service requests.
- **Resource Management:** Register and manage collection counters and delivery personnel.
- **Activity Logging:** Record, search, display, and manage parcel activity history.
- **Parcel Organisation:** Organise and search parcel records using a Binary Search Tree.

## Data Structures and Algorithms

- **Singly Linked List:** Stores and manages parcel records.
- **Binary Max-Heap:** Implements a priority queue for service requests.
- **Singly Linked List:** Maintains closed service request history.
- **Stack:** Manages parcel activity records using LIFO operations.
- **Binary Search Tree (BST):** Organises parcel records and supports searching and sorted display.
- **Linear Search:** Locates resources by resource ID.

### Service Request Priority Rules

Service requests are prioritised based on:

1. Urgency level (Urgent > High > Normal).
2. Service type weight.
3. Request creation sequence (FIFO).

## Technologies Used

- C++
- C++11
- Code::Blocks
- GCC Compiler

## Learning Outcomes

Through this project, I gained practical experience in:

- Implementing fundamental data structures from scratch.
- Applying priority queue operations using a binary max-heap.
- Managing dynamic memory using pointers and linked lists.
- Implementing searching, sorting, and record management operations.
- Applying data structure concepts to a real-world campus management scenario.
- Collaborating with team members on a multi-module C++ application.

## Project Status

Completed as an academic group project. All project tests were completed successfully.

