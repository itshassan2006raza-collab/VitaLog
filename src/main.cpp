#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>

using namespace std;

string currentUser;  //To make seperate file for different user.

// ============================
//       DATA STRUCTURES
// ============================

struct UserProfile {
    string name;
    char gender;    // M or F
    int age;
    float height;   // cm
    float weight;   // kg
};

struct DailyData {
    int steps;
    float calories;
    float water;
    float sleep;
};

struct VitaLog {
    UserProfile profile;
    DailyData* records;
    int totalDays;
    int maxDays;
    float weeklySleep[7][4]; // 7 days x 4 weeks
};

// ============================
//       FUNCTION PROTOTYPES
// ============================

// Input & Validation
float getValidNumber(string prompt, float min = -1e9, float max = 1e9);    //OK
char getValidGender(string prompt);                                        //OK
string getValidString(string prompt);                                      //OK

// Login & Signup
bool signupUser();
bool loginUser();

// Main Functions
void enterUserProfile(VitaLog* v);      //ok
void enterDailyData(VitaLog* v);
void viewFitnessAnalysis(VitaLog v);
void generateReports(VitaLog v);
void showTips();                       //OK
void viewSleepMatrix(VitaLog* v);      //ok
void updateSleepMatrix(VitaLog* v);
void showReport(VitaLog v, int days);
void viewWeeklySummary(VitaLog v);
void viewMonthlySummary(VitaLog v);

// File Handling
void saveProgress(VitaLog v);          //OK
void loadProgress(VitaLog* v);         //OK

// Utilities
float calculateBMI(float weight, float height);       //ok

// ============================
//             MAIN
// ============================

int main() {
    cout << "============================================================\n";
    cout << "                      Welcome to VitaLog\n";
    cout << "          Your Personal Fitness Tracking System in C++\n";
    cout << "============================================================\n\n";

    cout << "Press Enter to continue...";
    cin.get();

    int authChoice;
    while (true) {
        cout << "\n==================== VitaLog Access ====================\n";
        cout << "1. Login\n";
        cout << "2. Sign Up\n";
        cout << "3. Exit\n";
        cout << "========================================================\n";

        authChoice = (int)getValidNumber("Choose an option: ", 1, 3);

        if (authChoice == 1) {
            if (loginUser()) {
                cout << "\nLogin Successful! Welcome to VitaLog.\n\n";
                break;
            } else cout << "\nInvalid login. Try again.\n\n";
        }
        else if (authChoice == 2) signupUser();
        else if (authChoice == 3) return 0;
    }

    VitaLog v;
    v.maxDays = 30;
    v.totalDays = 0;
    v.records = new DailyData[v.maxDays];

    // Initialize weeklySleep array
    for(int i=0;i<7;i++)
        for(int j=0;j<4;j++)
            v.weeklySleep[i][j] = 0;

    loadProgress(&v);

    int choice;
    do {
        cout << "\n==================== Main Menu ====================\n";
        cout << "1. Enter User Profile (Check/Edit)\n";
        cout << "2. Enter Daily Data\n";
        cout << "3. View Fitness Analysis (BMI & Averages)\n";
        cout << "4. Generate Reports (Daily/Weekly/Monthly)\n";
        cout << "5. Motivational Tips\n";
        cout << "6. View Weekly Sleep Matrix\n";
        cout << "7. View Weekly Summary\n";
        cout << "8. View Monthly Summary\n";
        cout << "9. Save Progress\n";
        cout << "10. Exit\n";
        cout << "====================================================\n";

        choice = (int)getValidNumber("Choose an option: ", 1, 10);

        switch(choice) {
            case 1: enterUserProfile(&v); break;
            case 2: enterDailyData(&v); break;
            case 3: viewFitnessAnalysis(v); break;
            case 4: generateReports(v); break;
            case 5: showTips(); break;
            case 6: viewSleepMatrix(&v); break;
            case 7: viewWeeklySummary(v); break;
            case 8: viewMonthlySummary(v); break;
            case 9: saveProgress(v); break;
            case 10: cout << "\nExiting VitaLog... Stay Healthy!\n"; break;
        }

    } while(choice != 10);

    delete[] v.records;
    return 0;
}

// ============================
//      INPUT VALIDATION
// ============================

