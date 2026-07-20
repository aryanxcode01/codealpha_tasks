#include<iostream>
#include<string>
#include<fstream>
using namespace std;

void registerUser(){
    string username , password;

    cout<<"Enter username:";
    cin>>username;

    cout<<"Enter password: ";
    cin>>password;

    while(password.length()<6){
        cout<<"password length does not smaller than 6 words\n";

        cout<<"Enter  password: ";
        cin>>password;
    }

    ifstream infile("users.txt");
    string u , p ;

    // check duplicate username

    while(infile>> u >> p){
        if(u==username){
            cout<<"Error:Username alredy exists!\n";

            infile.close();
            return ;
        }
    }
    infile.close();

    // store new user
    ofstream outfile("users.txt",ios::app);

    outfile<< username << " " << password << endl;

    outfile.close();

    cout<<"Registration successful";
}

void changePassword(string username){

    string  oldPass , newPass;

    cout<<"Enter oldPass: ";
    cin>>oldPass;

    cout<<"Enter newPass: ";
    cin>>newPass;

    while(newPass.length()<6){
        cout<<"password must be atleast 6 words long\n";

        cout<<"Enter  password: ";
        cin>>newPass;
    }

    ifstream infile("users.txt");
    ofstream temp("temp.txt");


    string u , p ;
    bool found = false ;

    while(infile >> u >> p ){

        if(u==username && p  == oldPass){

            temp << u << " " << newPass << endl;

            found = true ;
        }

        else{
            temp << u <<" " << p << endl;
        }
    }

    infile.close();
    temp.close();

    remove("users.txt");
    rename("temp.txt" ,"users.txt");

    if(found){
        cout<< "\nPassWord changed successfully...!!!" << endl;
    }

    else {
        cout<<"\nInvalid username or old password" << endl;
    }
}

void deleteAccount(string username) {

    string password;

    cout << "Enter your password to confirm: ";
    cin >> password;

    ifstream infile("users.txt");
    ofstream temp("temp.txt");

    string u, p;
    bool deleted = false;

    while (infile >> u >> p) {

        if (u == username && p == password) {
            deleted = true;
            continue;           // Skip writing this account
        }

        temp << u << " " << p << endl;
    }

    infile.close();
    temp.close();

    remove("users.txt");
    rename("temp.txt", "users.txt");

    if (deleted)
        cout << "\nAccount deleted successfully!\n";
    else
        cout << "\nIncorrect password. Account not deleted.\n";
}

void userMenu(string username){
    int choice ;

    do{
        cout<<"\n========== Welcome " << username <<" ==========\n";
        cout<<"1. Change password\n";
        cout<<"2. Delete account\n";
        cout<<"3. Log out\n";

        cout<<"Enter choice: ";
        cin>>choice;

        switch(choice){
            case 1 :
                changePassword(username);
                break;

            case 2 :
                deleteAccount(username);
                break;
            case 3 :
                cout<<"\nLogging out successfully !!!!" << endl;
                break;

            default:
                cout<<"Invalid Choice\n";
        }
    }while(choice!=2);
}

void loginUser(){
    string username , password;

    cout<<"Enter username: ";
    cin>>username;

    cout<<"Enter password: ";
    cin>>password;

    ifstream infile("users.txt");

    string u , p ;
    bool found = false ;

    while(infile >> u >> p ){
        if(u==username && p==password){
            found = true ;
            break;
        }
    }

    infile.close();

    if(found){
        cout<<"\nlogin successful! Welcome " << username << endl;
        userMenu(username);
    }

    else{ 
        cout << "\nInvalid username or password\n";
    }
}

int main(){
    int choice ;

    do{ 
    cout<<"\n========== Login and Registration System ==========\n";
    
    cout<<"1.Registration\n";
    cout<<"2.Login\n";
    cout<<"3.exit\n";
    

    cout<<"Enter  choice : ";
    cin>>choice ;

        switch(choice){
            case 1: 
                registerUser();
                break;
        
            case 2:
                loginUser();
                break;

            case 3 :
                cout<<"Thank You!";
                break;

            default: 
                cout<<"Invalid choice\n";
        }
        
    }while(choice!=3);

    return 0 ;
}