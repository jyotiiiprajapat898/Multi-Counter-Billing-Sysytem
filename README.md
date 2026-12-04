# Multi-Counter Billing Queue System

## About the Project
The **Multi-Counter Billing Queue System** is a simple C language project that manages customers in a billing system using multiple counters.

It helps organize customers in a waiting list and distribute them among three billing counters. The project demonstrates the use of Queue, Deque, and Circular Queue data structures.

## Features
- Add customers at the front or rear of the waiting list.
- Send customers from the front or rear to a billing counter.
- Manage three billing counters.
- Serve customers in FIFO order at each counter.
- Display the waiting list.
- Display customers at all billing counters.
- Assign customers to available counters automatically.

## Data Structures Used

### 1. Queue
Queue follows the **FIFO (First In, First Out)** principle. Customers at each billing counter are served in the order they arrive.

### 2. Deque
Deque stands for Double Ended Queue. It allows customers to be added or removed from both the front and rear of the waiting list.

### 3. Circular Queue
Circular Queue is used to manage the three billing counters. It reuses available positions in the queue and helps manage customers efficiently.

## Technologies Used
- Programming Language: C
- Concepts: Data Structures
- Editor: Visual Studio Code
- Version Control: Git and GitHub

## How to Run the Project

**Step 1: Clone the repository**
```bash
git clone YOUR_REPOSITORY_LINK
```

**Step 2: Open the project folder**
```bash
cd "Billing System"
```

**Step 3: Compile the C program**
```bash
gcc main.c -o billing
```

**Step 4: Run the program**

For Windows:
```bash
./billing.exe
```

For Linux/macOS:
```bash
./billing
```

## Menu Options

| Option | Description |
|---|---|
| 1 | Add Customer at Rear |
| 2 | Add Customer at Front |
| 3 | Send Front Customer to Counter |
| 4 | Send Rear Customer to Counter |
| 5 | Serve Customer |
| 6 | Display Waiting List |
| 7 | Display All Counters |
| 0 | Exit |

## Project Objective
The main objective of this project is to understand and implement Queue, Deque, and Circular Queue concepts in a practical billing counter management system.

## Future Improvements
- Add actual bill calculation.
- Add product and price details.
- Generate customer receipts.
- Store customer records.

## Author
Created as a C language Data Structures project.

---

**Note:** This project currently focuses on customer queue management. Actual product billing and payment calculation are not included.
