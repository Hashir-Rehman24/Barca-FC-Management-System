#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <string>
#include <iomanip>
using namespace std;



void clearScreen();
void printTitle();
void printSubMenu(string subMenu);
string mainMenu();
string adminMenu();
void financialDues(int finance[], string name[],string paidAndUnpaidSalary[], int &newPlayerIdx, int &index);
void meetingTime(string meetingTiming[]);
void addManager(string name[], string Ids[],string password[],int finance[],string paidAndUnpaidSalary[], int &index);
void changePassword(string password[],int &index, string &previousPass);
string managerMenu();
void addNewPlayer( int newIdx, string name[], string Ids[], string password[]);
void removePlayer(int &index, int &arraySize,int &newPlayerIdx, string Ids[],string name[],string password[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[],string paidAndUnpaidSalary[]);
void setPlayerStats(int &index, int &newPlayerIdx, string name[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[]);
void showOverallStats(int &index, int &newPlayerIdx,string name[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[]);
bool nameValidation( int newIdx, string name[]);
bool idValidation(int newIdx, string Ids[]);

bool cheakNameInArray(bool nameValidity, int newIdx, string name[]);
string playerMenu(int &index,string name[]);
void playerstats(int &index, string name[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[]);

HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

int main()
{
    string mainOption = "0";
    string adminOption = "0";
    int maxManager = 1;
    string managerOption = "0";
    string playerOption = "0";
    int idxCount = 1;
    int currentPidx = 5;
    string pass1;
    string loginId;


int index;

string name[100] = { "Hashir Rehman", "Ahmad", "","","", "Lionel Messi", "Cristiano Ronaldo", "Neymar", "Roberto Carlos", "Luka Modric",
"Kroos", "De Bruyne", "Van Dijk", "Ashraf Hakimi", "Miltiao", "Martinez"};
string Ids[100] = { "admin1010@gmail.com", "manager1@gmail.com", "","", "", "messi@gmail.com", "ronaldo@gmail.com", "neymar@gmail.com",
"roberto@mail.com", "modric@gmail.com", "kroos@gmail.com","deburyne@gamil.com", "vandijk@gmail.com", "hakimi@gamil.com",
"miltiao@gmail.com", "martinez@gmail.com"};
string password[100] = { "barca00", "ahmad00", "","", "", "goat00", "cr700", "prince00", "carlos00", "modric00", "kross00", "bruyne00", "dijk00", "hakimi00"
"miltiao00", "martinez00"};
string paidAndUnpaidSalary[100] = {"", "paid", "","", "", "paid", "paid", "unpaid" , "paid", "unpaid", "unpaid", "paid", "paid", "paid", "paid", "unpaid"};
string meetingTiming[4] = {"13", "Octuber", "2024", "3pm"};
string playerPosition[100] = { "", "", "", "", "","RW", "ST", "LW", "LB", "CM", "CM", "CAM", "CB", "RB", "CB", "GK" };
int pac[100]={ -1, -1, -1 ,-1 ,-1, 79, 81, 92, 91, 72, 69, 74, 81, 92, 86, 85};
int shoot[100]={-1, -1, -1, -1, -1, 85, 92, 84, 83, 76, 81, 88, 60, 75, 50, 83};
int pass[100]={ -1, -1, -1, -1, -1,87, 78, 80, 83, 92, 89, 93, 71, 79, 70, 82};
int dribling[100]={-1, -1, -1, -1, -1, 94, 85, 95, 80, 87, 82, 87, 73, 80, 72, 85};
int defence[100]={-1, -1, -1, -1, -1, 33, 34, 30, 85, 72, 73, 65, 92, 75, 86, 58};
int physice[100]={-1, -1, -1, -1,-1, 68, 80, 56, 86, 66, 70, 77, 87, 78, 82, 83};
int finance[100] = {150000, 50000, 0,0,0 , 200000, 210000, 180000, 160000,140000, 155000, 184000, 80000, 96000, 100000, 110000 };

string notices = "\033[38;5;15mFocus on Expanding";
string previousPass;
int newPlayerIdx = 15;

    while(true)
    {   
        clearScreen();
        printSubMenu( "Main");
        mainOption = mainMenu();


        if ( mainOption == "1")
        {
            clearScreen();
            printSubMenu( "Login Screen");
            cout << "\033[38;5;45mEnter Login Id\033[38;5;15m: ";
            cin >> loginId;
            cout << "\033[38;5;45mEnter Password\033[38;5;15m: ";
            cin >> pass1; 

            if ( (loginId == Ids[0]) && ( pass1 == password[0]))
            {
                
                bool adminLoop = true;
                while (adminLoop)
                {
                    clearScreen();
                    printSubMenu(" Admin");
                    cout << "Welcome " << name[0] << endl << endl;
                    adminOption = adminMenu();

                    while (adminOption != "7")
                    {
                        if (adminOption == "1")
                        {
                            index = 0;
                            clearScreen();
                            financialDues(finance,name,paidAndUnpaidSalary,newPlayerIdx,index);
                        }
                        
                        else if (adminOption == "2")
                        {
                            clearScreen();
                            meetingTime(meetingTiming);
                        }
                        else if (adminOption == "4")
                        {
                            if ( maxManager  != 2)
                            {
                                index = 2;
                                clearScreen();
                                addManager(name, Ids,password,finance,paidAndUnpaidSalary,index);
                                maxManager ++;
                                break;
                            }
                            else
                            {
                                clearScreen();
                                cout << "\033[38;5;196mYou can't Hire More Managers..\033[38;5;208m!" << endl << endl;
                                cout << "\033[38;5;45mPress Any Key To Continue\033[38;5;15m: ";
                                getch();

                            }

                        }

                        else if (adminOption == "5")
                        {
                            clearScreen();
                            cout << "\033[38;5;45mEnter any Notices You Want to Display to Every User\033[38;5;15m: ";
                            cin.ignore();
                            getline(cin, notices);
                            
                        }
                        else if (adminOption == "6")
                        {
                            index = 0;
                            changePassword(password,index,previousPass);
                            
                        }


                        if (adminOption > "7")
                        {
                            cout << "\033[38;5;196Invalid Option" << endl;
                            cout << "\033[38;5;45mPress any key to continue..\033[38;5;208m!" << endl;
                            getch();
                            
                        }
                        break;
                        
                    }
                    
                    if (adminOption == "7")
                    {
                        adminLoop = false;
                    }
                }
            }

            else
            {
                cout << "\033[38;5;196mYou Have Entered Wrong Credentials: " << endl;
                cout << "\033[38;5;45mPress any key to go back.." << endl;
                getch();
            }
        }

        //Manager Work


        else if ( mainOption == "2")
        {
            index = 1;

            clearScreen();
            printSubMenu( "Login Screen");
            cout << "\033[38;5;45mEnter Login Id\033[38;5;15m: ";
            cin >> loginId;
            cout << "\033[38;5;45mEnter Password\033[38;5;15m: ";
            cin >> pass1;
            
            if((((loginId == Ids[1] ) && (pass1 == password[1]))  || ((loginId == Ids[2] ) && (pass1 == password[2]))))
            {

                if (loginId == Ids[2])
                {
                    index = 2;
                }
                bool menuLoop = true;
                while(menuLoop)
                {
                    clearScreen();
                    printSubMenu( "Manager");
                    cout << "Admin Notice Board: "<< notices << endl << endl;
                    managerOption = managerMenu();

                    while ( managerOption != "7")
                    {
                        if (managerOption == "1")
                        {   
                            clearScreen();
                            index = 15;
                            newPlayerIdx = idxCount + index;
                            addNewPlayer(newPlayerIdx,name, Ids,password);
                            idxCount = idxCount + 1;
                        }
                        else if (managerOption == "2")
                        {
                            int arraysize = 100;
                            clearScreen();
                            index = 3;
                            removePlayer(index,arraysize,newPlayerIdx, Ids,name, password, playerPosition, pac, shoot,pass, dribling,defence,physice,paidAndUnpaidSalary);
                            idxCount = idxCount - 1;
                            newPlayerIdx --;
                        }
                        else if (managerOption == "3")
                        {
                            clearScreen();
                            index = 5;
                            setPlayerStats(index,newPlayerIdx,name,playerPosition,pac,shoot, pass,dribling,defence,physice);

                        }
                        else if (managerOption == "4")
                        {
                            clearScreen();
                            index = 5;
                            showOverallStats( index,newPlayerIdx,name,playerPosition,pac,shoot,pass,dribling,defence,physice);
                        }
                        else if( managerOption == "5")
                        {
                            clearScreen();
                            cout << "\033[38;5;45mMeeting Will be held on\033[38;5;15m: ";
                            for(int x = 0; x < 3; x++)
                            {
                                cout << meetingTiming[x] << " ";
                            }
                                cout << "at " << meetingTiming[3] << endl;
                                cout << "\033[38;5;45mPress Any Key to Go back\033[38;5;15m: ";
                                getch();

                        }
                        else if (managerOption == "6")
                        {
                            index = 1;
                            if (loginId == Ids[2])
                            {
                                index = 2;
                            }
                            changePassword( password,index,previousPass);

                        }
                        if(managerOption > "7")
                        {
                            cout << "\033[38;5;196mInvalid Option" << endl;
                            cout << "\033[38;5;45mPress any key to continue..!" << endl;
                            getch();
                            
                        }
                        break;
                    }

                    if(managerOption == "7")
                    {
                        menuLoop = false;
                    }
                }
                

            }
            else
            {
                cout << "\033[38;5;196mYou Have Entered Wrong Credentials: " << endl;
                cout << "\033[38;5;45mPress any key to go back.." << endl;
                getch();                
            }
        }

        // Trainer Work

        else if (mainOption == "3")
        {
            clearScreen();
            cout << "\033[38;5;196mTrainer Option is not defined Yet" << endl;
            cout << "\033[38;5;45mPress any key to continue..\033[38;5;208m!" << endl;
            getch(); 
        }

        // PLayer Work

        else if (mainOption == "4")
        {
            bool playerLoop = true;
            if(playerLoop)
            {
                clearScreen();
                printSubMenu( "Login ");
                cout << "\033[38;5;45mEnter Login Id\033[38;5;15m: ";
                cin >> loginId;
                cout << "\033[38;5;45mEnter Password\033[38;5;15m: ";
                cin >> pass1;

                for (int j = 5; j <= newPlayerIdx; j++ )
                {
                    if((loginId == Ids[j] && pass1 == password[j]))
                    {
                        currentPidx = j;
                        playerLoop = false;
                        break;
                        
                    }
                } 
            }
            if(playerLoop)
            {
                cout << "\033[38;5;196mYou Have Entered Wrong Credentials: " << endl;
                cout << "\033[38;5;45mPress any key to go back.." << endl;
                getch();
            }
            while (playerLoop == false)
            {
                index = currentPidx;
                clearScreen();
                printSubMenu(" Player ");
                cout << "Welcome " << name[index] << endl;
                cout << "Admin Notice Board: "<< notices << endl << endl;
                playerOption = playerMenu(index,name);
                while (playerOption != "5")
                {
                    if (playerOption == "1")
                    {
                        clearScreen();
                        index = currentPidx;
                        playerstats( index,name, playerPosition,pac, shoot,pass,dribling, defence,physice);
                        break;
                    }

                    else if (playerOption == "2")
                    {
                        clearScreen();
                        index = 5;
                        showOverallStats( index,newPlayerIdx,name,playerPosition,pac,shoot,pass,dribling,defence,physice);

                    }
                    else if (playerOption == "3")
                    {
                        clearScreen();
                        cout << "\033[38;5;45mMeeting Will be held on\033[38;5;15m: ";
                        for(int x = 0; x < 3; x++)
                        {
                            cout << meetingTiming[x] << " ";
                        }
                        cout << "at " << meetingTiming[3] << endl;
                        cout << "\033[38;5;45mPress Any Key to Go back\033[38;5;15m: ";
                        getch();
                    }
                    else if(playerOption == "4")
                    {
                        clearScreen();
                        index = currentPidx;
                        changePassword( password,index,previousPass);
                    }
                    break;
                }
                
                if (playerOption == "5")
                {
                    playerLoop = true;      // to off player loop 
                }
            }
        }

        // User Work

        else if (mainOption == "5")
        {
            clearScreen();
            cout << "\033[38;5;196mUser Option is not defined Yet" << endl;
            cout << "\033[38;5;45mPress any key to continue..\033[38;5;208m!" << endl;
            getch(); 
        }

        else if (mainOption == "6")
        {
            return 0;
        }
        else
        {
            clearScreen();
            cout << "\033[38;5;196mInvalid Option" << endl;
            cout << "\033[38;5;45mPress any key to continue..\033[38;5;208m!" << endl;
            getch();
        }
        
    }


}




void clearScreen()
{
    system("cls");
    printTitle();
}
void printTitle()
{
    SetConsoleTextAttribute(h, 6);
cout << "\033[38;5;220m ________________________________________________________________________________" << endl;
cout << "\033[38;5;220m|________________________________________________________________________________|" << endl;
cout << "||\t\t\033[38;5;220m                (                      (             \t\t||" << endl;  
cout << "||\t\t\033[38;5;214m  (     (      )\\ )   (     (         )\\ )   (         \t\t||" << endl;  
cout << "||\t\t\033[38;5;208m ( )\\    )\\    (()/(   )\\    )\\       (()/(   )\\    \t\t||" << endl;  
cout << "||\t\t\033[38;5;202m)((_)((((_)(   /(_))(((_)((((_)(      /(_))(((_)      \t\t||" << endl; 
cout << "||\t\t\033[38;5;196m((\033[m_\033[38;5;196m)\033[m_\033[38;5;196m ())\\\033[m_\033[38;5;196m )\\ (\033[m_\033[38;5;196m))  )\\\033[m___\033[38;5;196m )\\ \033[m_\033[38;5;196m/)     (\033[m_\033[38;5;196m))\033[m_\033[38;5;196m|)\\\033[m___\033[38;5;196m  \t\t||" << endl;  
cout << "\033[38;5;196m||\t\t\033[m | _ )   / \\   | _ \\  / __|  /_\\      | |_   / __|    \t\t\033[38;5;196m||" << endl;  
cout << "\033[38;5;196m||\t\t\033[m | _ \\  / _ \\  |   / | (__  / _ \\     | __| | (__     \t\t\033[38;5;196m||" << endl;  
cout << "\033[38;5;196m||\t\t\033[m |___/ /_/ \\_\\ |_|_\\  \\___|/_/ \\_\\    |_|    \\___|\t\t\033[38;5;196m||" << endl ;
cout << "||______________________________________________________________________________||" << endl<< endl << endl;
}
void printSubMenu(string subMenu)
{
    
    string totalMenu = subMenu + "  Menu";

    cout << "\033[38;5;45m\t\t\t\t   " << totalMenu << endl;
    cout << "\t\t   _____________________________________________" << endl << endl;
}


string mainMenu()
{  
    string mainOption;

    cout << "\033[38;5;15m1)\033[38;5;40m     Admin" << endl;
    cout << "\033[38;5;15m2)\033[38;5;40m     Manager" << endl;
    cout << "\033[38;5;15m3)\033[38;5;40m     Trainer" << endl;
    cout << "\033[38;5;15m4)\033[38;5;40m     Players" << endl;
    cout << "\033[38;5;15m5)\033[38;5;40m     Users" << endl;
    cout << "\033[38;5;15m6)\033[38;5;40m     Exit" << endl << endl;
    cout << "\033[38;5;45mChoose the option\033[38;5;15m: ";
    cin >> mainOption;

    return mainOption;

}
string adminMenu()
{
    string adminOption;

    cout << "\033[38;5;15m1)\033[38;5;40m     Financial Dues" << endl;
    cout << "\033[38;5;15m2)\033[38;5;40m     Set Meeting Timing" << endl;
    cout << "\033[38;5;15m3)\033[38;5;40m     Match Details" << endl;
    cout << "\033[38;5;15m4)\033[38;5;40m     Signing Id To Manager" << endl;
    cout << "\033[38;5;15m5)\033[38;5;40m     Notices" << endl;
    cout << "\033[38;5;15m6)\033[38;5;40m     Change Password" << endl;
    cout << "\033[38;5;15m7)\033[38;5;40m     Back to Main Menu" << endl << endl;
    
    cout << "\033[38;5;45mChoose the option\033[38;5;15m: ";
    cin >> adminOption;

    return adminOption;

}
void financialDues(int finance[], string name[],string paidAndUnpaidSalary[], int &newPlayerIdx, int &index)
{
    SetConsoleTextAttribute(h, 4);
    cout << "\033[38;5;196m      " << setw(30) << left << "Name" << setw(20) << left << "Paid & Unpaid" << setw(12) << left << "Salary" << endl << endl;
    for(int i = index; i <= newPlayerIdx; i ++)
    {
        if (finance[i] != 0)
        {
            SetConsoleTextAttribute(h, 7);
            cout << "\033[38;5;15m      " << setw(30) << left << name[i] << setw(20) << left << paidAndUnpaidSalary[i] << setw(12) << left << finance[i] << " $" <<endl;
        }
    }
    cout << endl << "\033[38;5;45mEnter any key to Exit..";
    getch();    
}
void meetingTime(string meetingTiming[])
{
    cout << "\t\t\tSet Meeting Time" << endl;
    cout << "\033[38;5;45mEnter Meeting Date\033[38;5;15m: ";
    cin >> meetingTiming[0];
    cout << "\033[38;5;45mEnter Meeting Month\033[38;5;15m: ";
    cin >> meetingTiming[1];
    cout << "\033[38;5;45mEnter Meeting Year\033[38;5;15m: ";
    cin >> meetingTiming[2];
    cout << "\033[38;5;45mEnter Meeting Time\033[38;5;15m: ";
    cin >> meetingTiming[3];

    cout << "\n\033[38;5;45m Meeting Time has been set.\nNow You can go back by pressing Any key: ";
    getch();
}
void addManager(string name[], string Ids[],string password[],int finance[],string paidAndUnpaidSalary[], int &index)
{
    bool nameValidity = true;
    bool idValidity = true;
    do
    {
        cout << "\033[38;5;45mEnter Name of Manager\033[38;5;15m: ";
        cin.ignore();
        getline(cin , name[index]);
        nameValidity = nameValidation(index, name);
    }
    while(nameValidity != true);

    do
    {
        cout << "\033[38;5;45mEnter unique Id\033[38;5;15m: ";
        cin >> Ids[index];
        idValidity = idValidation(index, Ids);

    }
    while(idValidity != true);

    cout << "\033[38;5;45mEnter Password For New Manager\033[38;5;15m: ";
    cin >> password[index];
    cout << "\033[38;5;45mEnter Salary of New Manager\033[38;5;15m: ";
    cin >> finance[index];
    cout << "\033[38;5;45mEnter Salary (paid or unpaid)\033[38;5;15m:";
    cin >> paidAndUnpaidSalary[index];
    cout << endl << "\033[38;5;40mCongratulations!  New Manager Have been Hired..." << endl << endl;
    cout << "\033[38;5;45mPress any Key to go Back";
    getch();
}
void changePassword(string password[],int &index, string &previousPass)
{
    clearScreen();
    while(true)
    {
        cout << "\033[38;5;45mEnter your Previous Password\033[38;5;15m: ";
        cin >> previousPass;
        if (previousPass != password[index])
        {
            cout << "\033[38;5;196mWrong Password. Try Again...!" << endl;
            cout << "\033[38;5;45mPress kay to go back.";
            getch();
            break;
        }
        cout << "\033[38;5;45mEnter New Password\033[38;5;15m: ";
        cin >> password[index];
        cout << "\033[38;5;40mPassword Changed Succesfully." << endl;
        cout << "\033[38;5;45mPress kay to go back.";
        getch();
        
        break;
    }
}


string managerMenu()
{
    string managerOption;

    cout << "\033[38;5;15m1)\033[38;5;40m     Add New Player" << endl;
    cout << "\033[38;5;15m2)\033[38;5;40m     Remove Player" << endl;
    cout << "\033[38;5;15m3)\033[38;5;40m     Set Players Stats" << endl;
    cout << "\033[38;5;15m4)\033[38;5;40m     Show OverAll Stats" << endl;
    cout << "\033[38;5;15m5)\033[38;5;40m     Team Meating AnounceMent" << endl;
    cout << "\033[38;5;15m6)\033[38;5;40m     Change Password" << endl;
    cout << "\033[38;5;15m7)\033[38;5;40m     Back to Main Menu" << endl << endl;
    
    cout << "\033[38;5;45mChoose the option\033[38;5;15m: ";
    cin >> managerOption;

    return managerOption;    
}
void addNewPlayer( int newIdx, string name[], string Ids[], string password[])
{
    bool nameValidity = true;
    bool idValidity = true;
    do
    {
        cout << "\033[38;5;45mEnter Name of Player\033[38;5;15m: ";
        cin.ignore();
        getline(cin , name[newIdx]);
        nameValidity = nameValidation(newIdx, name);
        nameValidity = cheakNameInArray(nameValidity,newIdx, name);
    }
    while(nameValidity != true);

    do
    {
        cout << "\033[38;5;45mEnter unique Id (Space Not allowed)\033[38;5;15m: ";
        cin >> Ids[newIdx];
        idValidity = idValidation(newIdx, Ids);

    }
     while(idValidity != true);

    cout << "\033[38;5;45mEnter Password For this player\033[38;5;15m: ";
    cin >> password[newIdx]; 
    cout << endl << "\033[38;5;40mCongratulations!  New Player is added into the team..." << endl;
    cout << "You Can Update Stats Of PLayer Later On his Performance." << endl << endl;
    cout << "\033[38;5;45mPress any Key to go Back\033[38;5;15m";
    getch();

}
bool nameValidation(int newIdx, string name[])
{
    string cheakName = name[newIdx];
    int asciiCharacter;
    for ( int i = 0; cheakName[i] != '\0';i++ )
    {
        asciiCharacter = cheakName[i];

        if ( ((asciiCharacter >= 65 && asciiCharacter <= 90) || (asciiCharacter >= 97 && asciiCharacter <= 122)) || asciiCharacter == 32 )
        {
            continue;
        }
        else
        {
            cout << "\033[38;5;196mYou Have Enter Wrong Credential!..." << endl;
            return false;
        }
    }

    return true;
}
bool cheakNameInArray(bool nameValidity, int newIdx, string name[])
{
    bool cheakNameExist = true;

    if (nameValidity)
    {
        for (int i = 0; i < newIdx; i++)
        {
            if( name[i] == name[newIdx])
            {
                cout << "\033[38;5;196mName Already Exist.." << endl;
                cheakNameExist = false;
            }
        }
    }
    else
    {
        return false;
    }
    return cheakNameExist;

}
bool idValidation(int newIdx, string Ids[])
{
    string cheakId = Ids[newIdx];
    bool atTheRate = false;
    bool dot = false; 
    bool sameId = false;
    int i = 0;
    while (cheakId[i] != '\0')
    {

        if (cheakId[i] == '@')
        {
            atTheRate = true;
        }
        else if (cheakId[i] == '.')
        {
            dot = true;
        }
        i = i + 1;
    }
    for ( int j = newIdx - 1 ; j >= 0; j--)
    {
        if ( Ids[newIdx] != Ids[j])
        {
            sameId = true;
        }
        if (Ids[newIdx] == Ids[j])
        {
            sameId = false;
            break;
        }
    }

    if ((dot && atTheRate) && (sameId))
    {
        return true;
    }
    else
    {
        cout << "\033[38;5;196mYou Have Enter Wrong Credentials!..." << endl;
        return false;
    }
}
void removePlayer(int &index, int &arraySize,int &newPlayerIdx, string Ids[],string name[],string password[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[],string paidAndUnpaidSalary[])
{
    bool mainLoop = false;
    string removeId;
    while(true)
    {
        index = 3;
        cout << "\033[38;5;45mEnter Id Of The player or Trainer\033[38;5;15m: ";
        cin >> removeId;

        for (int i = index; i != arraySize; i++)
        {
            index = index + 1;

            if (Ids[index] == removeId)
            {
                for (int i = index; i <= newPlayerIdx; i++) 
                {
                    Ids[i] = Ids[i + 1];
                    name[i] = name [i + 1];
                    password[i] = password[i + 1];
                    pac[i] = pac[i + 1];
                    shoot[i] = shoot[i + 1];
                    pass[i] = pass[i + 1];
                    dribling[i] = dribling[i + 1];
                    defence[i] = defence[i + 1];
                    physice[i] = physice[ i + 1];
                    playerPosition[i] = playerPosition[i + 1];
                    paidAndUnpaidSalary[i] = paidAndUnpaidSalary[i + 1];
                }
                cout << "\033[38;5;40mSuccesfully Removed.!" << endl << endl;
                cout << "\033[38;5;45mPress Any Key to Go back\033[38;5;15m";
                mainLoop = true;
                getch();
                break;
            
            }

        }

        if (mainLoop)
        {
            break;
        }
        cout << "\033[38;5;196mUnique Id Does Not Matches." << endl;
        cout << "Try Again" << endl;

    }
}
void setPlayerStats(int &index, int &newPlayerIdx, string name[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[])
{
    bool mainLoop = false;
    int statsOption = 0;
    string playerName = "";

    while(true)
    {    
        cout << "\033[38;5;45mEnter Name of Player\033[38;5;15m: " << endl;
         cin.ignore();
        getline(cin, playerName);

        for( int i = index; i <= newPlayerIdx; i++ )
        {
            if( playerName == name[i] )
            {
                clearScreen();
                cout << "\033[38;5;40mWhich Stat You Want to edit? " << endl << endl;
                cout << "1 )    Pacc" << endl;
                cout << "2 )    Shoot" << endl;
                cout << "3 )    Pass" << endl;
                cout << "4 )    Dribling" << endl;
                cout << "5 )    Defence" << endl;
                cout << "6 )    Phisyche" << endl;
                cout << "7 )    Position" << endl;
                cout << "8 )    All Stats" << endl;
                cout << "9 )    Back to Menu" << endl << endl;
                cout << "\033[38;5;45mEnter Option B/W (1 and 9)\033[38;5;15m: " << endl << endl;
                cin >> statsOption;

                               
                if (statsOption == 1)
                {
                    cout << "\033[38;5;45mEnter Pacc of " << name[i] << "\033[38;5;15m: ";
                    cin >> pac[i];
                }                 
                if (statsOption == 2)
                {
                    cout << "\033[38;5;45mEnter Shoot of " << name[i] << "\033[38;5;15m: ";
                    cin >> shoot[i];
                }
                
                else if (statsOption == 3)
                {
                    cout << "\033[38;5;45mEnter Pass of " << name[i] << "\033[38;5;15m: ";
                    cin >> pass[i];
                }                
                
                else if (statsOption == 4)
                {
                    cout << "\033[38;5;45mEnter Dribling of " << name[i] << "\033[38;5;15m: ";
                    cin >> dribling[i];
                }                
                
                else if (statsOption == 5)
                {
                    cout << "\033[38;5;45mEnter Defence of " << name[i] << "\033[38;5;15m: ";
                    cin >> defence[i];
                }                
                
                else if (statsOption == 6)
                {
                    cout << "\033[38;5;45mEnter Physice of " << name[i] << "\033[38;5;15m: ";
                    cin >> physice[i];
                }

                else if (statsOption == 7)
                {
                    cout << "\033[38;5;45mEnter POsition of " << name[i] << "\033[38;5;15m: ";
                    cin >> playerPosition[i];
                }                
                
                else if (statsOption == 8)
                {
                    cout << "\033[38;5;45mEnter Pacc of " << name[i] << "\033[38;5;15m: ";
                    cin >> pac[i];
                    cout << "\033[38;5;45mEnter Pass of " << name[i] << "\033[38;5;15m: ";
                    cin >> pass[i];
                    cout << "\033[38;5;45mEnter Shoot of " << name[i] << "\033[38;5;15m: ";
                    cin >> shoot[i];
                    cout << "\033[38;5;45mEnter Dribling of " << name[i] << "\033[38;5;15m: ";
                    cin >> dribling[i];
                    cout << "\033[38;5;45mEnter Defence of " << name[i] << "\033[38;5;15m: ";
                    cin >> defence[i];
                    cout << "\033[38;5;45mEnter Physice of " << name[i] << "\033[38;5;15m: ";
                    cin >> physice[i];
                    cout << "\033[38;5;45mEnter Role of " << name[i] << "\033[38;5;15m:";
                    cin >> playerPosition[i];

                }                
                
                else if (statsOption == 9)
                {
                    mainLoop = true;
                    break;
                }

                cout << "\033[38;5;40mStats Updated Sucessfully!.." << endl;
                cout << "\033[38;5;45mPress Any Key to Exit\033[38;5;15m" << endl;
                mainLoop = true;
                getch();
                break;
                
            }

        }
        
        if (mainLoop)
        {
            break;
        }
        cout << "\033[38;5;196mNO player is Found with this Name\033[38;5;15m: " << playerName << endl;
        cout << "You have spelled wrong. Try again..." << endl << endl;
    }


}
void showOverallStats(int &index, int &newPlayerIdx,string name[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[])
{
    
    cout << "\033[38;5;196m   " << setw(30) << left << "Name" << setw(12) << left << "Position" << setw(9) << left << "PAC" << setw(9) << left << "SHO" << setw(9) << left << "PAS" << setw(9) << left << "DRI" << setw(9) << left << "DEF" << setw(9) << left << "PHY" << endl << endl;
    SetConsoleTextAttribute(h, 7);
    for(int i = index; i <= newPlayerIdx; i ++)
    {
        cout << "\033[38;5;15m   " << setw(30) << left<<name[i] << setw(12) << left  <<playerPosition[i] << setw(9) << left  << pac[i] << setw(9) << left << shoot[i] << setw(9) << left << pass[i] << setw(9) << left << dribling[i] << setw(9) << left << defence[i] << setw(9) << left << physice[i] << endl;
    }
    cout << endl << "\033[38;5;45mEnter any key to Exit..";
    getch();
}

string playerMenu(int &index,string name[])
{  
    string playerOption;

    cout << "\033[38;5;15m1)\033[38;5;40m     Show \033[38;5;15m" << name[index] << " \033[38;5;40mStats"<< endl;
    cout << "\033[38;5;15m2)\033[38;5;40m     Show Overall Stats" << endl;
    cout << "\033[38;5;15m3)\033[38;5;40m     Meeting Timing" << endl;
    cout << "\033[38;5;15m4)\033[38;5;40m     Change Password" << endl;
    cout << "\033[38;5;15m5)\033[38;5;40m     Exit" << endl << endl;
    cout << "\033[38;5;45mChoose the option\033[38;5;15m: ";
    cin >> playerOption;

    return playerOption;

}
void playerstats(int &index, string name[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[])
{
     cout << "\033[38;5;196m   " << setw(30) << left << "Name" << setw(12) << left << "Position" << setw(5) << left << "PAC" << setw(5) << left << "SHO" << setw(5) << left << "PAS" << setw(5) << left << "DRI" << setw(5) << left << "DEF" << setw(5) << left << "PHY" << endl << endl;
    
    cout << "\033[38;5;15m   " << setw(30) << left<<name[index] << setw(12) << left  <<playerPosition[index] << setw(5) << left  << pac[index] << setw(5) << left << shoot[index] << setw(5) << left << pass[index] << setw(5) << left << dribling[index] << setw(5) << left << defence[index] << setw(5) << left << physice[index] << endl;

    cout << endl << "\033[38;5;45mEnter any key to Exit..";
    getch();
}
