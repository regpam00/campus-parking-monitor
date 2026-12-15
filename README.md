# 🚗 Campus Parking Access and Usage Monitor

A console-based C++ application designed to simulate and manage campus parking operations. The system regulates vehicle entry across multiple user roles, enforces zone capacities and overflow routing, verifies handicap and executive permits, calculates visitor parking fees, and generates staff status and end-of-day revenue reports.

# ✨ Key Features

* 🔐 Role-Based Access Control: Supports distinct workflows and permit validations for Students, Employees (including Executive Board Members), and Visitors.
* 🔄 Automated Zone & Overflow Management: Tracks real-time capacity across 555 total spaces divided into 14 sub-zones (regular, handicap, and executive). Automatically routes drivers to designated overflow zones when a primary zone reaches capacity.
* ⏱️ Dynamic Visitor Fee Calculation: Enforces a 4-hour (240-minute) maximum stay for visitors and automatically rounds partial stays up to the next full hour (ceil()) at $2.00/hour.
* 📊 Staff-Only Reporting: Restricts access to real-time occupancy dashboards and formatted End-of-Day revenue reports via parking staff verification.
* 🛡️ Input Validation: Prevents invalid menu selections, unauthorized handicap/executive zone access, and out-of-range time entries.
  

# 🅿️ Parking Capacity & Fee Structure

|User Role| Designated Zones|Regular Spaces|Handicap Spaces|Total Spaces|Fee Structure|
|---|---|---|---|---|---|
|Students| Zones 1 & 2 (1, 1H, 2, 2H)|350|10|360|$2.00 flat rate|
|Employees|Zones 3 & 4 (3, 3H, 4, 4H)|130|10|140|$3.00 flat rate|
|Executives|Zones 3EX & 4EX (3EX, 3EXH, 4EX, 4EXH)|20|10|30|$3.00 flat rate|
|Visitors|Zone 5 (5, 5H)|20|5|25|$2.00 / hr (4 hr max)|
|Total Capacity|14 Sub-Zones|520|35|555|—|


# 🖥️ Sample Console Output

* Screenshot 1
<img width="338" height="397" alt="image" src="https://github.com/user-attachments/assets/bf42b6df-edc4-4c55-a79f-553617255c8c" />

* Screenshot 2
<img width="513" height="318" alt="image" src="https://github.com/user-attachments/assets/6c03e933-c7a1-4db3-9599-e47bee7133f8" />


# 🚀 Getting Started

Prerequisites

* A C++ compiler such as g++ (MinGW on Windows, Clang/Xcode on macOS, or GCC on Linux).


## Steps
1. Clone this repository:  
   bash\
	   git clone https://github.com/regpam00/campus-parking-monitor.git  
	   cd campus-parking-monitor

2. Open a terminal in the project directory and compile the code:\
   bash\
     g++ campus_parking_monitor.cpp -o campus_parking_monitor

3. Run the executable:
   Windows: PowerShell\
    .\campus_parking_monitor.exe

	macOS / Linux:\
 	bash\
    ./campus_parking_monitor


# 🛠️ Technologies and Concepts Used

* Language: C++ (Standard Library: "iostream", "iomanip", "cmath", "string")
* Concepts Demonstrated: Nested control structures, input validation loops, state tracking, conditional overflow routing, and formatted console table output.

# 🎓 Author & Project Context

- **Developer:** Regine Pamphile
- **Academic Context:** Developed for *COP 1334 – Introduction to C++ Programming* at Miami Dade College (Summer 2026)
- **Focus:** Translating multi-tier business rules (capacity limits, overflow routing, and role-based pricing) into a reliable, user-validated CLI application.

