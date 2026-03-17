//Barca FC


#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;



void clearScreen(); //clear screen
void printTitle(); // print title
void printSubMenu(string subMenu); // print submenu
string mainMenu(); // take input for menu
string adminMenu(); // take input for admin menu
void financialDues(int finance[], string name[],string paidAndUnpaidSalary[], int &newPlayerIdx, int &index); // shows financial dues
void meetingTime(string meetingTiming[]); // set meeting timings
void addManager(string name[], string Ids[],string password[],int finance[],string paidAndUnpaidSalary[], int &index); // add new manager: max is 2
void changePassword(string password[],int &index, string &previousPass); // use to update passwords
string managerMenu();  // take input for manager menu
void addNewPlayer( int newIdx, string name[], string Ids[], string password[]); // use to add new player in team
void removePlayer(int &index, int &arraySize,int &newPlayerIdx, string Ids[],string name[],string password[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[],string paidAndUnpaidSalary[]); // use to remove player
void setPlayerStats(int &index, int &newPlayerIdx, string name[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[]); // use to set player stats
void showOverallStats(int &index, int &newPlayerIdx,string name[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[]); // to display overall stats
bool nameValidation( int newIdx, string name[]); // cheak name in validation
bool idValidation(int newIdx, string Ids[]); // id validation must have @ and .

bool cheakNameInArray(bool nameValidity, int newIdx, string name[]); // cheak name in array
string playerMenu(int &index,string name[]);  // take input from player menu
void playerstats(int &index, string name[], string playerPosition[], int pac[], int shoot[], int pass[], int dribling[], int defence[],int physice[]); // only prints player stat
char UserSignUP( int newIdx, string name[], string Ids[], string password[]); // sign up and sign in function
string userMenu(); // take input from user menu
void showMatchTiming(); // displays match timings

//File handling Funtions

bool loadStatsFromFile(int pac[], int shoot[], int pass[], int dribling[], int defence[], int physice[], int finance[],string playerPosition[], int &newPlayerIdx);
bool loadVariablesFromFile(int &maxManager, int &idxCount, int &UidxCount,int &currentPidx, int &index,int &newPlayerIdx,int &newUserIdx,int &funds,string &notices,string meatingTiming[]);
bool storeStatsFromFile(int pac[], int shoot[], int pass[], int dribling[], int defence[], int physice[], int finance[],string playerPosition[], int &newPlayerIdx);
bool loadMainInfoFromFile(string name[], string Ids[], string password[],string paidAndUnpaid[],int &NewPlayerIdx);
bool storeVariablesToFile(int &maxManager, int &idxCount, int &UidxCount,int &currentPidx, int &index,int &newPlayerIdx,int &newUserIdx,int &funds,string &notices,string meatingTiming[]);
bool storeMainInfoToFile(string name[], string Ids[], string password[],string paidAndUnpaid[],int &NewPlayerIdx);

string getdataOfComa(string record, int field); // use to seperate coma from file as comma separated file

HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

int main()
{
    string mainOption = "0";
    string adminOption = "0";
    int maxManager = 1;
    string managerOption = "0";
    string playerOption = "0";
    string userOption = "0";
    int idxCount = 1;
    int UidxCount = 1;
    int currentPidx = 5;
    string pass1;
    string loginId;
    


    int index =0;

    string name[100];
    string Ids[100];
    string password[100];
    string paidAndUnpaidSalary[100];
    string meetingTiming[4] = {"13", "Octuber", "2024", "3pm"};
    string playerPosition[100] = { "", "", "", "", "","RW", "ST", "LW", "LB", "CM", "CM", "CAM", "CB", "RB", "CB", "GK" };
    int pac[100];
    int shoot[100];
    int pass[100];
    int dribling[100];
    int defence[100];
    int physice[100];
    int finance[100];
    
    string notices = "\033[38;5;15mFocus on Expanding";
    string previousPass;
    int newPlayerIdx = 15;
    int newUserIdx= 30;
    int funds = 8000000;
    loadStatsFromFile( pac, shoot, pass,dribling,defence,physice,finance,playerPosition,newPlayerIdx);
    loadMainInfoFromFile(name,Ids,password,paidAndUnpaidSalary,newUserIdx);
    loadVariablesFromFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
    storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
    
    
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
                            cout << endl << "\033[38;5;45mTotal Funds Are\033[38;5;15m:" << funds;
                            cout << endl << "\033[38;5;45mEnter any key to Exit..";
                            getch(); 
                            storeStatsFromFile( pac, shoot, pass,dribling,defence,physice,finance,playerPosition,newPlayerIdx);
                            storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
                        }
                        
                        else if (adminOption == "2")
                        {
                            clearScreen();
                            meetingTime(meetingTiming);
                            storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
                        }
                        else if (adminOption == "4")
                        {
                            if ( maxManager  != 2)
                            {
                                index = 2;
                                clearScreen();
                                addManager(name, Ids,password,finance,paidAndUnpaidSalary,index);
                                maxManager ++;
                                storeMainInfoToFile(name, Ids,password,paidAndUnpaidSalary,newUserIdx);
                                storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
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
                            storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
                            
                        }
                        else if (adminOption == "6")
                        {
                            index = 0;
                            changePassword(password,index,previousPass);
                            storeMainInfoToFile(name, Ids,password,paidAndUnpaidSalary,newUserIdx);
                            storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
                            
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
                            storeStatsFromFile( pac, shoot, pass,dribling,defence,physice,finance,playerPosition,newPlayerIdx);
                            storeMainInfoToFile(name, Ids,password,paidAndUnpaidSalary,newUserIdx);
                            storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
                        }
                        else if (managerOption == "2")
                        {
                            int arraysize = 100;
                            clearScreen();
                            index = 3;
                            removePlayer(index,arraysize,newPlayerIdx, Ids,name, password, playerPosition, pac, shoot,pass, dribling,defence,physice,paidAndUnpaidSalary);
                            idxCount = idxCount - 1;
                            newPlayerIdx --;
                            storeStatsFromFile( pac, shoot, pass,dribling,defence,physice,finance,playerPosition,newPlayerIdx);
                            storeMainInfoToFile(name, Ids,password,paidAndUnpaidSalary,newUserIdx);
                            storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
                        }
                        else if (managerOption == "3")
                        {
                            clearScreen();
                            index = 5;
                            setPlayerStats(index,newPlayerIdx,name,playerPosition,pac,shoot, pass,dribling,defence,physice);
                            storeStatsFromFile( pac, shoot, pass,dribling,defence,physice,finance,playerPosition,newPlayerIdx);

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
                            storeMainInfoToFile(name, Ids,password,paidAndUnpaidSalary,newUserIdx);
                            storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);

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
                        storeMainInfoToFile(name, Ids,password,paidAndUnpaidSalary,newUserIdx);
                        storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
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
            string signupOption;
            char purchase;
            while (signupOption != "3")
            {
                clearScreen();
                printSubMenu( "Signup & Login ");
                cout << "\033[38;5;15m1)\033[38;5;40m     Sign in" << endl;
                cout << "\033[38;5;15m2)\033[38;5;40m     Sign up" << endl;
                cout << "\033[38;5;15m3)\033[38;5;40m     Exit" << endl << endl;
                cout << "\033[38;5;45mChoose the option\033[38;5;15m: ";
                cin >> signupOption;

                if (signupOption == "2")
                {
                    index = 30;
                    newUserIdx = UidxCount + index;
                    clearScreen();
                    purchase = UserSignUP(newUserIdx,name,Ids,password);
                    UidxCount = UidxCount + 1;
                    storeMainInfoToFile(name, Ids,password,paidAndUnpaidSalary,newUserIdx);
                    storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
                    if (purchase =='y')
                    {
                        funds = funds + 500;
                    }
                }
                else if (signupOption == "1")
                {
                    
                    bool userLoop = true;
                    if(userLoop)
                    {
                        clearScreen();
                        printSubMenu( "Login ");
                        cout << "\033[38;5;45mEnter Login Id\033[38;5;15m: ";
                        cin >> loginId;
                        cout << "\033[38;5;45mEnter Password\033[38;5;15m: ";
                        cin >> pass1;

                        for (int j = 30; j <= newUserIdx; j++ )
                        {
                            if((loginId == Ids[j] && pass1 == password[j]))
                            {
                                currentPidx = j;
                                userLoop = false;
                                break;
                        
                            }
                        } 
                    }
                    if(userLoop)
                    {
                        cout << "\033[38;5;196mYou Have Entered Wrong Credentials: " << endl;
                        cout << "\033[38;5;45mPress any key to go back.." << endl;
                        getch();
                    }
                    while (userLoop == false)
                    {
                        index = currentPidx;
                        clearScreen();
                        printSubMenu(" User ");
                        cout << "Welcome\033[38;5;15m: " << name[index] << endl;
                        cout << "\033[38;5;45mAdmin Notice Board: "<< notices << endl << endl;
                        userOption = userMenu();

                        while(userOption != "5")
                        {
                            if (userOption == "1")
                            {   
                                int donation;
                                clearScreen();
                                cout << "\033[38;5;45mEnter the Amount You Want To Donate\033[38;5;15m:";
                                cin >> donation;
                                funds = funds + donation; 
                                cout << "\033[38;5;45mThank you for Your kind Support to our club.!" << endl;
                                cout << "\033[38;5;45mPress any key to go back.." << endl;
                                getch();
                            }
                            else if (userOption == "2")
                            {
                                clearScreen();
                                showMatchTiming();
                                cout << "\033[38;5;45mPress any key to go back.." << endl;
                                getch();
                            }
                            else if (userOption == "3")
                            {
                                clearScreen();
                                index = 5;
                                showOverallStats( index,newPlayerIdx,name,playerPosition,pac,shoot,pass,dribling,defence,physice);
                            }
                            else if (userOption == "4")
                            {
                                clearScreen();
                                index = currentPidx;
                                changePassword( password,index,previousPass);
                                storeMainInfoToFile(name, Ids,password,paidAndUnpaidSalary,newUserIdx);
                                storeVariablesToFile(maxManager,idxCount,UidxCount,currentPidx,index,newPlayerIdx,newUserIdx,funds,notices,meetingTiming);
                            }
                            
                            if(userOption > "5")
                            {
                                cout << "\033[38;5;196mInvalid Option" << endl;
                                cout << "\033[38;5;45mPress any key to continue..!" << endl;
                                getch();
                            }

                            break;

                        }

                        if ( userOption == "5")
                        {
                            userLoop = true; // to shut down user loop
                            
                        }

                    }
                }
            }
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
        //  cin.ignore();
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

bool storeMainInfoToFile(string name[], string Ids[], string password[],string paidAndUnpaid[],int &NewPlayerIdx)
{
    fstream file;

    file.open("MainData.txt", ios::out);
    if (!file.is_open())
    {
        return false;
    }

    for (int i = 0; i <= NewPlayerIdx; i++)
    {
        file <<name[i] << "," << Ids[i] << "," << password[i]  <<","<<paidAndUnpaid[i]<< endl;
    }

    file.close();
    return true; 
}
bool storeVariablesToFile(int &maxManager, int &idxCount, int &UidxCount,int &currentPidx, int &index,int &newPlayerIdx,int &newUserIdx,int &funds,string &notices,string meatingTiming[])
{
    fstream file;

    file.open("AllVariable.txt", ios::out);
    if (!file.is_open())
    {
        return false;
    }

    file <<maxManager <<endl;
    file <<idxCount <<endl;
    file << UidxCount<<endl;
    file << currentPidx<<endl;
    file << index<<endl;
    file << newPlayerIdx<<endl;
    file << newUserIdx<<endl;
    file << funds<<endl;
    file << notices<<endl;
    file << meatingTiming[0]<<endl;
    file << meatingTiming[1]<<endl;
    file << meatingTiming[2]<<endl;
    file << meatingTiming[3]<<endl;

    file.close();
    return true; 
}
bool loadVariablesFromFile(int &maxManager, int &idxCount, int &UidxCount,int &currentPidx, int &index,int &newPlayerIdx,int &newUserIdx,int &funds,string &notices,string meatingTiming[])
{
    fstream file;
    file.open("AllVariable.txt",ios::in);

    file >>maxManager ;
    file >>idxCount ;
    file >> UidxCount;
    file >> currentPidx;
    file >> index;
    file >> newPlayerIdx;
    file >> newUserIdx;
    file >> funds;
    file >> notices;
    file >> meatingTiming[0];
    file >> meatingTiming[1];
    file >> meatingTiming[2];
    file >> meatingTiming[3];
    
    file.close();
    return true;
}

bool loadStatsFromFile(int pac[], int shoot[], int pass[], int dribling[], int defence[], int physice[],int finance[],string playerPosition[],int &newPlayerIdx)
{
    fstream pacfile;
    fstream shootfile,passfile,driblingfile,defencefile,physicefile,financefile,positionfile;
    pacfile.open("pacc.txt",ios::in);
    shootfile.open("shoot.txt",ios::in);
    passfile.open("pass.txt",ios::in);
    defencefile.open("defence.txt",ios::in);
    driblingfile.open("dribling.txt",ios::in);
    financefile.open("finance.txt",ios::in);
    physicefile.open("physice.txt",ios::in);
    positionfile.open("position.txt",ios::in);


    for (int x = 0; x<=newPlayerIdx; x++)
    {
        pacfile >> pac[x];
        shootfile>> shoot[x];
        passfile >> pass[x];
        defencefile >> defence[x];
        driblingfile >> dribling[x];
        physicefile >> physice[x];
        financefile >> finance[x];
        positionfile >> playerPosition[x];
    }
    
    
    pacfile.close();
    shootfile.close();
    passfile.close();
    defencefile.close();
    driblingfile.close();
    financefile.close();
    physicefile.close();
    positionfile.close();
    return true;
}

bool storeStatsFromFile(int pac[], int shoot[], int pass[], int dribling[], int defence[], int physice[], int finance[],string playerPosition[], int &newPlayerIdx)
{
     fstream pacfile;
    fstream shootfile,passfile,driblingfile,defencefile,physicefile,financefile,positionfile;
    pacfile.open("pacc.txt",ios::out);
    shootfile.open("shoot.txt",ios::out);
    passfile.open("pass.txt",ios::out);
    defencefile.open("defence.txt",ios::out);
    driblingfile.open("dribling.txt",ios::out);
    financefile.open("finance.txt",ios::out);
    physicefile.open("physice.txt",ios::out);
    positionfile.open("position.txt",ios::out);

    for (int x = 0; x<=newPlayerIdx; x++)
    {
        pacfile << pac[x]<< endl;
        shootfile<< shoot[x]<< endl;
        passfile << pass[x]<< endl;
        defencefile << defence[x]<< endl;
        driblingfile << dribling[x]<< endl;
        physicefile << physice[x]<< endl;
        financefile << finance[x]<< endl;
        positionfile << playerPosition[x]<< endl;
    }
    
    
    pacfile.close();
    shootfile.close();
    passfile.close();
    defencefile.close();
    driblingfile.close();
    financefile.close();
    physicefile.close();
    positionfile.close();
    return true;   
}
bool loadMainInfoFromFile(string name[], string Ids[], string password[],string paidAndUnpaid[],int &NewPlayerIdx)
{

    fstream file;
    string record = "";
    NewPlayerIdx = 0;
    file.open("MainData.txt", ios::in);
    if (!file.is_open())
    {
        return false; //
    }

    while (!file.eof())
    {
        getline(file, record);
        if (!record.empty())
        {
            name[NewPlayerIdx] = getdataOfComa(record, 1);
            Ids[NewPlayerIdx] = getdataOfComa(record, 2);
            password[NewPlayerIdx] = getdataOfComa(record, 3);
            paidAndUnpaid[NewPlayerIdx] = getdataOfComa(record, 4);
            NewPlayerIdx++;
        }
    }

    file.close();
    NewPlayerIdx --;
    return true;
}
string getdataOfComa(string record, int field)
{
    int commaCount = 1;
    string item;
    for (int x = 0; x < record.length(); x++)
    {
        if (record[x] == ',')
        {
            commaCount = commaCount + 1;
        }
        else if (commaCount == field)
        {
            item = item + record[x];
        }
    }
    return item;
}

string userMenu()
{  
    string userOption;

    cout << "\033[38;5;15m1)\033[38;5;40m     Donate to club" << endl;
    cout << "\033[38;5;15m2)\033[38;5;40m     Show Match Timing"<< endl;
    cout << "\033[38;5;15m3)\033[38;5;40m     Show Overall Stats of team" << endl;
    cout << "\033[38;5;15m4)\033[38;5;40m     Change Password" << endl;
    cout << "\033[38;5;15m5)\033[38;5;40m     Exit" << endl << endl;
    cout << "\033[38;5;45mChoose the option\033[38;5;15m: ";
    cin >> userOption;

    return userOption;

}
void showMatchTiming()
{
    cout << "\033[38;5;45mMtch will Start At\033[38;5;15m:\t 16 jan 2025 At 8 Pm GTM" <<endl;
}

char UserSignUP( int newIdx, string name[], string Ids[], string password[])
{
    bool nameValidity = true;
    bool idValidity = true;
    do
    {
        cout << "\033[38;5;45mEnter Your Name\033[38;5;15m: ";
        cin.ignore();
        getline(cin , name[newIdx]);
        nameValidity = nameValidation(newIdx,name);
        nameValidity = cheakNameInArray(nameValidity, newIdx, name);
    }
    while(nameValidity != true);

    do
    {
        cout << "\033[38;5;45mEnter unique Id (Space Not allowed)\033[38;5;15m: ";
        cin >> Ids[newIdx];
        idValidity = idValidation(newIdx, Ids);

    }
     while(idValidity != true);

    cout << "\033[38;5;45mCreate Password \033[38;5;15m: ";
    cin >> password[newIdx]; 
    cout << endl << "\033[38;5;40mCongratulations!  You Have Officialy sign Up into Barca FC" << endl;
    cout << "You can also buy Our Membership for (\033[38;5;15m500$\033[38;5;40m)\033[38;5;15m: " << endl << endl;
    cout << "\033[38;5;45mPress (y for Yes, n for No) \033[38;5;15m";
    char buy = getch();

    return buy;
}


