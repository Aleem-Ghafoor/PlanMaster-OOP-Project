#include<iostream>
#include<string>
#include<cctype>
#include<fstream>
#include<ctime>
using namespace std;

//cin check

bool cin_problem(){

      if (cin.fail()) {
            cin.clear();                
            cin.ignore(100, '\n');
            return true; 
      }

      else 
          return false;
}

//date validation
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool isValidDate(const string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;

       int year = stoi(date.substr(0, 4));
       int month = stoi(date.substr(5, 2));
       int day = stoi(date.substr(8, 2));

    if (month < 1 || month > 12) return false;

    int daysInMonth[] = { 31, isLeapYear(year) ? 29 : 28, 31, 30, 31, 30,
                          31, 31, 30, 31, 30, 31 };

    if (day < 1 || day > daysInMonth[month - 1]) return false;

   //Get current date
    time_t now = time(0);
    tm* ltm = localtime(&now);

    int currentYear = 1900 + ltm->tm_year;
    int currentMonth = 1 + ltm->tm_mon;
    int currentDay = ltm->tm_mday;

    //Check for past date
    if (year < currentYear) return false;
    if (year == currentYear && month < currentMonth) return false;
    if (year == currentYear && month == currentMonth && day < currentDay) return false;

    return true;
}

// View data a week
    bool isSameWeek(const string& date1, const string& date2) {
        return date1.substr(0, 7) == date2.substr(0, 7) && 
               abs(stoi(date1.substr(8, 2)) - stoi(date2.substr(8, 2))) < 7;
    }

// View data a Month
    bool isSameMonth(const string& date1, const string& date2) {
        return date1.substr(0, 7) == date2.substr(0, 7);
    }

// time validation for strat time

bool isValidstartTime(const string& time) {
    if (time.size() != 5 || time[2] != ':') return false;

    int hour = stoi(time.substr(0, 2));
    int minute = stoi(time.substr(3, 2));

    if (hour >= 0 && hour < 24 && minute >= 0 && minute < 60) return true;
    return false;
}

//time validation for end time

bool isValidendTime(const string& startTime, const string& endTime) {
    if (startTime.size() != 5 || startTime[2] != ':' || endTime.size() != 5 || endTime[2] != ':')
        return false;

    int sh, sm, eh, em;

    try {
        sh = stoi(startTime.substr(0, 2));
        sm = stoi(startTime.substr(3, 2));
        eh = stoi(endTime.substr(0, 2));
        em = stoi(endTime.substr(3, 2));
    } catch (...) {
        return false;
    }

    if (sh < 0 || sh >= 24 || sm < 0 || sm >= 60) return false;
    if (eh < 0 || eh >= 24 || em < 0 || em >= 60) return false;

    // Compare times
    if (eh < sh) return false;
    if (eh == sh && em <= sm) return false;

    return true;
}

class Task {
private:
    int id;
    string name;
    string description;
    string dueDate;
    string startTime;
    string endTime;
    string priority;
    string completed;
    string createdBy;

public:

//Default constructor
    Task() 
    : id(0), name(""), description(""), dueDate(""), startTime(""), endTime(""), priority(""), completed(""), createdBy("") {}


//Constructor
    Task(int T_id, string T_name, string T_des, string T_date, string T_Stime, string T_Etime, string T_priority, string T_completed)
      :id(T_id), name(T_name), description(T_des), dueDate(T_date), startTime(T_Stime), endTime(T_Etime), priority(T_priority), completed(T_completed) {}

// Getters
    int getId() const { return id; }
    const string& getName() { return name; }
    const string& getDescription() { return description; }
    const string& getDueDate() { return dueDate; }
    const string& getStartTime() { return startTime; }
    const string& getEndTime() { return endTime; }
    const string& getPriority() { return priority; }
    const string& isCompleted() { return completed; }
    const string& getCreatedBy() { return createdBy; }

