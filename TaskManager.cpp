#include<iostream>
#include<string>
#include<fstream>
using namespace std;
int taskCount=0;
struct Date{
    int day;
    int month;
    int year;
};

struct Time{
    int hours;
    int minutes;
};

struct Task{
    int id;
    string title;
    string description;
    Date dueDate;
    Time dueTime;
    Task* next;
};
Date dateinput(){
	Date d1;
	char dash1;
	cout<<"Enter Date : (DD-MM-YYYY) "; 
	cin >> d1.day >>dash1 >> d1.month>>dash1 >> d1.year;
	return d1;
}
Time timeinput(){
	Time t1;
	char dash2;
	cout<<"Enter time : (HH-MM)";
	cin >> t1.hours>>dash2>>t1.minutes;
	return t1;
}
class TaskManager{
private:
    Task* head;
public:
    TaskManager() {
    	head=nullptr;
	}
	
	bool isempty(){
		return(head == nullptr);
	}
	
    int addTask(int val){
    	Task* ptr=new Task;
    	cout<<"Enter Task Id : ";
    	cin>>ptr->id;
    	cout<<"Enter Task Title : ";
    	cin>>ptr->title;
    	cout<<"Enter Description : ";
    	cin>>ptr->description;
   		ptr->dueDate=dateinput();
   		ptr->dueTime=timeinput();
   		ptr->next=nullptr;
   		if(head==nullptr){
   			head=ptr;
		   }else {
		   	Task* temp=head;
		   	while(temp!=nullptr){
		   		temp=temp->next;
			   }
			   temp->next=ptr;
		   }
		   ofstream file("Tasks.txt",ios::app);
		   if(!file){
		   	cout<<"Error Opening the file!"<<endl;
		   	return;
		   }else {
		   	file<<ptr->id <<" "<<ptr->title <<" "<<ptr->description<<" "<<ptr->dueDate <<" "<<ptr->dueTime<<endl;
		   	cout<<"the following record added successfully"<<endl;
		   	cout<<"ID : "<<ptr->id;
		   	cout<<"Title :"<< ptr->title;
		   	cout<<"Description: "<<ptr->description;
		   	cout<<"Due Date : "<<ptr->dueDate;
		   	cout<<"Due time : "<<ptr->dueTime;
		   	file.close();
		   }
		   return 1;
	}
	void remove(){
		Task* temp=head;
		Task* prev=nullptr;
		int i;
		cout<<"enter id to delete: "<<endl;
		cin>>i;
		while(temp!=nullptr){
			if(i==temp->id){
				if(prev==nullptr){
					head=temp->next;
				}else {
					prev->next=temp->next;                  // A-->B --> C (A direclty linked to C) (B is removed)
				}
				delete temp;
				cout<<"deleted successfully"<<endl;
				ofstream file("Tasks.txt",ios::out);
				if(!file){
					cout<<"Error opening the file!"<<endl;
					return;
				}else {
					Task* curr=head;
					while(curr!=nullptr){
						file<<curr->id<<" "<<curr->title<<" "<<curr->description<<" "<<curr->dueDate<<" "<<curr->dueTime<<endl;
						curr=curr->next;
					}
					file.close();
				}
			}
		}
		prev=temp;
		temp=temp->next;
	}
	void updateTask()
	{
		int ID;
		Task* temp =head;
		cout<<"Enter Id to update!!"<<endl;
		cin  >> ID;
		while(temp!=nullptr){
			if(ID ==temp->id){
				cout<<"\n===UPDATE TASK DETAILS==="<<endl;
				cout<<"Enter Task Id : ";
    			cin>>temp->id;
    			cout<<"Enter Task Title : ";
    			cin>>temp->title;
    			cout<<"Enter Description : ";
    			cin>>temp->description;
   				temp->dueDate=dateinput();
   				temp->dueTime=timeinput();
			    cout<<"record updated successfully"<<endl;
			    ofstream file("Tasks.txt",ios::out);
			    if(!file()){
			    	cout<<"Error opening the file!!"<<endl;
			    	return;
				}
				Task* curr=head;
				while(curr!=nullptr){
					file<<curr->id<<" "<<curr->title<<" "<<curr->description<<" "<<curr->dueDate<<" "<<curr->dueTime<<endl;
					curr=curr->next;
				}
				file.close();
			    return;
			}else{
				cout<<"Task not found......."<<endl;
			}
			temp=temp->next;
		}
		
		
	}
	
