# Maritime Fleet and Journey Management System (C)

## Overview
This project is a console-based maritime management system developed in **C** (Microsoft Visual Studio).  
The system manages a maritime company, its fleet, ports, sea journeys, travelers, tickets, cabins, luggage, meals, and crew members.  
All data can be **loaded from** and **saved to** a **binary file** using a custom serialization format.

The system supports adding new entities, displaying data, sorting journeys, searching journeys, updating crew details, and computing luggage weight per traveler.

---

## Key Features
- Manage a **Maritime Company** with:
  - Ships (fleet)
  - Journeys (voyages)
  - Current journey sorting type
- Ship management:
  - Cabins, travelers, crew members
- Journey management:
  - Source/destination harbors, departure date, tickets
- Traveler management:
  - Ticket association, meal selection, luggage list
- Harbor management:
  - Harbors stored in a linked list (via HarborManager)
- Core operations:
  - Load system from file (text or binary)
  - Save system to file (text or binary)
  - Add new components (ship, journey, travelers, crew, etc.)
  - Display full system / display sub-components
  - Sort journeys (e.g., by date / source / destination)
  - Search journeys (by source/destination/date)
  - Remove traveler from a journey (by traveler ID)
  - Calculate total luggage weight for a traveler
  - Update crew member details (by crew member ID)

---

## Main Data Structures
### 1) MaritimeCompany
Represents the company: company name, list of ships, list of journeys, and current journey sort type.

### 2) Ship
Represents a ship: serial number, cabins, travelers, and crew members.

### 3) HarborManager / Harbor
Represents harbor administration and the linked list of harbors.
A harbor contains name, country, code, and location coordinates.

### 4) Journey
Represents a voyage: ship, source harbor code, destination harbor code, departure date, and a list of tickets.

### 5) Traveler
Represents a traveler: ID, age, name, luggage list, assigned ticket, and meal selection.

### 6) Ticket
Represents a ticket: ticket number, journey reference, traveler reference, cabin number, and ticket price.

### 7) Cabin
Represents a cabin: cabin number, reserved status, travelers in the cabin, and luggage stored in the cabin.

### 8) Luggage
Represents a luggage item: luggage ID, owner traveler, luggage weight, and linked pointers (next/prev).

### 9) Meal
Represents a meal: meal ID, meal type, price, description, and amount.

### 10) Date
Represents a date: day, month, year.

---

## Binary File Persistence (Serialization Format)

### General Rules
- For every `char*` / dynamic string:
  1. Save the string length as `int`
  2. Save the string bytes
- `enum` values are saved as `int`
- Primitive types are saved in their native form (`int`, `double`, etc.)
- Relationships are preserved using IDs / codes (e.g., traveler ID, ship serial number, harbor code).

### Binary File Layout (High-Level)
**MaritimeCompany**
1. Company name (length + string)
2. `shipsCount` (int)

**Ships list**
For each ship:
- `serialNumber` (int)
- `travelersCount` (int)
- Travelers list:
  - `id` (int)
  - `age` (int)
  - `name` (length + string)
  - `luggageCount` (int)
  - Luggage list:
    - luggage `id` (int)
    - luggage `weight` (double)
  - Traveler meal:
    - `mealId` (int)
    - `mealType` (int)
    - `price` (double)
    - `amount` (int)
    - `description` (length + string)

- `cabinsCount` (int)
- Cabins list:
  - `cabinNumber` (int)
  - `isReserved` (int)
  - `luggageCount` (int)
  - `travelersCount` (int)
  - traveler IDs list (each `travelerId` as int)

- `crewMembersCount` (int)
- Crew list:
  - `name` (fixed array)
  - `id` (int)
  - `role` (fixed array)
  - `age` (int)

**Journeys**
1. `journeysCount` (int)
2. Journeys list:
   - journey `id` (int)
   - ship `serialNumber` (int)
   - `sourceHarborCode` (fixed array)
   - `destHarborCode` (fixed array)
   - `date` (Date: day/month/year)
   - `ticketsCount` (int)
   - Tickets list:
     - `ticketNumber` (int)
     - `price` (double)
     - `travelerId` (int)
     - `cabinNumber` (int)

**Company**
- `journeySortType` (int)

> Note: Exact ordering must match the implementation to ensure correct load/save behavior.

---

## Project Structure (Recommended)
Maritime-Management-System/
├── src/ # C source files (.c)

├── include/ # Header files (.h)

├── README.md

├── .gitignore

└── MaritimeSystem.sln


---

## Build Instructions
The project was developed using **Microsoft Visual Studio**.

1. Open the `.sln` file in Visual Studio
2. Build the solution
3. Run the executable from Visual Studio

---

## Usage (Typical Menu Operations)
After running the program, you can typically:
- Load data from a text/binary file (only once per execution)
- Add ships/journeys/travelers/crew members
- Display system data and specific sub-entities
- Sort journeys and search by source/destination/date
- Remove a traveler from a journey (by traveler ID)
- Calculate total luggage weight for a traveler (by traveler ID)
- Update crew member details (by crew member ID)
- Save data to a text/binary file

---

## Limitations
- The system supports loading data only **once** per execution
- No concurrent access (single-user, console-based)
- No database backend (binary file storage only)

---

## Academic Context
This project was created for educational purposes and demonstrates:
- Structured programming in C
- Modular design with `.c/.h` separation
- File handling and binary serialization/deserialization
- Use of data structures (arrays, linked lists)
- Sorting and searching over structured data

---

## License
This repository is intended for academic and learning purposes.
