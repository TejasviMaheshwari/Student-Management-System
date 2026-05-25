#include <iostream>
#include <iomanip>
#include <mysql.h>

using namespace std;

#define HOST "localhost"
#define USER "root"
#define PASS ""
#define DB "tejasvi_divyansh"

MYSQL *connection;

void connectDB(){
    connection = mysql_init(NULL);

    if(!mysql_real_connect(connection,HOST,USER,PASS,DB,0,NULL,0)){
        cout << "Connection Failed" << mysql_error(connection) << endl;
    }
    else{
            cout <<"Connected Successfully\n";
    }

}

void addStudent(){
    system("cls");
    cout <<"---Add Student Module---\n\n";
    string name , course;
    int age;
    cout<<"Enter Name: ";
    cin.ignore();
    getline(cin,name);
    cout<<"Enter Age: ";
    cin>>age;
    cout<<"Enter Course Name: ";
    cin>>course;
    char query[400];

    sprintf(query,"INSERT INTO students(name , age , course) VALUES('%s','%d','%s')",name.c_str(),age , course.c_str());

    if(mysql_query(connection,query)){

        cout<<"Insert Failed: "<<mysql_error(connection)<<endl;
    }
    else{

        cout<<"Student Added Successfully \n\n" << endl;
    }
}
void viewStudent(){
    system("cls");
    cout<<"---View Student Record Module---"<<endl;
    if(mysql_query(connection,"SELECT * FROM students")){

        cout<<"Query Failed! "<<endl;
    }
    MYSQL_RES *res = mysql_store_result(connection);
    MYSQL_ROW row;

    cout<<"\nID\t "<<setw(20)<<"NAME\t"<<setw(4)<<" AGE\t "<<setw(20)<<"COURSE\n";
    cout<<"--------------------------------------------------------------\n";
    while((row = mysql_fetch_row(res))){
        cout<< row[0] <<"\t"
            <<setw(20)<< row[1] <<"\t"
            <<setw(4)<< row[2] <<"\t"
            <<setw(20)<<row[3] << endl;
    }
    cout<<endl<<endl;
    mysql_free_result(res);

}
void deleteStudent(){
    system("cls");
    cout<<"---Delete Student Record Module---\n\n";
    int id;
    cout << "Enter Your ID: ";
    cin>>id;
    char query[400];

    sprintf(query,"DELETE FROM STUDENTS WHERE ID = %d",id);

    if(mysql_query(connection,query)){

        cout<<"Deletion Failed"<<mysql_error(connection)<<endl;
    }
    else{

        cout<<"Record Deleted Successfully!\n\n\n\n";
    }
}
int main()
{
     connectDB();
    int choice;

    while(true){
        cout << "--- Student Management System ---\n";
        cout <<"----------------------------------\n";
        cout <<"1. Add Student\n";
        cout <<"2. View Student\n";
        cout <<"3. Delete Student\n";
        cout <<"4. Exit\n";
        cin >> choice;
        switch (choice){
        case 1:
            addStudent();
            break;
        case 2:
            viewStudent();
            break;
        case 3:
            deleteStudent();
            break;
        case 4:
            cout<<"Thank You!\n";
            return 0;
        default:
            cout<<"Invaild Choice\n";

        }

    }
}