    // Setters
    void setId(int newId) { id = newId; }
    void setName(const string& newName) { name = newName; }
    void setDescription(const string& newDesc) { description = newDesc; }
    void setDueDate(const string& newDate) { dueDate = newDate; }
    void setStartTime(const string& newTime) { startTime = newTime; }
    void setEndTime(const string& newTime) { endTime = newTime; }
    void setPriority(const string& newPrio) { priority = newPrio; }
    void setCompleted(const string& status) { completed = status; }
    void setCreatedBy(const string& creator) { createdBy = creator; }

};
class Account_handling{
    private:

        long long account_number; 
        string password;
        string name;
        string role;
        Task* tasks = new Task[500];
        int taskcount;

    public:
// Default constructor

    Account_handling() 
        : account_number(0), password(""), name(""), role(""), taskcount(0) {}

// For sign_up

      Account_handling(long long acc_number, string pass, string naam, string rol, int t_count) 
        : account_number(acc_number), password(pass), name(naam), role(rol), taskcount(t_count) { 
            cout<<"\nSign up successfully!\n";
        }
 
//Geters

        long long getnumber() const { return account_number; }
        const string& getpass() const { return password; }
        const string& getname() const { return name; }
        const string& getrole() const { return role; }
        int gettaskcount() const { return taskcount; }
 

// Saving signup data 

      void SignupDataSave(Account_handling *accountsystem, int count2){
            
            ofstream file("UsersData.txt", ios::app);
              if(file.is_open()){
                file << accountsystem[count2].account_number;
                file << "\n" << accountsystem[count2].password;
                file << "\n" << accountsystem[count2].name;
                file << "\n" << accountsystem[count2].role << "\n\n";
                ofstream file3(to_string(accountsystem[count2].account_number) + ".txt", ios::app);   // individual user's file
                file.close();    
              }
              else 
                cout << "\nError opening signup file.";
      }

// Getting signup data

      void SignupDataGet(Account_handling *accountsystem, int count2){

        ifstream infile("UsersData.txt");

          if(infile.is_open()){
            for(int i = 0; i < count2; i++){
               infile >> accountsystem[i].account_number;
               infile.ignore(); // ignore newline
               getline(infile, accountsystem[i].password);
               getline(infile, accountsystem[i].name);
               getline(infile, accountsystem[i].role);
            }
          infile.close();
          }
          else  
              cout << "\nSignup File isn't open.";
    }

// save tasks 

     void savetasks(Account_handling *accountsystem, int count){
        ofstream file3(to_string(accountsystem[count].account_number) + ".txt");
           if(file3.is_open()){
            for(int i = 0; i < accountsystem[count].taskcount; i++){
               file3 << accountsystem[count].tasks[i].getName() << "\n";
               file3 << accountsystem[count].tasks[i].getId() << "\n";
               file3 << accountsystem[count].tasks[i].getDescription() << "\n";
               file3 << accountsystem[count].tasks[i].getDueDate() << "\n";
               file3 << accountsystem[count].tasks[i].getStartTime() << "\n";
               file3 << accountsystem[count].tasks[i].getEndTime() << "\n";
               file3 << accountsystem[count].tasks[i].getPriority() << "\n";
               file3 << accountsystem[count].tasks[i].isCompleted() << "\n\n";
            }
            file3.close();
           }
           else 
                cout << "\nError opening task file.";
     }

// get tasks 

