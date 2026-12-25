
# Clinic Queue App

A console-based clinic token and queue management system built in C++.

## Features

- Doctor panel to open and close shifts
- Patient panel to book tokens
- Live queue status with currently serving token
- Call next patient and skip patient options
- Data is saved to a file, so the queue is restored when the app restarts

## How to Run

Compile the program:

    g++ main.cpp -o clinic

Run it:

    ./clinic

On Windows, run `clinic.exe` instead.

## Tech Used

- C++
- File handling for data storage