float getValidNumber(string prompt, float min, float max) {
    float input;
    while (true) {
        cout << prompt;
        if (!(cin >> input)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << " >> Error: Invalid input! Please enter a number.\n";
            continue;
        }
        cin.ignore(1000,'\n');
        if (input < min || input > max) {
            if (max < 1e9) 
                cout << " >> Invalid input! Enter a number between " << min << " and " << max << ".\n";
            else
                cout << " >> Invalid input! Enter a number >= " << min << ".\n";
            continue;
        }
        return input;
    }
}

char getValidGender(string prompt) {
    char g;
    while (true) {
        cout << prompt;
        cin >> g;
        cin.ignore(1000,'\n');
        if (g=='M' || g=='m' || g=='F' || g=='f') return g;
        else cout << " >> Invalid. Enter M or F.\n";
    }
}

string getValidString(string prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    while(input.empty()) {
        cout << " >> Input cannot be empty. Try again: ";
        getline(cin,input);
    }
    return input;
}

// ============================
//        LOGIN / SIGNUP
// ============================

bool signupUser() {
    string username, password;
    cout << "\n----- Sign Up -----\n";
    username = getValidString("Enter new username: ");
    password = getValidString("Enter new password: ");

    ofstream fout("user.txt", ios::app);
    if (!fout) { cout << "Error: Could not open users file.\n"; return false; }
    fout << username << "|" << password << "\n";
    fout.close();
    cout << "Signup successful for user: " << username << "\n";
    return true;
}

bool loginUser() {
    string username, password;
    cout << "\n----- Login -----\n";
    username = getValidString("Username: ");
    password = getValidString("Password: ");

    ifstream fin("user.txt");
    if (!fin) {
        cout << "No users file found. Please Sign Up first.\n";
        return false;
    }

    string line;
    while (getline(fin, line)) {
        size_t sep = line.find('|');
        if (sep != string::npos) {
            string user = line.substr(0, sep);
            string pass = line.substr(sep + 1);
            if (user == username && pass == password) {
            	currentUser = username; 
                fin.close();
                return true;
            }
        }
    }
    fin.close();
    return false;
}

// ============================
//       MAIN FUNCTIONS
// ============================

void enterUserProfile(VitaLog* v) {
    if (!v->profile.name.empty()) {
        cout << "\n===== Existing Profile Found =====\n";
        cout << "Name:   " << v->profile.name << endl;
        cout << "Gender: " << v->profile.gender << endl;
        cout << "Age:    " << v->profile.age << endl;
        cout << "Height: " << v->profile.height << " cm\n";
        cout << "Weight: " << v->profile.weight << " kg\n";
        cout << "==================================\n";

        string choice = getValidString("Do you want to edit this profile? (y/n): ");
        if (choice != "y" && choice != "Y") return;
    }

    cout << "\n----- User Profile Setup/Edit -----\n";
    v->profile.name = getValidString("Enter your full name: ");
    v->profile.gender = getValidGender("Enter your gender (M/F): ");
    v->profile.age = (int)getValidNumber("Enter your age: ", 1, 150);
    v->profile.height = getValidNumber("Enter height (cm): ", 30, 300);
    v->profile.weight = getValidNumber("Enter weight (kg): ", 1, 500);

    cout << "\nProfile saved successfully!\n";
}

void enterDailyData(VitaLog* v) {
    if (v->totalDays >= v->maxDays) {
        cout << "\nMaximum data limit reached (" << v->maxDays << " Days).\n";
        return;
    }
    if (v->profile.name.empty()) {
        cout << "\nError: Please enter your User Profile first (Option 1).\n";
        return;
    }

    cout << "\n----- Enter Daily Data (Day " << v->totalDays+1 << ") -----\n";

    v->records[v->totalDays].steps = (int)getValidNumber("Steps taken: ", 0);
    v->records[v->totalDays].calories = getValidNumber("Calories consumed: ", 0);
    v->records[v->totalDays].water = getValidNumber("Water intake (Liters): ", 0.1);
    v->records[v->totalDays].sleep = getValidNumber("Sleep hours: ", 0, 24);

    updateSleepMatrix(v);
    v->totalDays++;
    cout << "\nDaily data saved successfully!\n";
}

// ============================
//       2D ARRAY & Utilities
// ============================