    void gettasks(Account_handling *accountsystem, int count){
        ifstream infile3(to_string(accountsystem[count].account_number) + ".txt"); 
           if(infile3.is_open()){
              for(int i = 0; i < accountsystem[count].taskcount; i++){
                // Use temporary variables to read data
            string name, description, dueDate, startTime, endTime, priority, completed;
            int id;
            
            infile3.ignore();
            getline(infile3, name);
            infile3 >> id;            infile3.ignore();
            getline(infile3, description);
            getline(infile3, dueDate);
            getline(infile3, startTime);
            getline(infile3, endTime);
            getline(infile3, priority);
            getline(infile3, completed);
            
            accountsystem[count].tasks[i].setName(name);
            accountsystem[count].tasks[i].setId(id);
            accountsystem[count].tasks[i].setDescription(description);
            accountsystem[count].tasks[i].setDueDate(dueDate);
            accountsystem[count].tasks[i].setStartTime(startTime);
            accountsystem[count].tasks[i].setEndTime(endTime);
            accountsystem[count].tasks[i].setPriority(priority);
            accountsystem[count].tasks[i].setCompleted(completed);
        }
            infile3.close();
           }
           else 
                cout << "\nError opening task file.";
     }

// save total number of accounts

      void totalAccount(int count2){
           ofstream file2("Total Account #.txt");

           if(file2.is_open()){
              file2 << count2;
              file2.close();
           }
           else
              cout << "\nCount file isn't open.";
        }
// Getting total number of accounts

      int gettotalAccount(){
            int count;
            ifstream infile2("Total Account #.txt");
 
            if(infile2.is_open()){
               infile2 >> count;
               infile2.close();
            }
            else{
               cout << "\nCount file isn't open.";
               count = 0;
            }
            return count;
         }
// save total tasks of accounts

      void totaltasks(Account_handling *accountsystem, int count2){
           ofstream file4("total_tasks.txt");

           if(file4.is_open()){
              for(int i = 0; i < count2; i++){
                  file4 << accountsystem[i].taskcount << endl;
              }
              file4.close();
           }
           else
              cout << "\ntask count file isn't open.";
        }
// Getting total tasks of accounts

      void gettotalTasks(Account_handling *accountsystem, int count2){
            
            ifstream infile4("total_tasks.txt");
 
            if(infile4.is_open()){
            for(int i = 0; i < count2; i++)
               infile4 >> accountsystem[i].taskcount;
               infile4.close();
            }
            else{
               cout << "\ntask count file isn't open.";
               for(int i = 0; i < count2; i++)
               accountsystem[i].taskcount = 0;
            }
         }
// Task Menu
  
    void showTaskMenu() {
        cout << "\n--- TASK MANAGEMENT ---\n";
        cout << "1. Add Task\n";
        cout << "2. View All Tasks\n";
        cout << "3. Update Task\n";
        cout << "4. Delete Task\n";
        cout << "5. Mark Task Complete\n";
        cout << "6. Back to Main Menu\n";
        cout << "Choice: ";
    }

// view task menu

    void ViewTaskMenu() {
    cout << "\n--- VIEW TASKS BY TIME PERIOD ---\n";
    cout << "1. View Today's Tasks\n";
    cout << "2. View This Week's Tasks\n";
    cout << "3. View This Month's Tasks\n";
    cout << "4. View Tasks with Specific ID\n";
    cout << "5. Back to Main Menu\n";
    cout << "Choice: ";
    }

// Creat task
 
