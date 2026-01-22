#include <bits/stdc++.h>
using namespace std;

struct Task{
    int id;
    string title;
    string category;
    string deadline; // YYYY-MM-DD
    bool completed;
    int progress; //0–100
};

vector<Task>tasks;
int nextID=1;

// --------------------------------------------------------
// SAVE / LOAD
// --------------------------------------------------------
void saveData(){
    ofstream f("tasks.txt");
    for(auto &t:tasks){
        f<<t.id<<"|"<<t.title<<"|"<<t.category<<"|"<<t.deadline<<"|"
         <<t.completed<<"|"<<t.progress<<"\n";
    }
    f.close();
}

void loadData(){
    ifstream f("tasks.txt");
    if(!f.good())return;

    tasks.clear();
    string line;
    while(getline(f,line)){
        stringstream ss(line);
        string part;
        Task t;

        getline(ss,part,'|'); t.id=stoi(part);
        getline(ss,t.title,'|');
        getline(ss,t.category,'|');
        getline(ss,t.deadline,'|');
        getline(ss,part,'|'); t.completed=stoi(part);
        getline(ss,part,'|'); t.progress=stoi(part);

        tasks.push_back(t);
        nextID=max(nextID,t.id+1);
    }
    f.close();
}

// --------------------------------------------------------
// UTILITY
// --------------------------------------------------------
Task* getTask(int id){
    for(auto &t:tasks) if(t.id==id) return &t;
    return nullptr;
}

void backup(){
    system("copy tasks.txt backup_tasks.txt >nul");
    cout<<"Backup created!\n";
}

// --------------------------------------------------------
// FEATURES
// --------------------------------------------------------
void addTask(){
    Task t;
    t.id=nextID++;

    cin.ignore();
    cout<<"Title: ";
    getline(cin,t.title);

    cout<<"Category: ";
    getline(cin,t.category);

    cout<<"Deadline (YYYY-MM-DD): ";
    getline(cin,t.deadline);

    t.completed=false;
    t.progress=0;

    tasks.push_back(t);
    saveData();
    cout<<"Task added!\n";
}

void editTask(){
    int id; 
    cout<<"Enter task ID: ";
    cin>>id;

    Task* t=getTask(id);
    if(!t){ cout<<"Not found.\n"; return; }

    cin.ignore();
    cout<<"New title ("<<t->title<<"): ";
    getline(cin,t->title);

    cout<<"New category ("<<t->category<<"): ";
    getline(cin,t->category);

    cout<<"New deadline ("<<t->deadline<<"): ";
    getline(cin,t->deadline);

    cout<<"Progress (0-100): ";
    cin>>t->progress;

    cout<<"Completed? (1 yes / 0 no): ";
    cin>>t->completed;

    saveData();
    cout<<"Task updated!\n";
}

void deleteTask(){
    int id; 
    cout<<"Enter task ID to delete: ";
    cin>>id;

    vector<Task>newList;
    bool found=false;
    for(auto &t:tasks){
        if(t.id!=id) newList.push_back(t);
        else found=true;
    }
    tasks=newList;

    saveData();
    if(found) cout<<"Deleted.\n";
    else cout<<"Task not found.\n";
}

void listTasks(){
    if(tasks.empty()){
        cout<<"No tasks.\n";
        return;
    }

    cout<<"----------------------------------------\n";
    for(auto &t:tasks){
        cout<<"ID: "<<t.id<<"\n";
        cout<<"Title: "<<t.title<<"\n";
        cout<<"Category: "<<t.category<<"\n";
        cout<<"Deadline: "<<t.deadline<<"\n";
        cout<<"Completed: "<<(t.completed?"Yes":"No")<<"\n";
        cout<<"Progress: "<<t.progress<<"%\n";
        cout<<"----------------------------------------\n";
    }
}

void markComplete(){
    int id; 
    cout<<"Enter ID: ";
    cin>>id;
    Task* t=getTask(id);
    if(!t){ cout<<"Not found.\n"; return; }

    t->completed=true;
    t->progress=100;
    saveData();

    cout<<"Marked as completed!\n";
}

void searchTasks(){
    cin.ignore();
    string key;
    cout<<"Search keyword: ";
    getline(cin,key);

    for(auto &t:tasks){
        if(t.title.find(key)!=string::npos || t.category.find(key)!=string::npos){
            cout<<"ID "<<t.id<<" | "<<t.title<<" | "<<t.category<<"\n";
        }
    }
}

void sortTasks(){
    int choice;
    cout<<"1. By title\n2. By category\n3. By deadline\n";
    cin>>choice;

    if(choice==1)
        sort(tasks.begin(),tasks.end(),[](Task a, Task b){ return a.title<b.title; });

    else if(choice==2)
        sort(tasks.begin(),tasks.end(),[](Task a, Task b){ return a.category<b.category; });

    else if(choice==3)
        sort(tasks.begin(),tasks.end(),[](Task a, Task b){ return a.deadline<b.deadline; });

    saveData();
    cout<<"Sorted!\n";
}

void reminder(){
    cin.ignore();
    string deadline;
    cout<<"Enter deadline (YYYY-MM-DD): ";
    getline(cin,deadline);

    time_t now=time(nullptr);
    tm* n=localtime(&now);

    // Convert current date to string
    stringstream ss;
    ss<<1900+n->tm_year<<"-"
      <<setw(2)<<setfill('0')<<n->tm_mon+1<<"-"
      <<setw(2)<<setfill('0')<<n->tm_mday;

    string today=ss.str();

    if(today==deadline){
        cout<<"\aReminder! Your task is due today!\n";
    } else {
        cout<<"Not due today.\n";
    }
}

// --------------------------------------------------------
// MAIN MENU
// --------------------------------------------------------
int main(){
    loadData();

    while(true){
        cout<<"\n====== TO-DO LIST ======\n";
        cout<<"1. Add Task\n";
        cout<<"2. Edit Task\n";
        cout<<"3. Delete Task\n";
        cout<<"4. List Tasks\n";
        cout<<"5. Mark Complete\n";
        cout<<"6. Search\n";
        cout<<"7. Sort\n";
        cout<<"8. Reminder\n";
        cout<<"9. Backup\n";
        cout<<"0. Exit\n";
        cout<<"Choose: ";

        int c; 
        cin>>c;

        switch(c){
            case 1: addTask(); break;
            case 2: editTask(); break;
            case 3: deleteTask(); break;
            case 4: listTasks(); break;
            case 5: markComplete(); break;
            case 6: searchTasks(); break;
            case 7: sortTasks(); break;
            case 8: reminder(); break;
            case 9: backup(); break;
            case 0: return 0;
            default: cout<<"Invalid.\n";
        }
    }
}