void updateSleepMatrix(VitaLog* v) {
    int dayIndex = v->totalDays % 7;
    int weekIndex = v->totalDays / 7;
    if (weekIndex < 4)
        v->weeklySleep[dayIndex][weekIndex] = v->records[v->totalDays].sleep;
}

void viewSleepMatrix(VitaLog* v) {
    cout << "\n======= Weekly Sleep Matrix =======\n";
    cout << "     | Week1  | Week2  | Week3  | Week4  |\n";
    cout << "------------------------------------------\n";
    string days[] = {"Mon","Tue","Wed","Thu","Fri","Sat","Sun"};
    for(int i=0;i<7;i++){
        cout << days[i] << " |";
        for(int j=0;j<4;j++){
            if(v->weeklySleep[i][j]==0) cout << "  N/A   |";
            else cout << setw(5) << v->weeklySleep[i][j] << "  |";
        }
        cout << endl;
    }
    cout << "------------------------------------------\n";
}

float calculateBMI(float weight, float height) {
    if(height<=0) return 0;
    float h = height/100.0;
    return weight/(h*h);
}

void viewFitnessAnalysis(VitaLog v) {
    if(v.totalDays==0){cout<<"\nNo data entered yet.\n"; return;}
    if(v.profile.height==0||v.profile.weight==0){cout<<"\nEnter height and weight first.\n"; return;}

    cout<<"\n================ Fitness Analysis ================\n";
    float bmi = calculateBMI(v.profile.weight, v.profile.height);
    cout<<"Your BMI: "<<fixed<<setprecision(2)<<bmi<<endl;

    if(bmi<18.5) cout<<"Status: Underweight\n";
    else if(bmi<24.9) cout<<"Status: Normal Weight\n";
    else if(bmi<29.9) cout<<"Status: Overweight\n";
    else cout<<"Status: Obese\n";

    float steps=0, calories=0, water=0, sleep=0;
    for(int i=0;i<v.totalDays;i++){
        steps += v.records[i].steps;
        calories += v.records[i].calories;
        water += v.records[i].water;
        sleep += v.records[i].sleep;
    }
    cout<<"\n--- Average Stats ---\n";
    cout<<"Avg Steps: "<<(int)(steps/v.totalDays)<<endl;
    cout<<"Avg Calories: "<<(int)(calories/v.totalDays)<<endl;
    cout<<"Avg Water: "<<water/v.totalDays<<" L\n";
    cout<<"Avg Sleep: "<<sleep/v.totalDays<<" hrs\n";
    cout<<"===================================================\n";
}

// ============================
// REPORTS & TIPS
// ============================

void generateReports(VitaLog v){
    if(v.totalDays==0){cout<<"\nNo data entered yet.\n"; return;}
    int option;
    cout<<"\n=========== Generate Reports ===========\n";
    cout<<"1. Daily Report (Last 1 day)\n";
    cout<<"2. Weekly Report (Last 7 days)\n";
    cout<<"3. Monthly Report (Last 30 days)\n";
    cout<<"4. Back\n";
    option=(int)getValidNumber("Choose: ",1,4);
    switch(option){
        case 1: showReport(v,1); break;
        case 2: showReport(v,7); break;
        case 3: showReport(v,30); break;
        case 4: return;
    }
}

void showReport(VitaLog v,int days){
    if(v.totalDays<days){cout<<"\nNot enough data.\n"; return;}
    int start=v.totalDays-days;
    float steps=0, cal=0, wat=0, sl=0;
    for(int i=start;i<v.totalDays;i++){
        steps += v.records[i].steps;
        cal += v.records[i].calories;
        wat += v.records[i].water;
        sl += v.records[i].sleep;
    }
    cout<<"\n========== Report for last "<<days<<" day(s) ==========\n";
    cout<<fixed<<setprecision(1);
    cout<<"Total Steps: "<<(int)steps<<endl;
    cout<<"Total Calories: "<<(int)cal<<endl;
    cout<<"Average Steps: "<<(int)(steps/days)<<endl;
    cout<<"Average Water: "<<wat/days<<" L\n";
    cout<<"Average Sleep: "<<sl/days<<" hours\n";
    cout<<"==================================================\n";
}