     void createTask(Account_handling *accountsystem, int count, int count2) {

        string t_name, t_description, t_dueDate, t_endTime, t_startTime, t_priority;
        string t_completed;
        int t_id;

    if(accountsystem[count].taskcount < 499){
        cout << "\n--- CREATE TASK ---\n";
        
        // Task name
        cout << "Task Name: ";
        cin.ignore();
        getline(cin, t_name);
         
        // task id
       while(true){
            while(true){  // cin check

                cout << "ID: ";
                cin >> t_id;
                
                if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
                else break;

            }

            if(id_validation(accountsystem, count, t_id)) break;   // id validation
            else cout << "\nIt already exist.";

        }
        // Description
        cin.ignore();
        cout << "Description: ";
        getline(cin, t_description);

        // Due date
        while (true) {
            cout << "Due Date (YYYY-MM-DD): ";
            getline(cin, t_dueDate);
            if (isValidDate(t_dueDate)) break;
            cout << "\nInvalid date format. Please use YYYY-MM-DD.\n";
        }

        // Start time
        while (true) {
            cout << "Start Time (HH:MM): ";
            getline(cin, t_startTime);
            if (isValidstartTime(t_startTime)) break;
            cout << "\nInvalid time format. Please use HH:MM (24-hour format).\n";
        }

        // End time
        while (true) {
            cout << "End Time (HH:MM): ";
            getline(cin, t_endTime);
            if (isValidendTime(t_startTime, t_endTime)) break;
            cout << "\nInvalid time format. Please use HH:MM (24-hour format).\n";
        }

        // Priority
        while (true) {

            cout << "Priority (high/medium/low): ";
            getline(cin, t_priority);

            for (int i = 0; i < t_priority.length(); ++i) {
                    t_priority[i] = tolower(t_priority[i]);
            } 

            if (t_priority == "high" || t_priority == "medium" || t_priority == "low") break;
            cout << "\nInvalid priority. Please enter high, medium, or low.\n";

        }

        t_completed = "Pending";
         
         accountsystem[count].tasks[accountsystem[count].taskcount] = Task(t_id, t_name, t_description, t_dueDate, t_startTime, t_endTime, t_priority, t_completed);
         accountsystem[count].taskcount++;
         accountsystem[count].savetasks(accountsystem, count);
         totaltasks(accountsystem, count2);

         cout << "\nTask created successfully.\n";
      }
    }
 
// View tasks
    
    void viewTasks(Account_handling *accountsystem, int count, int choice){
        string date;
        int id;

      do{

            while(true){
                ViewTaskMenu();
                cin >> choice;
 
                if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
                else break;
            }  
            if(choice != 5 && choice != 4) {
                cout << "Enter date (YYYY-MM-DD): ";
                cin.ignore();
                getline(cin, date);
            } 

            switch(choice){
                case 1: 
                    decideDate(accountsystem, count, id, "day", date);
                break;
                case 2:
                    decideDate(accountsystem, count, id, "week", date);
                break; 
                case 3:
                    decideDate(accountsystem, count, id, "month", date);
                break;
                case 4: 

                while(true){

                     cout << "\nEnter the ID number: ";
                     cin >> id;
                      
                     if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
                     else break;

                }
                    decideDate(accountsystem, count, id, "id", date);
                break;
                case 5:

                break;
                default:
                    cout << "Invalid choice. Please try again.\n";
            }
        }while(choice != 5);
        
    }

// update task

