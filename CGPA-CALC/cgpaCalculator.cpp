#include<iostream>
#include<string>
#include<iomanip>
using namespace std;
    

class course{
    public:
        string coursename;
        int credithours ;
        float gradepoints;
        
    void input(){
        cout<< "Enter course name:  ";
        cin.ignore();
        getline(cin, coursename);

        cout<<"Enter gradepoints[0-10]: ";
        cin>> gradepoints;

        while(gradepoints<0 || gradepoints>10){
            cout<<"Invalid gradepoints , please Enter again : ";
            cin>> gradepoints;
        }

        cout<<"Enter credithours: ";
        cin>>credithours;

        while(credithours<0){
            cout << " credithours must be  more than 0 , please Enter again : ";
            cin>>credithours;
        }
    }

    float getgradepoints(){
        return gradepoints*credithours;
    }

};

class cgpaCalculator{
    private:

        course courses[50];
        int n ;
        int totalcredits;
        float totalgradepoints;
        float cgpa;

    public :
    cgpaCalculator(){
        totalgradepoints = 0 ;
        totalcredits = 0 ;
        cgpa = 0 ;
    }


    void inputCourses(){
        cout << "=============== CGPA CALCULATOR ===============\n";

        cout<<"Enter number of courses[1-50]: ";
        cin>>n;

        while(n<=0 && n>50){
            cout << "Enter valid number of courses[1-50]";
            cin>>n;
        }

        for(int i = 0 ; i< n ; i++){
            cout << "\n----------course " << i+1 << "----------\n";
            courses[i].input();
        }
    }

    void calculateCgpa(){
        totalcredits = 0 ;
        totalgradepoints = 0 ;

        for(int i =0 ; i< n ; i++){
            totalcredits += courses[i].credithours;

            totalgradepoints += courses[i].getgradepoints();
        }

        cgpa = totalgradepoints/totalcredits;
    }

    void displayResult(){
        cout<<"==============================RESULT==============================\n";

        cout<<left<<setw(20) << "course"<< setw(15) << "gradepoint" 
        << setw(15) << "credits" << setw(15) <<"grade score"<<endl;

        cout<<"\n------------------------------------------------------------\n";
        
        for(int i = 0 ; i<n ; i++){ 

        cout<<left<< setw(20) << courses[i].coursename<<setw(15) << courses[i].gradepoints 
        << setw(15) << courses[i].credithours << setw(15) <<courses[i].getgradepoints()<<endl;

        }
        
        cout<<"\n------------------------------------------------------------\n";

        cout << "\ncredits points  : " << totalcredits << endl;
        cout << "Total grade poins : " << totalgradepoints << endl;
        cout << fixed << setprecision(2);
        cout << "Final cgpa        : " << cgpa << endl;
    }
};

int main(){
    
    cgpaCalculator students ;

    students.inputCourses();
    students.calculateCgpa();
    students.displayResult();

    return 0 ;
}