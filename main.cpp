#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <iomanip>
using namespace std;
struct room{
int RID;
int R_no;
bool Availability;
string type;
string size;
float R_price;
}Room;
struct booking{
int FID;
string U_name;
string email;
int p_no;
string address;
room Room;
bool is_cancelled=false;
}user;
struct room_service{
room Room1;
bool food;
bool grocery;
bool soap;
bool towel;
float price;
bool pay_status;
}service;
struct Payment{
room_service services;
float total_price;
}payment;
struct User {
    string username;
    string password;
};

vector<room> rooms;
vector<room> ava;
vector<room_service> serviced;
vector<booking> users;
vector<Payment> U_pay;
vector<User> admins;

void saveUsers();
void loadUsers();
bool isAdmin(string , string);
void createAdmin();
void addAdmin();
void modifyAdmin();
void add_room();
void r_service();
bool search(string ,string ,vector<room>&);
void book();
void payments();
void display_rooms();
void dispaly_users();
void cancel_reservation();
void booking_summary();
void load_info();
void save_info();
void search_user();
void admin_menu();
void reception_menu();

int main()
{
    load_info();
	loadUsers();
    
    if (admins.empty()) {
        createAdmin();
    }

    int r;
    string role, pass;
    char x;
    
Z:
 cout << "Login:\n ";
        cout << "Enter your username: ";
        cin >> role;
        cout << " Enter your password: ";
        cin >> pass;

        if (isAdmin(role, pass)) {
        	system("cls");
            reception_menu();
        } else {
            cout << "Do you want to try again(y/n)? ";
            cin >> x;
            if (x == 'y' || x == 'Y') goto Z;
            else return 0;
        }
	save_info();  
    return 0;
}

void saveUsers() {
    ofstream file("users.txt");
    for (auto &admin : admins) {
        file << admin.username << " " << admin.password << endl;
    }
    file.close();
}

void loadUsers() {
    ifstream file("users.txt");
    string uname, pass;
    while (file >> uname >> pass) {
        admins.push_back({uname, pass});
    }
    file.close();
}

bool isAdmin(string uname, string pass) {
    for (auto &admin : admins) {
        if (admin.username == uname && admin.password == pass) return true;
    }
    cout << "Invalid credentials!\n";
    return false;
}

void createAdmin() {
    string uname, pass;
    cout << "No admin found. Create an admin account.\n";
    cout << "Enter admin username: ";
    cin >> uname;
    cout << "Enter admin password: ";
    cin >> pass;
    admins.push_back({uname, pass});
    saveUsers();
    cout << "Admin account created successfully!\n";//rename admin -> receptions
}

void add_room(){
    int id,n,k,d;
    bool aval;
    string type,size;
    float pr;
    A:
cout<<"Please insert the Room id:";
cin>>id;
if (cin.fail() || id < 0){ cin.clear(); while(cin.get() !='\n'); cout << "Enter positive number only" << endl; goto A;}
        for(auto &room:rooms){
		if(id==room.RID){ cout<<"Room already exists please enter a unique id!"<<endl; goto A;}
		}
cout<<"Room n.o:";
cin>>n;
if (cin.fail() || n < 0){cin.clear(); while(cin.get() !='\n');;
        cout << "Enter positive number only" << endl; goto A;}
cout<<"type\n 1.Vip or 2. normal :";
cin>>k;
if (cin.fail() || k < 1||k>2){cin.clear(); while(cin.get() !='\n');;
        cout << "Enter the number 1 or 2" << endl; goto A;}
type=k==1?"Vip":"Normal";
cout<<"size\n 1. single 2. double 3. family :";
cin>>d;
if (cin.fail() || d < 1||d>3){cin.clear(); while(cin.get() !='\n');;
        cout << "Enter number between 1 and 3" << endl; goto A;}
size=d==1?"single":d==2?"double":"Family";
cout<<"Price:";
cin>>pr;
if (cin.fail() || pr < 0){cin.clear(); while(cin.get() !='\n');;
        cout << "Enter positive number only" << endl; goto A;}
aval=true;
rooms.push_back({id,n,aval,type,size,pr});
cout<<"DONE!!"<<endl;
}