    void updatetask(Account_handling *accountsystem, int count, int choice){

        int id, a = -1, b = 0;
        
        while(true){
            cout << "Enter the ID: ";
            cin >> id;
            
            if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
            else break;
        }
         
        for(int i = 0; i < accountsystem[count].taskcount; i++){
            if(id == accountsystem[count].tasks[i].getId()){
                a = i;
                 break;
            }
        }
    if(a != -1){

        cout << "\n--- UPDATE TASK " << id << " ---\n";
        cout << "Select field to update:\n";
        cout << "1.Task name\n2. Description\n3. Due Date\n4. Time\n5. Priority\n6. Status\n7. Cancel\nChoice: ";
        
        while(true){
                cin >> choice;
 
                if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
                else break;
        } 

        switch (choice) {
            case 1: {
               
              string n;

                cout << "Current Name: " << accountsystem[count].tasks[a].getName() << "\nNew Name: ";
                cin.ignore();
                getline(cin, n);

                if(n == accountsystem[count].tasks[a].getName()){
                    cout << "\nNo Change.\n";
                }
                else{
                    accountsystem[count].tasks[a].setName(n);
                    b++;
                }
                break;
            }

            case 2: {
              
               string des;

                cout << "Current Description: " << accountsystem[count].tasks[a].getDescription();
            while(true){

                cout << "\nNew Description: ";
                cin.ignore();
                getline(cin, des);

                if (des.empty()) {
                    cout << "Description cannot be empty. Please try again.\n";
                }
                else break;

            }
                accountsystem[count].tasks[a].setDescription(des);
                b++;

                break;
            }

            case 3: {

                  string date;

                    cout << "Current Due Date: " << accountsystem[count].tasks[a].getDueDate();
                while (true) {

                    cout << "\nNew Due Date (YYYY-MM-DD): ";
                    cin.ignore();
                    getline(cin, date);

                    if(isValidDate(date)) break;
                    
                    cout << "\nInvalid Input\n";

                }

                if(date == accountsystem[count].tasks[a].getDueDate()){
                    cout << "\nNo Change.\n";
                }
                else{
                    accountsystem[count].tasks[a].setDueDate(date);
                    b++;
                }

                break;
            }

            case 4: {

                  string sTime, eTime;

                    cout << "Current Start Time: " << accountsystem[count].tasks[a].getStartTime();

                while (true) {

                    cout << "\nNew Start Time (HH:MM): ";
                    cin.ignore();
                    getline(cin, sTime);

                    if(isValidstartTime(sTime)) break;
                    cout << "\nInvalid Input.\n";
                } 
                
                if (sTime == accountsystem[count].tasks[a].getStartTime()) cout << "\nNo Change.\n";
                else{
                     accountsystem[count].tasks[a].setStartTime(sTime);
                     b++;
                }

                    cout << "Current End Time: " << accountsystem[count].tasks[a].getEndTime();

                while (true) {

                    cout << "\nNew End Time (HH:MM): ";
                    getline(cin, eTime);
                    if (isValidendTime(sTime, eTime)) break;
                    cout << "\nInvalid Input.\n";

                } 
                
                 if(eTime == accountsystem[count].tasks[a].getEndTime()){
                    cout << "\nNo Change.\n";
                }
                else{
                     accountsystem[count].tasks[a].setEndTime(eTime);
                     b++;
                }
                
                break;
            }

            case 5: {

                  string pri;

                    cout << "Current Priority: " << accountsystem[count].tasks[a].getPriority();

                while(true) {

                    cout << "\nNew Priority (high/medium/low): ";
                    cin.ignore();
                    getline(cin, pri);
                    
                    for (int i = 0; i < pri.length(); ++i) {
                        pri[i] = tolower(pri[i]);
                    }

                    if(pri == "high" || pri == "medium" || pri == "low") break;
                    cout << "\nInvalid Input\n"; 

                }
                
                if (pri == accountsystem[count].tasks[a].getPriority())  cout << "\nNo Change.\n";
                else{
                     accountsystem[count].tasks[a].setPriority(pri);
                     b++;
                }

                break;
            }

            case 6: {

                  string com;

                    cout << "Current Status: " <<  accountsystem[count].tasks[a].isCompleted();
                while(true){
                    cout << "\nSet new Status(Completed/Pending): ";
                    cin.ignore();
                    cin >> com;
                    
                    for (int i = 0; i < com.length(); ++i) {
                        com[i] = tolower(com[i]);
                    }

                    if(com == "pending" || com == "completed") break;
                    cout << "\nInvalid Input.\n";

                }   
                    if(com == accountsystem[count].tasks[a].isCompleted()) cout << "\nNo Change.\n";
                    else{
                        accountsystem[count].tasks[a].setCompleted(com);
                        b++;
                    }

                break;
            }
            
            case 7: {
                cout << "\nUpdate cancelled.\n";
                break;
            }
            default: {
                cout << "Invalid choice.\n";
                break;
            }
        }

        if(b > 0){
            savetasks(accountsystem, count); 
            cout << "\nUpdate successful.\n";
        }
        else 
            cout << "\nUpdate is failed.\n";
    }
    else
        cout << "\nNo task found.\n";
}

// delete task

