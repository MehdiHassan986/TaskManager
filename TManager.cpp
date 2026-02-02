#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// DATA STRUCTURES

struct Date{
    int day; 
	int month;
	int year;
};

struct Task{
    int id;
    string title;
    string description;
    Date dueDate;
    bool completed;
    Task* next;
};

// INPUT HELPERS

Date inputDate(){
    Date d;
    cout<<"Enter Date (DD MM YYYY): ";
    cin>>d.day>>d.month>>d.year;
    return d;
}

// FILE HELPERS

void writeTask(ofstream& file,Task* t){
    file<<t->id<<endl;
    file<<t->title<<endl;
    file<<t->description<<endl;
    file<<t->dueDate.day<<" "<<t->dueDate.month<<" "<<t->dueDate.year<<endl;
    file<<t->completed << endl;
    file<<"-------------------------------------"<<endl;
}

bool readTask(ifstream& file, Task& t){
    if(!file>>t.id) 
		return false;
    file.ignore();
    getline(file,t.title);
    getline(file,t.description);

    file>>t.dueDate.day>>t.dueDate.month>>t.dueDate.year;
    file>>t.completed;
    file.ignore();
    string sep;
    getline(file,sep); // ----- => FOR SEPARATION
    return true;
}

// TASK MANAGER CLASS

class TaskManager{
private:
    Task* head;

    void rewriteFile(){
        ofstream file("Tasks.txt", ios::out);
        Task* curr = head;
        while(curr){
            writeTask(file, curr);
            curr = curr->next;
        }
        file.close();
    }

public:
     TaskManager() {
        head = nullptr;

        ifstream file("Tasks.txt");
        if (!file) 
			return;

        while (true) {
            Task* t = new Task;
            t->next = nullptr;

            if (!readTask(file, *t)) {
                delete t;
                break;
            }

            if (!head)
                head = t;
            else {
                Task* temp = head;
                while (temp->next)
                    temp = temp->next;
                temp->next = t;
            }
        }
        file.close();
    }

    bool isEmpty(){
        return head == nullptr;
    }

    void addTask() {
        Task* t = new Task;
        t->completed = false;
        t->next = nullptr;

        cout << "Enter ID: ";
        cin >> t->id;
        cin.ignore();

        cout << "Enter Title: ";
        getline(cin, t->title);

        cout << "Enter Description: ";
        getline(cin, t->description);

        t->dueDate = inputDate();

        if(!head) 
			head = t;
        else {
            Task* temp = head;
            while(temp->next)
				temp = temp->next;
            	temp->next = t;
        }

        ofstream file("Tasks.txt", ios::app);
        writeTask(file, t);
        file.close();

        cout << "Task added."<<endl;
    }

    void removeTask(){
        if (isEmpty()){
        	return;
		}
        int id;
        cout<<"Enter ID to delete: ";
        cin>>id;

        Task* temp = head;
        Task* prev = nullptr;

        while (temp!=nullptr){
            if (temp->id == id) {
                if (!prev) 
					head = temp->next;
                else 
					prev->next = temp->next;

                delete temp;
                rewriteFile();
                cout << "Task deleted......."<<endl;
                return;
            }
            prev = temp;
            temp = temp->next;
        }
        cout << "Task not found...."<<endl;
    }

    void updateTask(){
        int id;
        cout<<"Enter ID to update: ";
        cin>>id;
        cin.ignore();

        Task* temp = head;
        while (temp!=nullptr) {
            if (temp->id == id) {
                cout << "New Title: ";
                getline(cin, temp->title);

                cout << "New Description: ";
                getline(cin, temp->description);

                temp->dueDate = inputDate();

                rewriteFile();
                cout << "Task updated...."<<endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Task not found..."<<endl;
    }

    void displayTasks(){
    if (head == nullptr){
        cout<<"No tasks to display."<<endl;
        return;
    }
    Task* temp = head;
    while(temp!=nullptr) {
        cout<<"ID: " << temp->id << endl;
        cout<<"Title: " << temp->title << endl;
        cout<<"Description: " << temp->description << endl;
        cout<<"Due Date: "<<temp->dueDate.day<<"-"<<temp->dueDate.month<<"-"<<temp->dueDate.year<<endl;
        cout << "Status: "<<(temp->completed ? "Completed" : "Pending")<<endl;
        cout << "--------------------------------------"<<endl;
        temp = temp->next;
    }
}

    
    void searchTask(){
    ifstream file("Tasks.txt");
    if (!file){
        cout<<"File not found........."<<endl;
        return;
    }
    int id;
    cout<<"Enter ID to search: ";
    cin>>id;

    Task t;
    while(readTask(file, t)){
        if(t.id == id){
            cout << "FOUND\n";
            cout << "Title: " << t.title << endl;
            cout << "Description: " << t.description << endl;
            cout << "Status: " << (t.completed ? "Completed" : "Pending") << endl;
            file.close();
            return;
        }
    }

    cout << "Task not found.\n";
    file.close();
}

    void markCompleted(){
        int id;
        cout<<"Enter ID: ";
        cin>>id;

        Task* temp = head;
        while(temp!=nullptr){
            if (temp->id == id) {
                temp->completed = true;
                rewriteFile();
                cout<<"Marked completed."<<endl;
                return;
            }
            temp = temp->next;
        }
        cout<<"Task not found."<<endl;
    }
};

int main() {
    TaskManager tm;
    int choice;

    do {
    	cout<<"===========TASK MANAGER MENU=========="<<endl;
    	cout<<"=		1.Add						"<<endl;
    	cout<<"=		2.Remove					"<<endl;
    	cout<<"=		3.Update					"<<endl;
    	cout<<"=		4.Display					"<<endl;
    	cout<<"=		5.Search					"<<endl;
    	cout<<"=		6.Mark Complete				"<<endl;
    	cout<<"=		7.Exit						"<<endl;
    	cout<<"====================================="<<endl;
    	cout<<"Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
		 	tm.addTask(); 
			break;
        case 2: 
			tm.removeTask(); 
			break;
        case 3: 
			tm.updateTask(); 
			break;
        case 4: 
			tm.displayTasks(); 
			break;
        case 5:
			tm.searchTask(); 
			break;
        case 6: 
			tm.markCompleted(); 
			break;
        case 7: 
			cout<<"Exit"<<endl; 
			break;
        default: 
			cout<<"Invalid.............."<<endl;
        }
    } while(choice != 7);
    return 0;
}