void r_service(int id){
    bool food,soap,towel,grocery,chk=0;
    float price;

for(auto &room:ava){
    if(room.RID==id){
        chk=true;
    }
}
if(chk==0){
for(auto &rm:rooms) {
    if(rm.RID == id) {
        cout << "Please enter the room services you want for this room (1 if you want the service, else 0)?\n";
        cout << "Food price: 150 birr (1 or 0): "; cin >> food;
        cout << "Soap price: 25 birr (1 or 0): "; cin >> soap;
        cout << "Towel price: 150 birr (1 or 0): "; cin >> towel;
        cout << "Grocery price: 400 birr (1 or 0): "; cin >> grocery;
        price = float(food) * 150 + float(soap) * 25 + float(towel) * 150 + float(grocery) * 400;
        service.Room1 = rm; 
        service.Room1.R_price = rm.R_price;
        service.food = food;
        service.grocery = grocery;
        service.soap = soap;
        service.towel = towel;
        service.price = price;
        service.pay_status = 0;

        serviced.push_back(service);
        break;
    }
}
}
else{
    cout<<"Not Occupied!!\n";
}
}

bool search(string type,string size,vector<room>& ava){
    int counter=0;
    ava.clear();
for(auto &room:rooms){
    if(room.type==type && room.size==size && room.Availability){
        ava.push_back(room);
        counter++;
    }
}

if(counter==0){
    cout<<"Room not found!";
    return false;
}
else{
	cout<<"Rooms available\n";
    cout<<"Room Id"<<"\t"<<"Room n.o"<<"\t"<<"Availability"<<"\t"<<"Type"<<"\t"<<"Size"<<"\t"<<"Room_price"<<"\n";
for(int i=0;i<counter;i++){
    cout<<ava[i].RID<<"\t"<<ava[i].R_no<<"\t\t"<<ava[i].Availability<<"\t\t"<<ava[i].type<<"\t"<<ava[i].size<<"\t"<<ava[i].R_price<<"\n";
}
return true;}

}

void book(){
string ty,size;
char y;
cout<<" To search a room please enter its type and size:\n";
cin>>ty>>size;
bool x=search(ty,size,ava);
if(x==true){
	bool flag;
    int id,fid,pno;
    string name,email,add;
    ag:
cout<<"\n Please choose the room id you want to register on?\n";
cin>>id;
if (cin.fail() || id < 0){cin.clear(); while(cin.get() !='\n');;
        cout << "Enter positive number only" << endl; goto ag;}
for(auto &room:ava){
    if(room.RID==id){
    	D:
            cout<<"Enter the customers id:";
             cin>>fid;
             if (cin.fail() || fid < 0){cin.clear(); while(cin.get() !='\n');;
        cout << "Enter positive number only" << endl; goto D;}
             cout<<"Enter the customer's name:";
             cin>>name;
             cout<<"Enter the customer's email:";
             cin>>email;
             E:
             cout<<"Enter the customer's phone number:";
             cin>>pno;
             if (cin.fail() || pno < 900000000||pno>999999999){cin.clear(); while(cin.get() !='\n');
        cout << "Enter  number between 0900000000-0999999999" << endl; goto E;}
             cout<<"Enter the customer's address:";
             while(cin.get() !='\n');
             getline(cin,add);
              room.Availability=false;
        users.push_back({fid,name,email,pno,add,room,false});
        ava.erase(remove_if(ava.begin(), ava.end(),[](const ::room& r) { return !r.Availability; }),ava.end());
//        bool isUnavailable(const room& r) {
//    		return !r.Availability;
//		}
//		ava.erase(remove_if(ava.begin(), ava.end(), isUnavailable), ava.end());
		
       for(auto &rm:rooms){
        if(rm.RID==id){
            rm.Availability=false;
        }
       }
       cout<<"Do you want a room service with your reservation(y/n)? ";
       cin>>y;
       if(y=='y'||y=='Y'){
	   		r_service(id);
	   	}
       else{
	   		serviced.push_back({room,0,0,0,0,0.0,0});
		}
        cout<<"DONE!!"<<endl;
        flag=1;
    }
}
if(flag==0){
    	cout<<"Unavailable room please choose again!\n";
    	goto ag;
	}
}}