    void deleteTask(Account_handling *accountsystem, int count, int count2){

          int id, a = -1, b;
          b = accountsystem[count].taskcount;

        while(true){

          cout << "\nEnter the id: ";
          cin >> id;

          if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
          else break;

        }
             
        for(int i = 0; i < b; i++){
             if(id == accountsystem[count].tasks[i].getId())
                a = i;
        }

    if(a >= 0){
     if(a != b-1){
      if(b > 1){
        for(int i = a; i < b-1; i++){

            accountsystem[count].tasks[i].setId(accountsystem[count].tasks[i+1].getId());
            accountsystem[count].tasks[i].setName(accountsystem[count].tasks[i+1].getName());
            accountsystem[count].tasks[i].setDescription(accountsystem[count].tasks[i+1].getDescription());
            accountsystem[count].tasks[i].setPriority(accountsystem[count].tasks[i+1].getPriority());
            accountsystem[count].tasks[i].setStartTime(accountsystem[count].tasks[i+1].getStartTime());
            accountsystem[count].tasks[i].setEndTime(accountsystem[count].tasks[i+1].getEndTime());
            accountsystem[count].tasks[i].setCompleted(accountsystem[count].tasks[i+1].isCompleted());
            
        }
      }
      else{
         accountsystem[count].tasks[0] = Task();
      }
    }
      accountsystem[count].taskcount--;
      totaltasks(accountsystem, count2);
      savetasks(accountsystem, count);
      cout << "\nDelete Successfull\n";
    }
    else cout << "\nNo Task Found.\n";
}

// mark as complete

    void mark_complete(Account_handling *accountsystem, int count){
          int id, a =-1, b = 0;

           while(true){
            cout << "Enter the ID: ";
            cin >> id;
            
            if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
            else break;
           }
         
           for(int i = 0; i < accountsystem[count].taskcount; i++){
                if(id == accountsystem[count].tasks[i].getId()){
                    a = i;
                    break;
                }
           }

           if(a == -1){
                cout << "\nNo task found.\n";
           }
           else{
                string com;

                    cout << "Current Status: " <<  accountsystem[count].tasks[a].isCompleted();
                while(true){
                    cout << "\nSet new Status(Completed/Pending): ";
                    cin.ignore();
                    cin >> com;
                    
                    for (int i = 0; i < com.length(); ++i) {
                        com[i] = tolower(com[i]);
                    }

                    if(com == "pending" || com == "completed") break;
                    cout << "\nInvalid Input.\n";

                }   
                    if(com == accountsystem[count].tasks[a].isCompleted()) cout << "\nNo Change.\n";
                    else{
                        accountsystem[count].tasks[a].setCompleted(com);
                        b++;
                    }

                    if(b > 0){
                        savetasks(accountsystem, count);
                        cout << "\nUpdate successful.\n";
                    } 
                    else 
                        cout << "\nUpdate is failed.\n";
           }
    }
// display task
    void display(Account_handling *accountsystem, int count, int a){
        cout << "\n--- TASK DETAILS ---\n";
        cout << "ID: " << accountsystem[count].tasks[a].getId() << "\n";
        cout << "Task: " << accountsystem[count].tasks[a].getName() << "\n";
        cout << "Description: " << accountsystem[count].tasks[a].getDescription() << "\n";
        cout << "Due: " << accountsystem[count].tasks[a].getDueDate() << " " << accountsystem[count].tasks[a].getStartTime() << "-" << accountsystem[count].tasks[a].getEndTime() << "\n";
        cout << "Priority: " << accountsystem[count].tasks[a].getPriority() << "\n";
        cout << "Status: " << accountsystem[count].tasks[a].isCompleted() << "\n";
            }

//id validation
    bool id_validation(Account_handling *accountsystem, int count, int id){
            for(int i = 0; i < accountsystem[count].taskcount; i++){
                if(id == accountsystem[count].tasks[i].getId()){
                     return false;
                }
            }
            return true;            

    }

