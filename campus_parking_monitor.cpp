/******************************************************************************
 * Project: Campus Parking Access and Usage Monitor
 * Description: Console-based parking management system handling vehicle entry,
 *              permit verification, zone capacity/overflow, visitor fee 
 *              calculation, and staff status/end-of-day revenue reporting.
 ******************************************************************************/

#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;

int main()
    {
        bool studentPermit = false,
             employeePermit = false,
             executivePermit = false,
             disabledPermit = false,
             visitorPass = false,
             parkingStaffpermit = false,
             quitExit = false;

        // Maximum parking spaces
        int totalCapacity = 555,
            occupiedSpaces = 0,
            remainingSpaces = 555;

        int choice = 0,
            timeChoice = 0,
            zoneChoice = 0,
            input = 0;

        int minutes = 0,
            totalTime_mins = 0,
            min2hour = 0;

        // To account for 30-minute stays
        double hours = 0.0,
               totalTime_hrs = 0.0;

        // Approved vehicles (non-handicap)
        int approvedStudents = 0,
            approvedEmployees = 0,
            approvedVisitors = 0,

        // Aproved vehicles (handicap)
            approvedStudents_h = 0,
            approvedEmployees_h = 0,
            approvedVisitors_h = 0;

        // Denied vehicles (non-handicap)
        int deniedStudents = 0,
            deniedEmployees = 0,
            deniedVisitors = 0,

        // Denied vehicles (handicap)
            deniedStudents_h = 0,
            deniedEmployees_h = 0,
            deniedVisitors_h = 0;

        // Available spaces per zone (numbers can be changed; total must match "totalCapacity" )
        int stuSpace1 = 175,
            stuSpace1h = 5,
            stuSpace2 = 175,
            stuSpace2h = 5,
            empSpace3 = 65,
            empSpace3h = 5,
            empSpace4 = 65,
            empSpace4h = 5,
            exeSpace3 = 10,
            exeSpace3h = 5,
            exeSpace4 = 10,
            exeSpace4h = 5,
            visSpace5 = 20,
            visSpace5h = 5;

        // Occupied spaces per zone
        int stuPark1 = 0,
            stuPark1h = 0,
            stuPark2 = 0,
            stuPark2h = 0,
            empPark3 = 0,
            empPark3h = 0,
            empPark4 = 0,
            empPark4h = 0,
            exePark3 = 0,
            exePark3h = 0,
            exePark4 = 0,
            exePark4h = 0,
            visPark5 = 0,
            visPark5h = 0;

        // Variables for free and parked spaces
        int SpaceZ1, 
            SpaceZ2, 
            SpaceZ3, 
            SpaceZ4, 
            SpaceZ5;

        int ParkZ1, 
            ParkZ2, 
            ParkZ3, 
            ParkZ4, 
            ParkZ5;

        // Parking Fees
        const double studentFee = 2.00,
                     employeeFee = 3.00,
                     visitorsFee = 2.00;

        double totalRevenue = 0.00,
               studentsTotal = 0.00,
               employeeTotal = 0.00,
               visitorsTotal = 0.00,
               visitorFeesTotal = 0.00;

        int totalApproved = 0,
            totalDenied = 0;

        char driver;
        string todaysDate;

        // Constants for main menu choices
        const int ENTRY_CHOICE = 1,
                  STATUS_CHOICE = 2,
                  REPORT_CHOICE = 3,
                  QUIT_CHOICE = 4;

        // Constants for student zone choices
        const int ZONE_1 = 1,
                  ZONE_1H = 2,
                  ZONE_2 = 3,
                  ZONE_2H = 4,
                  S_EXIT_CHOICE = 5;

        // Constants for employee zones
        const int ZONE_3 = 1,
                  ZONE_3H = 2,
                  ZONE_3EX = 3,
                  ZONE_3EXH = 4,
                  ZONE_4 = 5,
                  ZONE_4H = 6,
                  ZONE_4EX = 7,
                  ZONE_4EXH = 8,
                  E_EXIT_CHOICE = 9;

        // Constants for visitor zones
        const int ZONE_5 = 1,
                  ZONE_5H = 2,
                  V_EXIT_CHOICE = 3;

        // Constants for time choices for visitors
        const int MINS = 1,
                  HRS = 2,
                  RTN = 3; // return

        // Set the numeric output formatting
        cout << fixed << showpoint << setprecision(2);

        do
            {
                choice = 0;
                cout << "\nCampus Parking Access and Usage Monitor\n";
                cout << "1. Process vehicle entry\n";
                cout << "2. Display current parking status (parking staff only!)\n";
                cout << "3. Display end of day report (parking staff only!)\n";
                cout << "4. Exit\n";

                while (choice < ENTRY_CHOICE || choice > QUIT_CHOICE)
                    {
                        cout << "\nEnter choice: ";
                        cin >> choice;

                        if (choice < ENTRY_CHOICE || choice > QUIT_CHOICE)
                            {
                                cout << "\nInvalid input. Enter values 1 through 4.\n";
                            }
                    }

// -------------------------------------------------------------------------
//                    OPTION 1: PROCESS VEHICLE ENTRY
// -------------------------------------------------------------------------
                if (choice == ENTRY_CHOICE)
                {
                    // Reset per-driver permit flags for the new vehicle
                    studentPermit = false;
                    employeePermit = false;
                    executivePermit = false;
                    disabledPermit = false;
                    visitorPass = false;

                    occupiedSpaces = stuPark1 + stuPark1h + stuPark2 + stuPark2h +
                                     empPark3 + empPark3h + empPark4 + empPark4h +
                                     exePark3 + exePark3h + exePark4 + exePark4h +
                                     visPark5 + visPark5h;

                    if (occupiedSpaces >= totalCapacity)
                        {
                            cout << "\nParking lot is full!\n";
                        }
                    else
                    {
                        cout << "\nEnter one letter to verify your status:\n";
                        cout << "S for Student, E for Employee, or V for Visitor: ";
                        cin >> driver;

                        if (driver == 'S' || driver == 's' || driver == 'E' || driver == 'e' || driver == 'V' || driver == 'v')
                            cout << "\nYou have chosen " << driver << " driver status.\n";
                        else
                            cout << "\nIncorrect input! Please only choose the letters: S, E, or V.\n";

                        // ================= STUDENT OPTION =================
                        if (driver == 'S' || driver == 's')
                            {
                                while (!studentPermit)
                                {
                                    cout << "\nDo you have a student permit? Enter 1 for Yes or 0 for No: ";
                                    cin >> input;

                                    if (input == 1)
                                        {
                                            studentPermit = true;
                                            cout << "\nAccess granted.\n";

                                            do
                                                {
                                                    zoneChoice = 0;
                                                    cout << "\nCampus Parking Access and Usage Monitor (Students)\n";
                                                    cout << "1. Zone 1\n";
                                                    cout << "2. Zone 1H (Student Handicap Parking Area)\n";
                                                    cout << "3. Zone 2\n";
                                                    cout << "4. Zone 2H (Student Handicap Parking Area)\n";
                                                    cout << "5. Exit student zone menu\n";

                                                    while (zoneChoice < ZONE_1 || zoneChoice > S_EXIT_CHOICE)
                                                        {
                                                            cout << "\nEnter your student parking zone: ";
                                                            cin >> zoneChoice;

                                                            if (zoneChoice < ZONE_1 || zoneChoice > S_EXIT_CHOICE)
                                                            {
                                                                cout << "\nInvalid input. Enter values 1 through 5.\n";
                                                            }
                                                        }

                                                    // Regular Student - Zone 1
                                                    if (zoneChoice == ZONE_1)
                                                        {
                                                            if (stuSpace1 > 0 && stuSpace1 <= 175)
                                                                {
                                                                    cout << "\nSpace available: " << stuSpace1 << endl;
                                                                    cout << "Park in Student Zone 1.\n";

                                                                    stuPark1++;
                                                                    stuSpace1--;
                                                                    studentsTotal += studentFee;
                                                                    
                                                                    cout << "\nYour total is: $" << studentFee << endl;
                                                                    cout << "\nUsed space: " << stuPark1 << endl;
                                                                    cout << "Remaining spaces: " << stuSpace1 << endl;
                                                                }
                                                            else if (stuPark1 == 175 && (stuSpace2 > 0 && stuSpace2 <= 175))
                                                                {
                                                                    cout << "\nZone 1 is full. Overflow space available in Zone 2: " << stuSpace2 << endl;
                                                                    cout << "Park in Student Zone 2.\n";

                                                                    stuPark2++;
                                                                    stuSpace2--;
                                                                    studentsTotal += studentFee;

                                                                    cout << "\nYour total is: $" << studentFee << endl;
                                                                    cout << "\nUsed space: " << stuPark2 << endl;
                                                                    cout << "Remaining spaces: " << stuSpace2 << endl;
                                                                }
                                                            else
                                                                {
                                                                    cout << "\nNo student parking available.\n";
                                                                    deniedStudents++;
                                                                }
                                                        }

                                                    // Handicap Student - Zone 1H
                                                    if (zoneChoice == ZONE_1H)
                                                        {
                                                            while (!disabledPermit)
                                                            {
                                                                cout << "\nDo you have a permit for handicap parking? Enter 1 for Yes or 0 for No: ";
                                                                cin >> input;

                                                                if (input == 1)
                                                                    {
                                                                        disabledPermit = true;
                                                                        if (stuSpace1h > 0 && stuSpace1h <= 5)
                                                                            {
                                                                                cout << "\nSpace available: " << stuSpace1h << endl;
                                                                                cout << "Park in Student Handicap Zone 1.\n";

                                                                                stuPark1h++;
                                                                                stuSpace1h--;
                                                                                studentsTotal += studentFee;

                                                                                cout << "\nYour total is: $" << studentFee << endl;
                                                                                cout << "\nUsed space: " << stuPark1h << endl;
                                                                                cout << "Remaining spaces: " << stuSpace1h << endl;
                                                                            }
                                                                        else if (stuPark1h == 5 && (stuSpace2h > 0 && stuSpace2h <= 5))
                                                                            {
                                                                                cout << "\nZone 1H is full. Overflow space available in Zone 2H: " << stuSpace2h << endl;
                                                                                cout << "Park in Student Handicap Zone 2.\n";

                                                                                stuPark2h++;
                                                                                stuSpace2h--;
                                                                                studentsTotal += studentFee;

                                                                                cout << "\nYour total is: $" << studentFee << endl;
                                                                                cout << "\nUsed space: " << stuPark2h << endl;
                                                                                cout << "Remaining spaces: " << stuSpace2h << endl;
                                                                            }
                                                                        else
                                                                            {
                                                                                cout << "\nNo student handicap parking available.\n";
                                                                                deniedStudents_h++;
                                                                            }
                                                                    }
                                                                else if (input == 0)
                                                                    {
                                                                        cout << "\nYou cannot park in the handicap area.\n";
                                                                        cout << "Please choose Zones 1 or 2 (choices 1 or 3) on the menu for student parking.\n";
                                                                        break;
                                                                    }
                                                                else
                                                                    {
                                                                        cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                    }
                                                            }
                                                        }

                                                    // Regular Student - Zone 2
                                                    if (zoneChoice == ZONE_2)
                                                        {
                                                            if (stuSpace2 > 0 && stuSpace2 <= 175)
                                                                {
                                                                    cout << "\nSpace available: " << stuSpace2 << endl;
                                                                    cout << "Park in Student Zone 2.\n";

                                                                    stuPark2++;
                                                                    stuSpace2--;
                                                                    studentsTotal += studentFee;

                                                                    cout << "\nYour total is: $" << studentFee << endl;
                                                                    cout << "\nUsed space: " << stuPark2 << endl;
                                                                    cout << "Remaining spaces: " << stuSpace2 << endl;
                                                                }
                                                            else if (stuPark2 == 175 && (stuSpace1 > 0 && stuSpace1 <= 175))
                                                                {
                                                                    cout << "\nZone 2 is full. Overflow space available in Zone 1: " << stuSpace1 << endl;
                                                                    cout << "Park in Student Zone 1.\n";

                                                                    stuPark1++;
                                                                    stuSpace1--;
                                                                    studentsTotal += studentFee;

                                                                    cout << "\nYour total is: $" << studentFee << endl;
                                                                    cout << "\nUsed space: " << stuPark1 << endl;
                                                                    cout << "Remaining spaces: " << stuSpace1 << endl;
                                                                }
                                                            else
                                                                {
                                                                    cout << "\nNo student parking available.\n";
                                                                    deniedStudents++;
                                                                }
                                                        }

                                                    // Handicap Student - Zone 2H
                                                    if (zoneChoice == ZONE_2H)
                                                        {
                                                            while (!disabledPermit)
                                                            {
                                                                cout << "\nDo you have a permit for handicap parking? Enter 1 for Yes or 0 for No: ";
                                                                cin >> input;

                                                                if (input == 1)
                                                                    {
                                                                        disabledPermit = true;

                                                                        if (stuSpace2h > 0 && stuSpace2h <= 5)
                                                                            {
                                                                                cout << "\nSpace available: " << stuSpace2h << endl;
                                                                                cout << "Park in Student Handicap Zone 2.\n";

                                                                                stuPark2h++;
                                                                                stuSpace2h--;
                                                                                studentsTotal += studentFee;

                                                                                cout << "\nYour total is: $" << studentFee << endl;
                                                                                cout << "\nUsed space: " << stuPark2h << endl;
                                                                                cout << "Remaining spaces: " << stuSpace2h << endl;
                                                                            }

                                                                        else if (stuPark2h == 5 && (stuSpace1h > 0 && stuSpace1h <= 5))
                                                                            {
                                                                                cout << "\nZone 2H is full. Overflow space available in Zone 1H: " << stuSpace1h << endl;
                                                                                cout << "Park in Student Handicap Zone 1.\n";

                                                                                stuPark1h++;
                                                                                stuSpace1h--;
                                                                                studentsTotal += studentFee;

                                                                                cout << "\nYour total is: $" << studentFee << endl;
                                                                                cout << "\nUsed space: " << stuPark1h << endl;
                                                                                cout << "Remaining spaces: " << stuSpace1h << endl;
                                                                            }

                                                                        else
                                                                            {
                                                                                cout << "\nNo student handicap parking available.\n";
                                                                                deniedStudents_h++;
                                                                            }
                                                                    }

                                                                else if (input == 0)
                                                                    {
                                                                        cout << "\nYou cannot park in the handicap area.\n";
                                                                        cout << "Please choose Zones 1 or 2 (choices 1 or 3) on the menu for student parking.\n";
                                                                        break;
                                                                    }

                                                                else
                                                                    {
                                                                        cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                    }
                                                            }
                                                        }
                                                } while (zoneChoice != S_EXIT_CHOICE);
                                        }

                                    else if (input == 0)
                                        {
                                            cout << "\nAccess denied. Student permit required.\n";
                                            deniedStudents++;
                                            break;
                                        }

                                    else
                                        {
                                            cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                        }
                                }
                            }

                        // ================= EMPLOYEE OPTION =================
                        if (driver == 'E' || driver == 'e')
                            {
                                while (!employeePermit)
                                    {
                                        cout << "\nDo you have your employee permit? Enter 1 for Yes or 0 for No: ";
                                        cin >> input;

                                        if (input == 1)
                                            {
                                                employeePermit = true;
                                                cout << "\nAccess granted.\n";

                                                do
                                                    {
                                                        zoneChoice = 0;
                                                        cout << "\nCampus Parking Access and Usage Monitor (Employee)\n";
                                                        cout << "1. Zone 3\n";
                                                        cout << "2. Zone 3H (Employee Handicap Parking Area)\n";
                                                        cout << "3. Zone 3EX (Executive Board Member Parking Area)\n";
                                                        cout << "4. Zone 3EXH (Executive Board Member Handicap Parking Area)\n";
                                                        cout << "5. Zone 4\n";
                                                        cout << "6. Zone 4H (Employee Handicap Parking Area)\n";
                                                        cout << "7. Zone 4EX (Executive Board Member Parking Area)\n";
                                                        cout << "8. Zone 4EXH (Executive Board Member Handicap Parking Area)\n";
                                                        cout << "9. Exit employee zone menu\n";

                                                        while (zoneChoice < ZONE_3 || zoneChoice > E_EXIT_CHOICE)
                                                            {
                                                                cout << "\nEnter your employee parking zone: ";
                                                                cin >> zoneChoice;

                                                                if (zoneChoice < ZONE_3 || zoneChoice > E_EXIT_CHOICE)
                                                                    {
                                                                        cout << "\nInvalid input. Enter values 1 through 9.\n";
                                                                    }
                                                            }

                                                        // Regular parking - Zone 3
                                                        if (zoneChoice == ZONE_3)
                                                            {
                                                                if (empSpace3 > 0 && empSpace3 <= 65)
                                                                    {
                                                                        cout << "\nSpace available: " << empSpace3 << endl;
                                                                        cout << "Park in Employee Zone 3.\n";

                                                                        empPark3++;
                                                                        empSpace3--;
                                                                        employeeTotal += employeeFee;

                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                        cout << "\nUsed space: " << empPark3 << endl;
                                                                        cout << "Remaining spaces: " << empSpace3 << endl;
                                                                    }

                                                                else if (empPark3 == 65 && (empSpace4 > 0 && empSpace4 <= 65))
                                                                    {
                                                                        cout << "\nZone 3 is full. Overflow space available in Zone 4: " << empSpace4 << endl;
                                                                        cout << "Park in Employee Zone 4.\n";

                                                                        empPark4++;
                                                                        empSpace4--;
                                                                        employeeTotal += employeeFee;

                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                        cout << "\nUsed space: " << empPark4 << endl;
                                                                        cout << "Remaining spaces: " << empSpace4 << endl;
                                                                        }

                                                                else
                                                                    {
                                                                        cout << "\nNo employee parking available.\n";
                                                                        deniedEmployees++;
                                                                    }
                                                            }

                                                        // Handicap - Zone 3H
                                                        if (zoneChoice == ZONE_3H)
                                                            {
                                                                while (!disabledPermit)
                                                                    {
                                                                        cout << "\nDo you have a permit for handicap parking? Enter 1 for Yes or 0 for No: ";
                                                                        cin >> input;

                                                                        if (input == 1)
                                                                            {
                                                                                disabledPermit = true;

                                                                                if (empSpace3h > 0 && empSpace3h <= 5)
                                                                                    {
                                                                                        cout << "\nSpace available: " << empSpace3h << endl;
                                                                                        cout << "Park in Employee Handicap Zone 3.\n";

                                                                                        empPark3h++;
                                                                                        empSpace3h--;
                                                                                        employeeTotal += employeeFee;

                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                        cout << "\nUsed space: " << empPark3h << endl;
                                                                                        cout << "Remaining spaces: " << empSpace3h << endl;
                                                                                    }

                                                                                else if (empPark3h == 5 && (empSpace4h > 0 && empSpace4h <= 5))
                                                                                    {
                                                                                        cout << "\nZone 3H is full. Overflow space available in Zone 4H: " << empSpace4h << endl;
                                                                                        cout << "Park in Employee Handicap Zone 4.\n";

                                                                                        empPark4h++;
                                                                                        empSpace4h--;
                                                                                        employeeTotal += employeeFee;

                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                        cout << "\nUsed space: " << empPark4h << endl;
                                                                                        cout << "Remaining spaces: " << empSpace4h << endl;
                                                                                    }

                                                                                else
                                                                                    {
                                                                                        cout << "\nNo employee handicap parking available.\n";
                                                                                        deniedEmployees_h++;
                                                                                    }
                                                                            }

                                                                        else if (input == 0)
                                                                            {
                                                                                cout << "\nYou cannot park in the handicap area.\n";
                                                                                cout << "Please choose Zones 3 or 4 (choices 1 or 5) on the menu for employee parking.\n";
                                                                                break;
                                                                            }

                                                                        else
                                                                            {
                                                                                cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                            }
                                                                    }
                                                            }

                                                        // Executive - Zone 3EX
                                                        if (zoneChoice == ZONE_3EX)
                                                            {
                                                                while (!executivePermit)
                                                                    {
                                                                        cout << "\nDo you have a permit for executive parking? Enter 1 for Yes or 0 for No: ";
                                                                        cin >> input;
                                                                        
                                                                        if (input == 1)
                                                                            {
                                                                                executivePermit = true;

                                                                                if (exeSpace3 > 0 && exeSpace3 <= 10)
                                                                                    {
                                                                                        cout << "\nSpace available: " << exeSpace3 << endl;
                                                                                        cout << "Park in VIP Executive Zone 3.\n";

                                                                                        exePark3++;
                                                                                        exeSpace3--;
                                                                                        employeeTotal += employeeFee;

                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                        cout << "\nUsed space: " << exePark3 << endl;
                                                                                        cout << "Remaining spaces: " << exeSpace3 << endl;
                                                                                    }

                                                                                else if (exePark3 == 10 && (exeSpace4 > 0 && exeSpace4 <= 10))
                                                                                    {
                                                                                        cout << "\nZone 3EX is full. Overflow space available in Zone 4EX: " << exeSpace4 << endl;
                                                                                        cout << "Park in VIP Executive Zone 4.\n";

                                                                                        exePark4++;
                                                                                        exeSpace4--;
                                                                                        employeeTotal += employeeFee;

                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                        cout << "\nUsed space: " << exePark4 << endl;
                                                                                        cout << "Remaining spaces: " << exeSpace4 << endl;
                                                                                    }

                                                                                else
                                                                                    {
                                                                                        cout << "\nNo executive parking available.\n";
                                                                                        deniedEmployees++;
                                                                                    }
                                                                            }

                                                                        else if (input == 0)
                                                                            {
                                                                                cout << "You cannot park in the executive area.\n";
                                                                                cout << "Please choose any of the remaining choices (excluding 3, 4, 7, & 8)\n";
                                                                                cout << "on the menu for employee parking.\n";
                                                                                break;
                                                                            }

                                                                        else
                                                                            {
                                                                                cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                            }
                                                                    }
                                                            }

                                                        // Executive Handicap - Zone 3EXH
                                                        if (zoneChoice == ZONE_3EXH)
                                                            {
                                                                while (!executivePermit)
                                                                    {
                                                                        cout << "\nDo you have a permit for executive parking? Enter 1 for Yes or 0 for No: ";
                                                                        cin >> input;

                                                                        if (input == 1)
                                                                            {
                                                                                executivePermit = true;
                                                                                while (!disabledPermit)
                                                                                    {
                                                                                        cout << "\nDo you have a permit for handicap parking? Enter 1 for Yes or 0 for No: ";
                                                                                        cin >> input;

                                                                                        if (input == 1)
                                                                                            {
                                                                                                disabledPermit = true;
                                                                                                if (exeSpace3h > 0 && exeSpace3h <= 5)
                                                                                                    {
                                                                                                        cout << "\nSpace available: " << exeSpace3h << endl;
                                                                                                        cout << "Park in VIP Executive Handicap Zone 3.\n";

                                                                                                        exePark3h++;
                                                                                                        exeSpace3h--;
                                                                                                        employeeTotal += employeeFee;

                                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                                        cout << "\nUsed space: " << exePark3h << endl;
                                                                                                        cout << "Remaining spaces: " << exeSpace3h << endl;
                                                                                                    }

                                                                                                else if (exePark3h == 5 && (exeSpace4h > 0 && exeSpace4h <= 5))
                                                                                                    {
                                                                                                        cout << "\nZone 3EXH is full. Overflow space available in Zone 4EXH: " << exeSpace4h << endl;
                                                                                                        cout << "Park in VIP Executive Handicap Zone 4.\n";

                                                                                                        exePark4h++;
                                                                                                        exeSpace4h--;
                                                                                                        employeeTotal += employeeFee;

                                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                                        cout << "\nUsed space: " << exePark4h << endl;
                                                                                                        cout << "Remaining spaces: " << exeSpace4h << endl;
                                                                                                    }

                                                                                                else
                                                                                                    {
                                                                                                        cout << "\nNo executive handicap parking available.\n";
                                                                                                        deniedEmployees_h++;
                                                                                                    }
                                                                                            }

                                                                                        else if (input == 0)
                                                                                            {
                                                                                                cout << "\nYou cannot park in the executive handicap area.\n";
                                                                                                cout << "Please choose Zones 3EX or 4EX (choices 3 or 7) on the menu for employee parking.\n";
                                                                                                break;
                                                                                            }

                                                                                        else
                                                                                            {
                                                                                            cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                                            }
                                                                                    }
                                                                            }

                                                                        else if (input == 0)
                                                                            {
                                                                                cout << "\nYou cannot park in the executive area.\n";
                                                                                cout << "Please choose any of the remaining choices (excluding 3, 4, 7, & 8)\n";
                                                                                cout << "on the menu for employee parking.\n";
                                                                                break;
                                                                            }

                                                                        else
                                                                            {
                                                                                cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                            }
                                                                    }
                                                            }

                                                        // Regular parking - Zone 4
                                                        if (zoneChoice == ZONE_4)
                                                            {
                                                                if (empSpace4 > 0 && empSpace4 <= 65)
                                                                    {
                                                                        cout << "\nSpace available: " << empSpace4 << endl;
                                                                        cout << "Park in Employee Zone 4.\n";

                                                                        empPark4++;
                                                                        empSpace4--;
                                                                        employeeTotal += employeeFee;

                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                        cout << "\nUsed space: " << empPark4 << endl;
                                                                        cout << "Remaining spaces: " << empSpace4 << endl;
                                                                    }

                                                                else if (empPark4 == 65 && (empSpace3 > 0 && empSpace3 <= 65))
                                                                    {
                                                                        cout << "\nZone 4 is full. Overflow space available in Zone 3: " << empSpace3 << endl;
                                                                        cout << "Park in Employee Zone 3.\n";

                                                                        empPark3++;
                                                                        empSpace3--;
                                                                        employeeTotal += employeeFee;

                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                        cout << "\nUsed space: " << empPark3 << endl;
                                                                        cout << "Remaining spaces: " << empSpace3 << endl;
                                                                    }

                                                                else
                                                                    {
                                                                        cout << "\nNo employee parking available.\n";
                                                                        deniedEmployees++;
                                                                    }
                                                            }

                                                        // Handicap - Zone 4H
                                                        if (zoneChoice == ZONE_4H)
                                                            {
                                                                while (!disabledPermit)
                                                                {
                                                                    cout << "\nDo you have a permit for handicap parking? Enter 1 for Yes or 0 for No: ";
                                                                    cin >> input;
                                                                
                                                                    if (input == 1)
                                                                        {
                                                                            disabledPermit = true;

                                                                            if (empSpace4h > 0 && empSpace4h <= 5)
                                                                                {
                                                                                    cout << "\nSpace available: " << empSpace4h << endl;
                                                                                    cout << "Park in Employee Handicap Zone 4.\n";

                                                                                    empPark4h++;
                                                                                    empSpace4h--;
                                                                                    employeeTotal += employeeFee;

                                                                                    cout << "\nYour total is: $" << employeeFee << endl;
                                                                                    cout << "\nUsed space: " << empPark4h << endl;
                                                                                    cout << "Remaining spaces: " << empSpace4h << endl;
                                                                                }

                                                                            else if (empPark4h == 5 && (empSpace3h > 0 && empSpace3h <= 5))
                                                                                {
                                                                                    cout << "\nZone 4H is full. Overflow space available in Zone 3H: " << empSpace3h << endl;
                                                                                    cout << "Park in Employee Handicap Zone 3.\n";

                                                                                    empPark3h++;
                                                                                    empSpace3h--;
                                                                                    employeeTotal += employeeFee;

                                                                                    cout << "\nYour total is: $" << employeeFee << endl;
                                                                                    cout << "\nUsed space: " << empPark3h << endl;
                                                                                    cout << "Remaining spaces: " << empSpace3h << endl;
                                                                                }

                                                                            else
                                                                                {
                                                                                    cout << "\nNo employee handicap parking available.\n";
                                                                                    deniedEmployees_h++;
                                                                                }
                                                                        }

                                                                    else if (input == 0)
                                                                        {
                                                                            cout << "\nYou cannot park in the handicap area.\n";
                                                                            cout << "Please choose Zones 3 or 4 (choices 1 or 5) on the menu for employee parking.\n";
                                                                            break;
                                                                        }

                                                                    else
                                                                        {
                                                                            cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                        }
                                                                }
                                                            }

                                                        // Executive - Zone 4EX
                                                        if (zoneChoice == ZONE_4EX)
                                                        {
                                                                while (!executivePermit)
                                                                    {
                                                                        cout << "\nDo you have a permit for executive parking? Enter 1 for Yes or 0 for No: ";
                                                                        cin >> input;

                                                                        if (input == 1)
                                                                            {
                                                                                executivePermit = true;

                                                                                if (exeSpace4 > 0 && exeSpace4 <= 10)
                                                                                    {
                                                                                        cout << "\nSpace available: " << exeSpace4 << endl;
                                                                                        cout << "Park in VIP Executive Zone 4.\n";

                                                                                        exePark4++;
                                                                                        exeSpace4--;
                                                                                        employeeTotal += employeeFee;

                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                        cout << "\nUsed space: " << exePark4 << endl;
                                                                                        cout << "Remaining spaces: " << exeSpace4 << endl;
                                                                                    }

                                                                                else if (exePark4 == 10 && (exeSpace3 > 0 && exeSpace3 <= 10))
                                                                                    {
                                                                                        cout << "\nZone 4EX is full. Overflow space available in Zone 3EX: " << exeSpace3 << endl;
                                                                                        cout << "Park in VIP Executive Zone 3.\n";

                                                                                        exePark3++;
                                                                                        exeSpace3--;
                                                                                        employeeTotal += employeeFee;

                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                        cout << "\nUsed space: " << exePark3 << endl;
                                                                                        cout << "Remaining spaces: " << exeSpace3 << endl;
                                                                                    }

                                                                                else
                                                                                    {
                                                                                        cout << "\nNo executive parking available.\n";
                                                                                        deniedEmployees++;
                                                                                    }
                                                                            }

                                                                        else if (input == 0)
                                                                            {
                                                                                cout << "\nYou cannot park in the executive area.\n";
                                                                                cout << "Please choose any of the remaining choices (excluding 3, 4, 7, & 8)\n";
                                                                                cout << "on the menu for employee parking.\n";
                                                                                break;
                                                                            }

                                                                        else
                                                                            {
                                                                                cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                            }
                                                                    }
                                                            }

                                                        // Executive Handicap - Zone 4EXH
                                                        if (zoneChoice == ZONE_4EXH)
                                                            {
                                                                while (!executivePermit)
                                                                    {
                                                                        cout << "\nDo you have a permit for executive parking? Enter 1 for Yes or 0 for No: ";
                                                                        cin >> input;

                                                                        if (input == 1)
                                                                            {
                                                                                executivePermit = true;
                                                                                while (!disabledPermit)
                                                                                    {
                                                                                        cout << "\nDo you have a permit for handicap parking? Enter 1 for Yes or 0 for No: ";
                                                                                        cin >> input;

                                                                                        if (input == 1)
                                                                                            {
                                                                                                disabledPermit = true;

                                                                                                if (exeSpace4h > 0 && exeSpace4h <= 5)
                                                                                                    {
                                                                                                        cout << "\nSpace available: " << exeSpace4h << endl;
                                                                                                        cout << "Park in VIP Executive Handicap Zone 4.\n";

                                                                                                        exePark4h++;
                                                                                                        exeSpace4h--;
                                                                                                        employeeTotal += employeeFee;

                                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                                        cout << "\nUsed space: " << exePark4h << endl;
                                                                                                        cout << "Remaining spaces: " << exeSpace4h << endl;
                                                                                                    }

                                                                                                else if (exePark4h == 5 && (exeSpace3h > 0 && exeSpace3h <= 5))
                                                                                                    {
                                                                                                        cout << "\nZone 4EXH is full. Overflow space available in Zone 3EXH: " << exeSpace3h << endl;
                                                                                                        cout << "Park in VIP Executive Handicap Zone 3.\n";
                                                                                                        
                                                                                                        exePark3h++;
                                                                                                        exeSpace3h--;
                                                                                                        employeeTotal += employeeFee;

                                                                                                        cout << "\nYour total is: $" << employeeFee << endl;
                                                                                                        cout << "\nUsed space: " << exePark3h << endl;
                                                                                                        cout << "Remaining spaces: " << exeSpace3h << endl;
                                                                                                    }

                                                                                                else
                                                                                                    {
                                                                                                        cout << "\nNo executive handicap parking available.\n";
                                                                                                        deniedEmployees_h++;
                                                                                                    }
                                                                                            }

                                                                                        else if (input == 0)
                                                                                            {
                                                                                                cout << "\nYou cannot park in the executive handicap area.\n";
                                                                                                cout << "Please choose Zones 3EX or 4EX (choices 3 or 7) on the menu for employee parking.\n";
                                                                                                break;
                                                                                            }

                                                                                        else
                                                                                            {
                                                                                                cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                                            }
                                                                                    }
                                                                            }

                                                                        else if (input == 0)
                                                                            {
                                                                                cout << "\nYou cannot park in the executive area.\n";
                                                                                cout << "Please choose any of the remaining choices (excluding 3, 4, 7, & 8)\n";
                                                                                cout << "on the menu for employee parking.\n";
                                                                                break;
                                                                            }

                                                                        else
                                                                            {
                                                                                cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                            }
                                                                    }
                                                            }
                                                    } while (zoneChoice != E_EXIT_CHOICE);
                                            }

                                        else if (input == 0)
                                            {
                                                cout << "\nAccess denied. Employee permit required.\n";
                                                deniedEmployees++;
                                                break;
                                            }

                                        else
                                            {
                                                cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                            }
                                    }
                            }

                        // ================= VISITOR OPTION =================
                        if (driver == 'V' || driver == 'v')
                            {
                                cout << "\nVisitors may park at this facility for up to 4 hours (240 minutes) with an hourly charge of $2.00.\n";
                                cout << "Any time interval less than one hour or slightly over the hour time\n";
                                cout << "(examples: 30 minutes = 0.50 hours and 90 minutes = 1.50 hours)\n";
                                cout << "will be rounded to next hourly value (examples: 0.50 hour to 1.00 hour\n";
                                cout << "and 1.50 hours to 2.00 hours) and payment will be processed.\n";

                                while (!visitorPass)
                                    {
                                        cout << "\nDo you plan to park for up to 4 hours or 240 minutes?\n";
                                        cout << "Enter 1 for Yes or 0 for No: ";
                                        cin >> input;

                                        if (input == 1)
                                            {
                                                visitorPass = true;
                                                cout << "\nAccess granted.\n";

                                                do
                                                    {
                                                        zoneChoice = 0;

                                                        cout << "\nCampus Parking Access and Usage Monitor (Visitor)\n\n";
                                                        cout << "Visitor Zones\n";
                                                        cout << "1. Zone 5\n";
                                                        cout << "2. Zone 5H (Visitor Handicap Parking Area)\n";
                                                        cout << "3. Exit visitor zone menu\n";

                                                        while (zoneChoice < ZONE_5 || zoneChoice > V_EXIT_CHOICE)
                                                            {
                                                                cout << "\nEnter your visitor parking zone: ";
                                                                cin >> zoneChoice;

                                                                if (zoneChoice < ZONE_5 || zoneChoice > V_EXIT_CHOICE)
                                                                    {
                                                                        cout << "\nInvalid input. Enter values 1 through 3.\n";
                                                                    }
                                                            }

                                                        // Visitors' regular parking - Zone 5
                                                        if (zoneChoice == ZONE_5)
                                                            {
                                                                if (visSpace5 <= 0)
                                                                    {
                                                                        cout << "\nNo visitor regular parking available.\n";
                                                                        deniedVisitors++;
                                                                    }

                                                                else
                                                                    {
                                                                        do
                                                                            {
                                                                                timeChoice = 0;
                                                                                totalTime_mins = 0;
                                                                                totalTime_hrs = 0.00;

                                                                                cout << "\nCampus Parking Access and Usage Monitor (Visitors)\n\n";
                                                                                cout << "Total Parking Time\n";
                                                                                cout << "1. Minutes (max. minutes: 240)\n";
                                                                                cout << "2. Hours (max. hours = 4.00)\n";
                                                                                cout << "3. Exit visitor time menu\n";

                                                                                while (timeChoice < MINS || timeChoice > RTN)
                                                                                    {
                                                                                        cout << "\nEnter your time choice: ";
                                                                                        cin >> timeChoice;
                                                                                    
                                                                                        if (timeChoice < MINS || timeChoice > RTN)
                                                                                            {
                                                                                                cout << "\nInvalid input. Enter values 1 through 3.\n";
                                                                                            }
                                                                                    }
                                                                                
                                                                                if (timeChoice != RTN)
                                                                                    {
                                                                                        if (timeChoice == MINS)
                                                                                            {
                                                                                                do
                                                                                                    {
                                                                                                        cout << "\nEnter your approximate time interval of your stay (in minutes): ";
                                                                                                        cin >> totalTime_mins;

                                                                                                        if (totalTime_mins > 0 && totalTime_mins <= 240)
                                                                                                            minutes = totalTime_mins;
                                                                                                        else
                                                                                                            cout << "\nInvalid input. Enter minutes greater than 0 and less than or equal to 240.\n";
                                                                                                    } while (totalTime_mins <= 0 || totalTime_mins > 240);

                                                                                                    min2hour = ceil(minutes / 60.0);
                                                                                                    visitorsTotal = min2hour * visitorsFee;
                                                                                                    visPark5++;
                                                                                                    visSpace5--;
                                                                                                    visitorFeesTotal += visitorsTotal;

                                                                                                    cout << "\nYour total is: $" << visitorsTotal << endl;
                                                                                                    cout << "\nUsed space: " << visPark5 << endl;
                                                                                                    cout << "Remaining spaces: " << visSpace5 << endl;
                                                                                            }

                                                                                        if (timeChoice == HRS)
                                                                                            {
                                                                                                do
                                                                                                    {
                                                                                                        cout << "\nEnter your approximate time interval of your stay.\n";
                                                                                                        cout << "Please report hours in decimal form (Ex. 2.00 hours or 1.50 hours): ";
                                                                                                        cin >> totalTime_hrs;

                                                                                                        if (totalTime_hrs > 0.00 && totalTime_hrs <= 4.00)
                                                                                                        hours = totalTime_hrs;

                                                                                                        else
                                                                                                        cout << "\nInvalid input. Enter hours greater than 0.00 and less than or equal to 4.00.\n";

                                                                                                    } while (totalTime_hrs <= 0.00 || totalTime_hrs > 4.00);

                                                                                                visitorsTotal = ceil(hours) * visitorsFee;
                                                                                                visPark5++;
                                                                                                visSpace5--;
                                                                                                visitorFeesTotal += visitorsTotal;

                                                                                                cout << "\nYour total is: $" << visitorsTotal << endl;
                                                                                                cout << "\nUsed space: " << visPark5 << endl;
                                                                                                cout << "Remaining spaces: " << visSpace5 << endl;
                                                                                            }
                                                                                    }
                                                                            } while (timeChoice != RTN);
                                                                    }
                                                            }

                                                        // Visitors' handicap parking - Zone 5H
                                                        if (zoneChoice == ZONE_5H)
                                                            {
                                                                while (!disabledPermit)
                                                                    {
                                                                        cout << "\nDo you have a permit for handicap parking? Enter 1 for Yes or 0 for No: ";
                                                                        cin >> input;

                                                                        if (input == 1)
                                                                            {
                                                                                disabledPermit = true;

                                                                                if (visSpace5h <= 0)
                                                                                    {
                                                                                        cout << "\nNo visitor handicap parking available.\n";
                                                                                        deniedVisitors_h++;
                                                                                    }

                                                                                else
                                                                                    {
                                                                                        do
                                                                                            {
                                                                                                timeChoice = 0;
                                                                                                totalTime_mins = 0;
                                                                                                totalTime_hrs = 0.00;

                                                                                                cout << "\nCampus Parking Access and Usage Monitor (Visitors)\n\n";
                                                                                                cout << "Total Parking Time\n";
                                                                                                cout << "1. Minutes (max. minutes: 240)\n";
                                                                                                cout << "2. Hours (max. hours = 4.00)\n";
                                                                                                cout << "3. Exit visitor time menu\n";

                                                                                                while (timeChoice < MINS || timeChoice > RTN)
                                                                                                    {
                                                                                                        cout << "\nEnter your time choice: ";
                                                                                                        cin >> timeChoice;

                                                                                                        if (timeChoice < MINS || timeChoice > RTN)
                                                                                                            {
                                                                                                                cout << "\nInvalid input. Enter values 1 through 3.\n";
                                                                                                            }
                                                                                                    }
                                                                                                
                                                                                                if (timeChoice != RTN)
                                                                                                    {
                                                                                                        if (timeChoice == MINS)
                                                                                                            {
                                                                                                                do
                                                                                                                    {
                                                                                                                        cout << "\nEnter your approximate time interval of your stay (in minutes): ";
                                                                                                                        cin >> totalTime_mins;

                                                                                                                        if (totalTime_mins > 0 && totalTime_mins <= 240)
                                                                                                                            minutes = totalTime_mins;

                                                                                                                        else
                                                                                                                            cout << "\nInvalid input. Enter minutes greater than 0 and less than or equal to 240.\n";
                                                                                                                    } while (totalTime_mins <= 0 || totalTime_mins > 240);

                                                                                                                    min2hour = ceil(minutes / 60.0);
                                                                                                                    visitorsTotal = min2hour * visitorsFee;
                                                                                                                    visPark5h++;
                                                                                                                    visSpace5h--;
                                                                                                                    visitorFeesTotal += visitorsTotal;

                                                                                                                    cout << "\nYour total is: $" << visitorsTotal << endl;
                                                                                                                    cout << "\nUsed space: " << visPark5h << endl;
                                                                                                                    cout << "Remaining spaces: " << visSpace5h << endl;
                                                                                                            }

                                                                                                        if (timeChoice == HRS)
                                                                                                            {
                                                                                                                do
                                                                                                                    {
                                                                                                                        cout << "\nEnter your approximate time interval of your stay.\n";
                                                                                                                        cout << "Please report hours in decimal form (Ex. 2.00 hours or 1.50 hours): ";
                                                                                                                        cin >> totalTime_hrs;

                                                                                                                        if (totalTime_hrs > 0.00 && totalTime_hrs <= 4.00)
                                                                                                                            hours = totalTime_hrs;

                                                                                                                        else
                                                                                                                            cout << "\nInvalid input. Enter hours greater than 0.00 and less than or equal to 4.00.\n";
                                                                                                                    } while (totalTime_hrs <= 0.00 || totalTime_hrs > 4.00);

                                                                                                                    visitorsTotal = ceil(hours) * visitorsFee;
                                                                                                                    visPark5h++;
                                                                                                                    visSpace5h--;
                                                                                                                    visitorFeesTotal += visitorsTotal;

                                                                                                                    cout << "\nYour total is: $" << visitorsTotal << endl;
                                                                                                                    cout << "\nUsed space: " << visPark5h << endl;
                                                                                                                    cout << "Remaining spaces: " << visSpace5h << endl;
                                                                                                            }
                                                                                                    }
                                                                                            } while (timeChoice != RTN);
                                                                                    }
                                                                            }

                                                                        else if (input == 0)
                                                                            {
                                                                                cout << "\nYou cannot park in the handicap area.\n";
                                                                                cout << "Please choose Zone 5 (choice 1) on the menu for visitor parking.\n";
                                                                                break;
                                                                            }

                                                                        else
                                                                            {
                                                                                cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                                                            }
                                                                    }
                                                            }
                                                    } while (zoneChoice != V_EXIT_CHOICE);
                                            }

                                        else if (input == 0)
                                            {
                                                deniedVisitors++;
                                                cout << "\nAccess denied. Visitors may only park for 4.00 hours or less.\n";
                                                break;
                                            }

                                        else
                                            {
                                                cout << "\nInvalid input! Please enter a number (0 or 1).\n";
                                            }
                                    }
                            }
                    }
                }

// -------------------------------------------------------------------------
//    OPTION 2 & OPTION 3: CALCULATE TOTALS BEFORE DISPLAYING REPORTS
// -------------------------------------------------------------------------
                if (choice == STATUS_CHOICE || choice == REPORT_CHOICE)
                    {
                        // Regular drivers
                        approvedStudents = stuPark1 + stuPark2;
                        approvedEmployees = empPark3 + empPark4 + exePark3 + exePark4;
                        approvedVisitors = visPark5;

                        // Handicap drivers
                        approvedStudents_h = stuPark1h + stuPark2h;
                        approvedEmployees_h = empPark3h + empPark4h + exePark3h + exePark4h;
                        approvedVisitors_h = visPark5h;

                        // Total Approved
                        totalApproved = approvedStudents + approvedStudents_h +
                        approvedEmployees + approvedEmployees_h +
                        approvedVisitors + approvedVisitors_h;

                        // Total Denied
                        totalDenied = deniedStudents + deniedStudents_h +
                        deniedEmployees + deniedEmployees_h +
                        deniedVisitors + deniedVisitors_h;

                        // Total Revenue
                        totalRevenue = studentsTotal + employeeTotal + visitorFeesTotal;

                        // Total Spaces Available
                        SpaceZ1 = stuSpace1 + stuSpace1h;
                        SpaceZ2 = stuSpace2 + stuSpace2h;
                        SpaceZ3 = empSpace3 + empSpace3h + exeSpace3 + exeSpace3h;
                        SpaceZ4 = empSpace4 + empSpace4h + exeSpace4 + exeSpace4h;
                        SpaceZ5 = visSpace5 + visSpace5h;

                        // Total Spaces Occupied
                        ParkZ1 = stuPark1 + stuPark1h;
                        ParkZ2 = stuPark2 + stuPark2h;
                        ParkZ3 = empPark3 + empPark3h + exePark3 + exePark3h;
                        ParkZ4 = empPark4 + empPark4h + exePark4 + exePark4h;
                        ParkZ5 = visPark5 + visPark5h;

                        // Total Capacity
                        remainingSpaces = SpaceZ1 + SpaceZ2 + SpaceZ3 + SpaceZ4 + SpaceZ5;
                        occupiedSpaces = ParkZ1 + ParkZ2 + ParkZ3 + ParkZ4 + ParkZ5;
                        totalCapacity = remainingSpaces + occupiedSpaces;
                    }

// -------------------------------------------------------------------------
//                    OPTION 2: CURRENT PARKING STATUS
// -------------------------------------------------------------------------
                if (choice == STATUS_CHOICE)
                    {
                        cout << "\nThis option is only accessible to campus parking staff.\n";
                        cout << "\nDo you work for the campus parking department and possess a special employee parking permit?\n";
                        cout << "Enter 1 for Yes or 0 for No: ";
                        cin >> parkingStaffpermit;

                        if (parkingStaffpermit == true)
                            {
                                cout << "\nAccess granted.\n";
                                cout << "\nCurrent Parking Status and Revenue Report:\n";
                                cout << "+--------------------------+---------------------+\n";
                                cout << "| Occupied Parking Spaces: |" << right << setw(12) << occupiedSpaces << right << setw(10) << " |" << endl;
                                cout << "+--------------------------+---------------------+\n";
                                cout << "| Remaining Parking Spaces:|" << right << setw(12) << remainingSpaces << right << setw(10) << " |" << endl;
                                cout << "+--------------------------+---------------------+\n";
                                cout << "| Total Capacity:          |" << right << setw(12) << totalCapacity << right << setw(10) << " |" << endl;
                                cout << "+--------------------------+---------------------+\n";
                                cout << "| Total Revenue:           |" << right << setw(10) << "$" << totalRevenue << right << setw(8) << " |" << endl;
                                cout << "+--------------------------+---------------------+\n\n";
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "|" << right << setw(31) << "| Approved Vehicles " << "|" << " Denied Vehicles " << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "| Students: |" << right << setw(9) << (approvedStudents + approvedStudents_h) << right << setw(11) << "|" << right << setw(8) << (deniedStudents + deniedStudents_h) << right << setw(10) << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "| Employees:|" << right << setw(9) << (approvedEmployees + approvedEmployees_h) << right << setw(11) << "|" << right << setw(8) << (deniedEmployees + deniedEmployees_h) << right << setw(10) << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "| Visitors: |" << right << setw(9) << (approvedVisitors + approvedVisitors_h) << right << setw(11) << "|" << right << setw(8) << (deniedVisitors + deniedVisitors_h) << right << setw(10) << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "| Total:    |" << right << setw(9) << totalApproved << right << setw(11) << "|" << right << setw(8) << totalDenied << right << setw(10) << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n";
                            }

                        else
                            {
                                cout << "\nAccess denied.\n";
                                cout << "\nOnly parking staff can access the information displayed in this option.\n";
                                cout << "Please choose option 1 for parking information or option 4 to terminate the program.\n";
                            }
                    }

// -------------------------------------------------------------------------
//                     OPTION 3: END OF DAY REPORT
// -------------------------------------------------------------------------
                if (choice == REPORT_CHOICE)
                    {
                        cout << "\nThis option is only accessible to campus parking staff.\n";
                        cout << "\nDo you work for the campus parking department and possess a special employee parking permit?\n";
                        cout << "Enter 1 for Yes or 0 for No: ";
                        cin >> parkingStaffpermit;

                        if (parkingStaffpermit == true)
                            {
                                cout << "\nAccess granted.\n";
                                cout << "\nIn order to get an 'End-of-the-Day' report around closing time, please enter today's date (MM-DD-YYYY): ";
                                cin >> todaysDate;
                                cout << "\nEnd of the Day Revenue Report: " << todaysDate << "\n\n";
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "|" << right << setw(31) << "| Approved Vehicles " << "|" << " Denied Vehicles " << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "| Students: |" << right << setw(9) << (approvedStudents + approvedStudents_h) << right << setw(11) << "|" << right << setw(8) << (deniedStudents + deniedStudents_h) << right << setw(10) << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "| Employees:|" << right << setw(9) << (approvedEmployees + approvedEmployees_h) << right << setw(11) << "|" << right << setw(8) << (deniedEmployees + deniedEmployees_h) << right << setw(10) << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "| Visitors: |" << right << setw(9) << (approvedVisitors + approvedVisitors_h) << right << setw(11) << "|" << right << setw(8) << (deniedVisitors + deniedVisitors_h) << right << setw(10) << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n";
                                cout << "| Total:    |" << right << setw(9) << totalApproved << right << setw(11) << "|" << right << setw(8) << totalDenied << right << setw(10) << "|" << endl;
                                cout << "+-----------+-------------------+-----------------+\n\n";
                                cout << "+-------------------------------------------------+\n";
                                cout << "| Total Revenue:" << right << setw(15) << "$" << totalRevenue << right << setw(16) << "|" << endl;
                                cout << "+-------------------------------------------------+\n\n";

                                for (int zone = 1; zone <= 5; zone++)
                                    {
                                        cout << "+-----------------------------+\n";
                                        if (zone > 0 && zone <= 2)
                                            cout << "| Student zone " << zone << " checked" << right << setw(7) << "|" << endl;
                                        else if (zone > 2 && zone <= 4)
                                            cout << "| Employee zone " << zone << " checked" << right << setw(6) << "|" << endl;
                                        else
                                            cout << "| Visitor zone " << zone << " checked" << right << setw(8) << "|" << endl;
                                        cout << "+-----------------------------+\n";
                                    }
                            }

                        else
                            {
                                cout << "\nAccess denied.\n";
                                cout << "\nOnly parking staff can access the information displayed in this option.\n";
                                cout << "Please choose option 1 for parking information or option 4 to terminate the program.\n";
                            }
                    }

// -------------------------------------------------------------------------
//                      OPTION 4: QUIT CONFIRMATION
// -------------------------------------------------------------------------
                if (choice == QUIT_CHOICE)
                    {
                        cout << "\nAre you sure you want to quit?\n";
                        cout << "Enter 1 for Yes or 0 for No: ";
                        cin >> quitExit;

                        if (quitExit == true)
                            cout << "\nThe program will terminate. Goodbye!\n";
                        else
                            cout << "\nReturning to main menu...\n";
                    }
            } while (!quitExit);

        return 0;
    }



