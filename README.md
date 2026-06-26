# Restaurant Management Application

A simple restaurant management project with a C-based console application and a basic website frontend.

## Features

- User authentication and access control
- Menu management
- Customer management
- Order handling
- Billing and invoicing
- Reservation management
- Reporting and export support
- A simple website with pages for the menu, reservations, dashboard, and contact

## Project Highlights

- Built as a beginner-friendly C application with a modular structure
- Uses separate modules for authentication, billing, customers, menu, orders, reservations, and reports
- Includes a lightweight frontend for browsing restaurant information and interacting with booking-related features
- Stores and retrieves data through local files, making the system simple to understand and run

## File Operations

The project uses local JSON and text-based files to store important restaurant data. These files help manage:

- Menu items
- Customer information
- Orders and billing records
- Reservations
- Reports and exported data

This makes the application easy to test and demonstrates basic file handling concepts in C and web-based data access.

## Project Structure

- `c_app/` - C application source files and headers
- `website/` - HTML, CSS, and JavaScript frontend files
- `c_app/data/` - data files used by the C application
- `website/data/` - JSON files used by the website frontend

## How to Run the C Application

Open a terminal in the project root folder and run:

```bash
gcc c_app/main.c c_app/src/*.c -Ic_app/include -o restaurant.exe
restaurant.exe
```

## Website

Open the files in the `website/` folder in a browser to view the frontend.