    void decideDate(Account_handling *accountsystem, int count, int id, const string& filter = "", const string& value = "") {
        
        int a = -1;
        cout << "\n--- TASK LIST ---\n";

        if(filter == "id"){
            for (int i = 0; i < accountsystem[count].gettaskcount(); i++){
                if(accountsystem[count].tasks[i].getId() == id){
                    a = i;
                    accountsystem->display(accountsystem, count, a);
                }
                else continue;
            }
        }

        if (filter == "day"){
            for (int i = 0; i < accountsystem[count].gettaskcount(); i++) {
                if (accountsystem[count].tasks[i].getDueDate() != value) continue;
                a = i;
                accountsystem->display(accountsystem, count, a);
            }
        }

        if (filter == "week"){           
            for (int i = 0; i < accountsystem[count].gettaskcount(); i++){
                if (!isSameWeek(accountsystem[count].tasks[i].getDueDate(), value)) continue;
                a = i;
                accountsystem->display(accountsystem, count, a);
            }
        }

        if (filter == "month"){
            for (int i = 0; i < accountsystem[count].gettaskcount(); i++){
                if (filter == "month" && !isSameMonth(accountsystem[count].tasks[i].getDueDate(), value)) continue;
                a = i;
                accountsystem->display(accountsystem, count, a);
            }
        }
         
        if(a == -1) cout << "\nNo task found.\n";
    }

    ~Account_handling(){
        delete[] tasks;
    }
};

// Funtions prototypes

int password_validation(string holder_password);
int account_number_validation(long long holder_number);
bool sign_in(string holder_password, long long holder_number, Account_handling* accountsystem, int count2);
int count_(long long holder_number, Account_handling* accountsystem, int count2, int count);

int main(){

// Variables

    int choice, a = 0, count = 0, count2 = 0;
    long long holder_number;
    string holder_name, holder_password, holder_role;
    Account_handling *accountsystem = new Account_handling[200];
   
    count2 = accountsystem->gettotalAccount(); // infile count
    accountsystem->SignupDataGet(accountsystem, count2);    // infile data
    
do{

// Home menu

    cout<<"\n\t\t\t\tWelcome to PlanMaster\n";
    cout<<"\n1-Signup";
    cout<<"\n2-Signin";
    cout<<"\n3-Signout";

while(true){   // check for invalid cin 

    cout<<"\n\nEnter your choice: ";
    cin>>choice;
    
    if(cin_problem())   
        cout << "\nInvalid input! Please enter a number.\n";     
    else
        break;

}
    switch(choice){

// For signup process

        case 1:
            cout<<"\nEnter your name: ";
            cin.ignore();
            getline(cin, holder_name);
        while(true){       // Double checking

            a = 0;

        while(true){

            cout<<endl<<"Enter 10 digit number:";
            cout<<"\nEnter account number: ";
            cin>>holder_number;

            if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
            else break;
        }

            if(count < 200){
                for(int i = 0; i < count2; i++){               
                    if(holder_number == accountsystem[i].getnumber()){
                        cout<<"\nIt already exist!. Please try again.\n";
                        a++;     
                        break;
                    }
                }

               if(a == 0) break;
               else continue;
            }
            else cout << "\nAccount can not create";   
        }

            cout<<endl<<"Use Atleast one uppercase, lowercase and special character:";
            cout<<"\nEnter your password: ";
            cin.ignore();
            getline(cin, holder_password);

            while(true){      // check for role
                cout<<"\nEnter the role(individual/group): ";
                getline(cin, holder_role);
            
                for (int i = 0; i < holder_role.length(); ++i) {
                    holder_role[i] = tolower(holder_role[i]);
                }  

                if(holder_role == "individual" || holder_role == "group") break;
                else cout << "\nInvalid input!";
            }
// Account numbers and passwords validations

            if(account_number_validation(holder_number) == 10 && password_validation(holder_password) == 3){
                accountsystem[count2] = Account_handling(holder_number, holder_password, holder_name, holder_role, 0);
                accountsystem->SignupDataSave(accountsystem, count2);
                count2++;
                accountsystem->totalAccount(count2);
            }
            else
                cout<<"\nInvalide enter password or number! Please try again.\n";
           
        break;

// Signin process

        case 2:
            while(true){
                while(true){    // cin check

                cout<<"\nEnter account number: ";
                cin>>holder_number;

                if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
                else break;
                 
                }

                cout<<"\nEnter your password: ";
                cin>>holder_password;
                
// Account numbers and passwords validations

                if(account_number_validation(holder_number) == 10 && password_validation(holder_password) == 3){
                     if(sign_in(holder_password, holder_number, accountsystem, count2)){
                    count = count_(holder_number, accountsystem, count2, count);
                    accountsystem->gettotalTasks(accountsystem, count2);
                    accountsystem->gettasks(accountsystem, count);
                        break;
                    }
                }
                else
                    cout<<"\nInvalide enter password or number! Please try again.\n";
            }
            do{
            
            while(true){  // check for in valid choice
                accountsystem->showTaskMenu();   // task menu
                cin >> choice; 

                if(cin_problem())   cout << "\nInvalid input! Please enter a number.\n";     
                else break;
                
            }

                switch(choice){
                    case 1:
                         accountsystem->createTask(accountsystem, count, count2);
                    break;
                    case 2:
                         accountsystem->viewTasks(accountsystem, count, choice);
                    break;
                    case 3:
                         accountsystem->updatetask(accountsystem, count, choice);
                    break;
                    case 4:
                         accountsystem->deleteTask(accountsystem, count, count2);
                    break;
                    case 5:
                         accountsystem->mark_complete(accountsystem, count);
                    break;
                    case 6:
                    break;
                    default:
                       cout<<"\nInvalid input";
                }
            }while(choice != 6);
        break;
        case 3:
        break;
        default:
            cout<<"\nInvalid input!";
    }
}while(choice != 3);
    delete[] accountsystem;
    return 0;
}