void payments(){
	bool flag=0,flagg=0;
    int Uid,x;
    float total_payment=0,tax=0;
    C:
cout<<" Enter the user id that want to pay:";
cin>>Uid;
if (cin.fail() || Uid < 0){cin.clear(); while(cin.get() !='\n');;
        cout << "Enter positive number only" << endl; goto C;}
for(auto &user:users){
    if(user.FID==Uid){
            total_payment+=user.Room.R_price;
            flag=1;
        for(auto &service:serviced){
            if(user.Room.RID==service.Room1.RID && service.pay_status==0){
                total_payment+=service.price;
                total_payment*=1.15;
                service.pay_status=1;
				U_pay.push_back({service,total_payment});
                tax=total_payment*0.15;
                cout<<"Recipt:\n";
                cout<<"Services partaken:\n";
                cout<<"Food....................."<<service.food<<endl;
                cout<<"Soap....................."<<service.soap<<endl;
                cout<<"Grocery.................."<<service.grocery<<endl;
                cout<<"Towel....................."<<service.towel<<endl;
                cout<<"Room cost: ..............."<<user.Room.R_price<<endl;
                cout<<"Tax (15%): ............  +"<<tax<<endl;
                cout<<"\nTotal Payment ............"<<total_payment<<endl<<endl;
                cout<<"Please choose payment method: 1.Card 2.Cash\n";
				cin>>x;
				cout<<"Thank You For Your Stay!!"<<endl;
				flagg=1;
				for(auto &room:rooms){if(user.Room.RID==room.RID) room.Availability=1;}
				user.Room.Availability=1;
            }
        }   
    }
}
	if(flag==0) cout<<"User Not Found!!"<<endl;
	if(flagg==0) cout<<"Room Is Not Occupied!!"<<endl;
}

void display_rooms(){
    cout<<"Room Id"<<"\t"<<"Room n.o"<<"\t"<<"Availability"<<"\t"<<"Type"<<"\t"<<"Size"<<"\t"<<"Room_price"<<"\n";
    for(auto &room:rooms){
            cout<<room.RID<<"\t"<<room.R_no<<"\t\t"<<room.Availability<<"\t\t"<<room.type<<"\t"<<room.size<<"\t"<<room.R_price<<"\n";
    }

}

void dispaly_users(){
cout<<left<<setw(10)<<"User id"<<setw(20)<<"User name"<<setw(30)<<"Email"<<setw(15)<<"Phone number"<<setw(20)<<"Address"<<setw(10)<<"Room id"<<"\n";
for(auto &user:users){
	for(auto &room:rooms){ if(user.Room.RID==room.RID && !room.Availability){
    cout<<left<<setw(10)<<user.FID<<setw(20)<<user.U_name<<setw(30)<<user.email<<setw(15)<<user.p_no<<setw(20)<<user.address<<setw(10)<<user.Room.RID<<"\n";
}
}
}
}

void cancel_reservation(){
	int Uid;
	string name;
	char x;
	B:
	bool flag=0;
	cout<<" Enter the your user id: ";
	cin>>Uid;
	if (cin.fail() || Uid < 0){cin.clear(); while(cin.get() !='\n');;
        cout << "Enter positive number only" << endl; goto B;}
	cout<<"Enter your name: ";
	cin>>name;
	for(auto &user:users){
		if(user.FID==Uid && user.U_name!=name){
			cout<<"Incorrect Name!"<<endl;
			flag=1;
		}
    	if(user.FID==Uid && user.U_name==name){
    		cout<<"Room ID\tRoom No\tType\tSize"<<endl;
    		cout<<user.Room.RID<<"\t"<<user.Room.R_no<<"\t"<<user.Room.type<<"\t"<<user.Room.size<<endl;
    		cout<<"Do you want to cancel your reservation?(y/n)"<<endl;
    		cin>>x;
    		if(x=='y' || x=='Y'){
    			user.Room.Availability=1;
    			user.is_cancelled=true;
    			for(auto &room:rooms){if(user.Room.RID==room.RID) room.Availability=1;}
    			users.erase(remove_if(users.begin(), users.end(),[](const ::booking& r) { return r.is_cancelled; }),users.end());
    			flag=1;
    			cout<<"Resrevation Cancelled Successfully!"<<endl;
//    			bool isUnavailable(const booking& r) {
//    				return r.Room.Availability;
//				}
//				users.erase(remove_if(users.begin(), users.end(), isUnavailable), users.end());
			}
    	}
	}
	if(flag==0) cout<<"ID not found!"<<endl;
}