	void display(){
		Task* temp=head;
		while(temp!=nullptr){
			cout<<" Id: "<<temp->id;
			cout<<" Title :"<<temp->title;
			cout<<" Description: "<<temp->description;
			cout<<" Due date :"<<temp->dueDate;
			cout<<" Due time :"<<temp->dueTime;
			
			temp=temp->next;
		}
	}
	
	void searchTask(){
		int id1,i1;
		string t;
		string d;
		Date dd;
		Time dt;
		bool found=false;
		ifstream file("Tasks.txt");
		if(!file){
			cout<<"File not found....."<<endl;
			return;
		} else {
			cout<<"Enter id1 to search a task : "<<endl;
			cin>>id1;
			while(file>>i1>> t>> d >>dd>>dt){
				if(id1==i1){
					cout<<"----Record found!!"<<endl;
					cout<<"ID : "<<i1<<endl;
					cout<<"Title : "<<t <<endl;
					cout<<"Description : "<<d <<endl;
					cout<<"Due Date : "<<dd <<endl;
					cout<<"Due Time : "<<dt <<endl;
					found =true;
					break;
				}
			}
		}
		if(!found){
			cout<<"Record doesn't exist....."<<endl;
		}
		file.close();
	}
	
	int CountTask(){
		Task* temp=head;
		while(temp != nullptr){
			taskCount++;
			temp=temp->next;
		}
		cout<<"Total task count = "<<taskcount<<endl;
	}
	
	void markTaskCompleted(){
		int i_d;
		char option; 
		Task* temp=head;
		cout<<"Enter i_d to mark task : ";
		cin>>i_d;
		if(isempty()){
			cout<<"No Tasks are available"<<endl;
			return;
		}
		while(temp!=nullptr){
			if(i_d == temp->id){
				cout<<" Press '+' to  Mark it as done/completed! : "<<endl;
				cout<<"Press '-' to Unmark! "<<endl;
				cin >>option;
				switch(option){
					case '+':
						cout<<"Marked! as completed!"<<endl;
						break;
					case '-':
						cout<<"Unmarked!!"<<endl;
						break;
						default:
							cout<<"Invalid Choice!!"<<endl;
				}
				
				return;
			}else {
				cout<<"Task not found!!"<<endl;
			}
			temp=temp->next;
		}
		
	}
	
	void clearAllTask(){
		Task* temp=head;
		while(temp!=nullptr){
			Task* curr=temp;
			temp=temp->next;
			delete curr;
		}
		head=nullptr;
		taskCount=0;
		cout<<"All tasks cleared successfully."<<endl;
	}
};
int main(){
    TaskManager tm;
    int choice;
    do{
        cout<<"\n===TASK MANAGER==="<<endl;
        cout<<"1. Add Task"<<endl;
        cout<<"2. Remove Task"<<endl;
        cout<<"3. Update Task"<<endl;
        cout<<"4. Display Tasks"<<endl;
        cout<<"5. Search Task"<<endl;
        cout<<"6. Count Tasks"<<endl;
        cout<<"7. Mark Task as Completed"<<endl;
        cout<<"8. Clear All Tasks"<<endl;
        cout<<"9. Exit"<<endl;
        cout<<"Enter your choice: ";
        cin>>choice;
        switch(choice){
            case 1:
                tm.addTask(1);
                break;
            case 2:
                tm.remove();
                break;
            case 3:
                tm.updateTask();
                break;
            case 4:
                tm.display();
                break;
            case 5:
                tm.searchTask();
                break;
            case 6:
                tm.CountTask();
                break;
            case 7:
                tm.markTaskCompleted();
                break;
            case 8:
                tm.clearAllTask();
                break;
            case 9:
                cout<<"Exiting..."<<endl;
                break;
            default:
                cout<<"Invalid choice! Please try again."<<endl;
        }
    }while(choice != 9);
    return 0;
}