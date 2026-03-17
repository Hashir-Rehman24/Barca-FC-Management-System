Barca FC Management System
⚽ Passion for the game meets the logic of code! Barca FC Management System is a robust, console-based C++ application designed to simulate the backend management of a professional football club. It leverages core computer science concepts—such as Role-Based Access Control (RBAC), array manipulation, and persistent file I/O—to deliver a scalable and interactive terminal experience.

✨ Core Features
Role-Based Access Control (RBAC): Secure login portals tailored for Admins, Managers, Players, and Fans.

Admin Oversight: Complete control over global notices, meeting schedules, club funds, and manager hiring.

Manager Dashboard: Dynamic roster control allowing managers to add/remove players and actively update player statistics (Pace, Shooting, Passing, Dribbling, Defense, Physical).

Persistent Data Storage: Utilizes C++ <fstream> to save and load user credentials, financial data, and player stats across sessions so no data is lost when the program closes.

Interactive UI: Features a custom-styled Windows console interface with color-coded menus and formatted data tables for excellent readability.

🛠️ Tech Stack
Language: Native C++

Core Libraries: <iostream>, <fstream> (File Handling), <Windows.h> (Console UI/Colors), <iomanip> (Data Formatting), <string>, <conio.h>

📥 Installation & Setup Instructions
To run this project locally on your machine, you must download the source code along with its required database files.

Step 1: Download the Files
You need to download the main C++ file and the specific text files used for database storage.

Download Barca_FC.cpp (The main source code).

CRITICAL: You must also download the following database files and place them in the exact same folder as your .cpp file:

MainData.txt (Stores login credentials and core user info)

AllVariable.txt (Stores global system variables, funds, and notices)

(Note: If you have other stat files like pacc.txt, shoot.txt, etc., ensure they are in this folder as well. If they are missing, the program will generate them upon first save).

Step 2: Compile the Code
Open your terminal or command prompt, navigate to the folder where you saved the files, and compile the code using a standard C++ compiler (like GCC/MinGW):

Bash
g++ Barca_FC.cpp -o BarcaFC.exe
Step 3: Run the Application
Once compiled successfully, run the executable:

Bash
./BarcaFC.exe
(If you are on Windows Command Prompt, you can just type BarcaFC and hit Enter).

💡 Developer Notes
This project was built to understand how management systems operate at their core, replacing manual, inefficient tracking with a structured, automated solution.