void booking_summary() {
    cout << "\n********** Booking Summary **********\n";
    cout << "Total Bookings: " << users.size() << endl;
    cout << "-------------------------------------\n";
    cout << "User ID\tName\tRoom ID\tType\tSize\n";

    for (auto &user : users) {
        cout << user.FID << "\t" << user.U_name << "\t" << user.Room.RID << "\t" 
             << user.Room.type << "\t" << user.Room.size << endl;
    }
    cout << "*************************************\n";
}

void load_info(){
	ifstream infile;
	infile.open("Room_info.txt", ios::in);
    if(!infile.is_open()){
        cout<<"File not found!"<<endl;
    }
    else{
        while(infile>>Room.RID>>Room.R_no>>Room.type>>Room.size>>Room.R_price>>Room.Availability){
            rooms.push_back(Room);
        }
    }
    ifstream ifile;
    ifile.open("Guest_info.txt", ios::in);
    if(!ifile.is_open()){
        cout<<"File not found!"<<endl;
    }
    else{
        while(ifile>>user.FID>>user.U_name>>user.email>>user.p_no>>user.address){
            ifile>>user.Room.RID>>user.Room.R_no>>user.Room.type>>user.Room.size>>user.Room.R_price>>user.Room.Availability>>user.is_cancelled;
            users.push_back(user);
        }

        }
        ifstream iifile;
    iifile.open("Service_info.txt", ios::in);
    if(!iifile.is_open()){
        cout<<"File not found!"<<endl;
    }
    else{
        while(iifile>>service.Room1.RID>>service.food>>service.grocery>>service.soap>>service.towel>>service.price>>service.pay_status){
        	serviced.push_back(service);
		}
		}
		ifstream iiifile;
    iiifile.open("Payment_info.txt", ios::in);
    if(!iiifile.is_open()){
        cout<<"File not found!"<<endl;
    }
    else{
        while(iiifile>>payment.services.Room1.RID>>payment.services.Room1.R_price>>payment.services.price>>payment.total_price){
        	U_pay.push_back(payment);
		}
		}
}

void save_info(){
	ofstream outfile("Room_info.txt" ,ios::out);
    for(int i=0;i<rooms.size();i++){
        outfile<<rooms[i].RID<<"\t"<<rooms[i].R_no<<"\t"<<rooms[i].type<<"\t"<<rooms[i].size<<"\t"<<rooms[i].R_price<<"\t"<<rooms[i].Availability<<endl;
    }
    outfile.close();
    if(!users.empty()){
    ofstream ofile("Guest_info.txt" ,ios::out);
    for(int i=0;i<users.size();i++){
    ofile<<users[i].FID<<"\t"<<users[i].U_name<<"\t"<<users[i].email<<"\t"<<users[i].p_no<<"\t"<<users[i].address<<"\t"<<users[i].Room.RID<<"\t"<<users[i].Room.R_no<<"\t"<<users[i].Room.type<<"\t"<<users[i].Room.size<<"\t"<<rooms[i].R_price<<"\t"<<users[i].Room.Availability<<"\t"<<users[i].is_cancelled<<endl;
    }
    ofile.close();}
    if(!serviced.empty()){
    ofstream oufile("Service_info.txt" ,ios::out);
    for(int i=0;i<serviced.size();i++){
    	oufile<<serviced[i].Room1.RID<<"\t"<<serviced[i].food<<"\t"<<serviced[i].grocery<<"\t"<<serviced[i].soap<<"\t"<<serviced[i].towel<<"\t"<<serviced[i].price<<"\t"<<serviced[i].pay_status<<endl;
	}
	oufile.close();
	}
	if(!U_pay.empty()){
    ofstream ouufile("Payment_info.txt" ,ios::out);
    for(int i=0;i<U_pay.size();i++){
    	ouufile<<U_pay[i].services.Room1.RID << "\t"<< U_pay[i].services.Room1.R_price<<"\t"<< U_pay[i].services.price << "\t" << U_pay[i].total_price << endl;
	}
	ouufile.close();
	}
}