int password_validation(string holder_password){
    int b = 0, x = 0;

    b = 0;
    while(holder_password[b] != '\0') // checking for upper case
    {
        if(isupper(holder_password[b])){
            x++;
            break;
        }
            b++;
    }
    
    b = 0;
    while(holder_password[b] != '\0')  // checking for lower case
    {
        if(islower(holder_password[b])){
            x++;
            break;
        }
            b++;      
    }
    
    b = 0;
    while(holder_password[b] != '\0')  // checking for special character
    {
        if(ispunct(holder_password[b])){
            x++;
            break;
        }
            b++;
     }
     return x;
}

// Sign_in 

bool sign_in(string holder_password, long long holder_number, Account_handling* accountsystem, int count2){
            if(count2 > 0){
                for(int i = 0; i < count2; i++){
                
                    if(holder_number == accountsystem[i].getnumber() && holder_password == accountsystem[i].getpass()){
                        cout << "\nLogin successful! Welcome, " << accountsystem[i].getname() << "!\n";
                        return true;
                    }                 
                }
                 cout<<"\nWrong Password or Account number.\n";  
                return false;
            }        
            else
                cout << "\nNo accounts exist! Please sign up first.\n";
            return false;
       }

int count_(long long holder_number, Account_handling* accountsystem, int count2, int count){
    if(count2 > 0){
                for(int i = 0; i < count2; i++){                
                    if(holder_number == accountsystem[i].getnumber()){
                        count = i;
                        return count;
                    } 
                }
            cout<<"\nAccount number does not exist!";
            count = 0;
            return count;
    }
    else
         cout<<"\nAccount number does not exist!";
            count = 0;
            return count;
}
// account number validation

int account_number_validation(long long holder_number){
   
    int a = 0;
if(holder_number > 0)
{
    while(holder_number != 0 )    // checking total number of digits
    {
        int lastdigit = holder_number%10;
        holder_number = holder_number/10;
        a++;
    }
}
    return a;
}

 