void showTips(){
    cout<<"\n===== Motivational Tips =====\n";
    cout<<"- Steps: Minimum 10,000 daily.\n";
    cout<<"- Water: Drink 3-4 liters.\n";
    cout<<"- Sleep: 7-8 hours for best performance.\n";
    cout<<"- Diet: Focus on whole, unprocessed foods.\n";
    cout<<"- Consistency: Form a habit by logging daily!\n";
    cout<<"================================\n";
}

// ============================
// FILE HANDLING
// ============================

void saveProgress(VitaLog v){
    ofstream fout((currentUser + "_progress.txt").c_str());
    if(!fout){cout<<"Error opening file.\n"; return;}
    fout<<v.profile.name<<endl;
    fout<<v.profile.gender<<endl;
    fout<<v.profile.age<<endl;
    fout<<v.profile.height<<endl;
    fout<<v.profile.weight<<endl;
    fout<<v.totalDays<<endl;
    for(int i=0;i<v.totalDays;i++){
        fout<<v.records[i].steps<<" "<<v.records[i].calories<<" "<<v.records[i].water<<" "<<v.records[i].sleep<<endl;
    }
    fout.close();
    cout<<"\nProgress saved successfully!\n";
}

void loadProgress(VitaLog* v){
    ifstream fin((currentUser + "_progress.txt").c_str());
    if(!fin){cout<<"No saved progress found. Starting fresh.\n"; return;}
    getline(fin,v->profile.name);
    fin >> v->profile.gender >> v->profile.age >> v->profile.height >> v->profile.weight >> v->totalDays;
    if(v->totalDays>v->maxDays)v->totalDays=v->maxDays;
    fin.ignore(1000,'\n');
    for(int i=0;i<v->totalDays;i++){
        if(!(fin>>v->records[i].steps>>v->records[i].calories>>v->records[i].water>>v->records[i].sleep)){
            v->totalDays=i; break;
        }
        updateSleepMatrix(v);
    }
    fin.close();
    cout<<"\nProgress loaded successfully! Total "<<v->totalDays<<" day(s) retrieved.\n";
}

// ============================
// WEEKLY & MONTHLY SUMMARIES
// ============================

void viewWeeklySummary(VitaLog v){
    if(v.totalDays==0){cout<<"\nNo data entered yet.\n"; return;}
    int weeks=(v.totalDays+6)/7;
    cout<<"\n================= Weekly Summaries =================\n";
    for(int w=0;w<weeks;w++){
        int start=w*7;
        int end=(start+7<v.totalDays)?start+7:v.totalDays;
        float steps=0, cal=0, wat=0, sl=0;
        for(int i=start;i<end;i++){
            steps+=v.records[i].steps;
            cal+=v.records[i].calories;
            wat+=v.records[i].water;
            sl+=v.records[i].sleep;
        }
        int daysCount=end-start;
        cout<<fixed<<setprecision(1);
        cout<<"\nWeek "<<w+1<<" ("<<daysCount<<" days) Average:\n";
        cout<<"   Steps: "<<(int)(steps/daysCount)
            <<", Calories: "<<(int)(cal/daysCount)
            <<", Water: "<<wat/daysCount
            <<" L, Sleep: "<<sl/daysCount<<" hrs\n";
    }
    cout<<"====================================================\n";
}

void viewMonthlySummary(VitaLog v) {
    if (v.totalDays == 0) {
        cout << "\nNo data entered yet.\n";
        return;
    }

    int daysToAvg = (v.totalDays < 30) ? v.totalDays : 30; // last 30 days or less if fewer data
    float steps = 0, cal = 0, wat = 0, sl = 0;

    for (int i = v.totalDays - daysToAvg; i < v.totalDays; i++) {
        steps += v.records[i].steps;
        cal += v.records[i].calories;
        wat += v.records[i].water;
        sl += v.records[i].sleep;
    }

    cout << "\n================ Monthly Summary =================\n";
    cout << fixed << setprecision(1);
    cout << "Days considered: " << daysToAvg << endl;
    cout << "Average Steps: " << (int)(steps / daysToAvg) << endl;
    cout << "Average Calories: " << (int)(cal / daysToAvg) << endl;
    cout << "Average Water: " << wat / daysToAvg << " L\n";
    cout << "Average Sleep: " << sl / daysToAvg << " hrs\n";
    cout << "==================================================\n";
}