void search_user(){
	string name;
	bool c=0;
	cout<<"Enter the name of the user you want to search: ";
	cin>>name;
	cout<<left<<setw(10)<<"User id"<<setw(20)<<"User name"<<setw(30)<<"Email"<<setw(15)<<"Phone number"<<setw(20)<<"Address"<<setw(10)<<"Room id"<<"\n";
	for(auto &user:users){
	if(user.U_name==name){
		cout<<left<<setw(10)<<user.FID<<setw(20)<<user.U_name<<setw(30)<<user.email<<setw(15)<<user.p_no<<setw(20)<<user.address<<setw(10)<<user.Room.RID<<"\n";
		c=1;
	}
}
if(c==0) cout<<"There is no one with the specified name!"<<endl;
}


void reception_menu(){
    int choice;
    char y;
    cout << setw(20) << "*" << string(48, '*') << "*\n"<< setw(20) << "*" << string(48, ' ') << "*" << endl; 
    cout << setw(20) << "*" << string(17, ' ') << "\033[1m WELCOME TO M5 \033[1m" << string(16, ' ') << "*" << endl;
    cout << setw(20) << "*" << string(48, ' ') << "*\n"<< setw(20) << "*" << string(48, '*') << "*" << endl;
    do{
//        cout << "********************************************************************\n";
//        cout << "********************* \033[1m M5 HOTEL MANAGEMENT \033[1m ********************\n";
//        cout << "********************************************************************\n";
    x:
        cout << "\n\t\t\t\t\033[4mMENU\033[0m\n";
        cout << "\t\t1. Add a Room" << endl;
        cout << "\t\t2. Booking summary" << endl;
        cout << "\t\t3. Book a room" << endl;
        cout << "\t\t4. Cancel reservation" << endl;
        cout << "\t\t5. Payment" << endl;
        cout << "\t\t6. List" << endl;
        cout << "\t\t7. Exit" << endl;
        cout << "\t\nYour choice: ";
        cin >> choice;

        if (cin.fail()) { 
            cin.clear(); 
            while (cin.get() != '\n'); 
            cout << "Invalid choice please try again!" << endl; 
            goto x; 
        }

        switch(choice){
            case 1:
                add_room();
                break;
            case 2:
                booking_summary();
                break;
            case 3:
                book();
                break;
            case 4:
                cancel_reservation();
                break;
            case 5:
                payments();
                break;
            case 6:
            j:
                cout << "1. Search users\n2. List users\n3. List rooms\n4. Go back to main menu\n";
                cout << "Enter your choice: ";
                cin >> choice;

                if (cin.fail()) { 
                    cin.clear(); 
                    while (cin.get() != '\n'); 
                    cout << "Invalid choice please try again!" << endl; 
                    goto j; 
                }

                if(choice == 1) search_user();
                else if(choice == 2) dispaly_users();
                else if(choice == 3) display_rooms();
                else if(choice==4) goto x;
                else { 
                    cout << "Invalid choice!" << endl; 
                    goto j;
                }
                break;
            case 7:
                return;
            default:
                cout << "Invalid choice!" << endl;
                goto x;
        }

        cout << "Do you want to continue? (y/n)\n";
        cin >> y;
    } while(y == 'Y' || y == 'y');
}