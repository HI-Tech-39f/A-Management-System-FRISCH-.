#include<iostream>
#include<string>
#include<iomanip>
#include<fstream>
#include<cstdio>
#include<stdexcept>

using namespace std;
int size;                     //this will store the no of users of this application.
float discount;               //discount variable
void set_discount();          //to read the value of discount from discount file. 
void lines();                 //this will tell the no of users in user.txt file
void read_data_admin(string[],string[],int&);                                    //this will read the personal data of admin for login.
void read_data_customer(string[],string[],string[],int&);                        //this will read the personal data of customers for login.
string getfield(string,int);                                                     //this is used to read a specific field from a string line using comma concept.
bool verify(string,string,string [],string [],int);                              //this will verify the admin domain id from the admin.txt file
bool verify_customer(string,string,string [],string [],int,string[],string&);    //this will verify the customer id from the users.txt file
void admin_dash_board(string);                                                   //this will bring you to the admin dashboard.
void add_fruit();                                                                //this is used to add a new category by the admin only.
void show_categories();                                                          //this is used to show the aal categories either to admin or to user from the file categories.txt 
void read_fruit(string[],string[],int&);                                         //this will read all the fruit categories in the string arrays from the file categories.txt
void add_new_categories();                                                       //this function is used to remove all the categories and new ones by the admins.
void discount_per(); 
void update(string,string);                                                            //this is used to show or changes discount percentage by the admi
int lines_categ();
void customer_dash_board(string,string);                                         //this will bring you to the customer dash board
void n_of_categories(int&,string);                                               //to find the no of categories from the categories .txt file
void select_items(string[],float[],int,int&,string[]);                           //this function will allow the customers to select different categories to buy.
void select_more_items(string[],float[],int,int&,string[]);                      //this will ask the customer to add more categories
float getfield_price(string,int);                                                //this will read the prices of different categories from categories.txt file
 void find_prices(string[],float[],int);                                         //this will calculate the bill for the selected categories according to their prices
 void check_item(string[]);                                                      //this function will compare the categories selected by customers with the categories in the categories.txt file
bool check_username(string,int);
void flag(string[],string,int);
bool check_symbol(string);
 int main()
{
    mainmenu:
    system("cls");
    string t;
    cout<<"\n\t\t\tWELCOME TO FRISCH";
    cout<<endl<<"Please select login type\nPress 1 for ADMIN\nPress 2 for Customer\nPress 3 to add a new Account\nPress 0 to exit "<<endl;
    cin>>t;
    _sleep(200);
    if(t=="1")
    {
        int idx=0;
        const int s=3;
        string name[s],pass[s],admin_id,admin_password;
        read_data_admin(name,pass,idx);
        label1:
        cout<<"\nADMIN DOMAIN : ";
        cin>>admin_id;
        cout<<"\nPASSWORD : ";
        cin>>admin_password;
        _sleep(300);
        bool value=verify(admin_id,admin_password,name,pass,idx);
        if(value==0)
        {
           cout<<"\nIncorrect user name or password. ";
           goto label1;
           
        }
        if(value==1)
        {
            cout<<"\nLogging in please wait while we fetch you to the ADMIN DASH BOARD";
           _sleep(1000); 
           admin_dash_board(admin_id);
        }



    }
    else if(t=="2")
    {
         int idx=0;
         lines();
         cout<<"\n"<<size;
        string name[size],pass[size],customer_names[size],customer_id,customer_password,o_name;
        read_data_customer(name,pass,customer_names,idx);
        label2:
        cout<<"\nCUSTOMER DOMAIN : ";
        cin>>customer_id;
        cout<<"\nPASSWORD : ";
        _sleep(400);
        cin>>customer_password;
        bool value=verify_customer(customer_id,customer_password,name,pass,idx,customer_names,o_name);
        if(value==0)
        {
            string n;
           cout<<"\nIncorrect user name or password. or register an frisch account. ";
           cout<<"\npress 1 to re enter or \npress any other key for mainmenu : ";
           cin>>n;
           if(n=="1") goto label2;
           else goto mainmenu;
        }
        if(value==1)
        {
              cout<<"\nLogging in please wait while we fetch you to the CUSTOMER DASH BOARD";
           _sleep(1000); 
           customer_dash_board(customer_id,o_name);
        }


    }
    else if(t=="3")
    {
        string customer,c_password,name;
        cout<<"\nEnter your first and last name : ";
        cin.ignore();
        getline(cin,name);
        p1:
        cout<<"\nType or select your user name\t(eg.adnansiddique87@frisch.com)\nDo not type space\n";
        getline(cin>>ws,customer);
        cout<<"\nCheck your user name and press any key to continue ";
        if(customer.find("@frisch.com")==string::npos||customer.find(" ")!=string::npos)
        {
            cout<<"\nINVALID FORMAT ";
            goto p1;
        }
        if(customer=="@frisch.com")
        {
         customer=name+customer;
         cout<<"\nYour user name has been set as "<<customer;
        }
         if(check_username(customer,1))
        {
            cout<<"\nThe user name "<<customer<<" already exsists. Please select different";
            goto p1;
        }
        p:
        cout<<endl<<"Type your Password (must contain 6 to 8 digits symbols or letters):\nmust contain at least one symbol (!,@,#,$,%,^,&,*):\npassword must not contain any space:\n";
        getline(cin>>ws,c_password);
        cout<<"\nCheck your password and press any key to continue ";
        if (c_password.length()<6||check_symbol(c_password))
        {
            cout<<"\nInvalid Password Format.";
            goto p;
        }
        if(check_username(c_password,2))
        {
            cout<<endl<<"This password cannot be set . set another";
            goto p;
        }
        fstream file;
        file.open("users.txt",ios::app);
        file<<endl<<customer<<","<<c_password<<","<<name;
        file.close();
        string file_name=name+".txt";
        file.open(file_name,ios::out);
        file.close();
        goto mainmenu;
        

    }
    else if(t=="0")
    goto exit;
    else
    cout<<"\nInvalid input ";goto mainmenu;
    exit:
    return 0;
}
bool check_username(string id,int field)
{
    lines();
    string cus_names[size];
    flag(cus_names,"users",field);
    for(int i=0;i<size;i++)
    {
        if(cus_names[i]==id)
        return true;
    }
    return false;

}
bool check_symbol(string pass)
{
    string symbols="!@#$%^&*";
    for(int i=0;i<8;i++)
    {
        if(pass.find(symbols[i])!=string::npos)
        return false;
    }
    return true;
}
void set_discount()
{
     string dis;
    fstream file;
    file.open("discount_percent.txt",ios::in);
    getline(file,dis);
    file.close();
    discount=stoi(dis);    //this will store a string value inside float data type variable.
}
void read_data_admin(string name[],string pass[],int& idx)
{
      string line;
    fstream file;
    file.open("ADMIN.txt",ios::in);
    while(!file.eof())
    {
        getline(file,line);
        name[idx]=getfield(line,1);
        pass[idx]=getfield(line,2);
        idx++;
    }
}
void read_data_customer(string name[],string pass[],string customer_names[],int& idx)
{
      string line;
    fstream file;
    file.open("users.txt",ios::in);
    while(!file.eof())
    {
        getline(file,line);
        name[idx]=getfield(line,1);
        pass[idx]=getfield(line,2);
        customer_names[idx]=getfield(line,3);
        idx++;
    }
}

string getfield(string record,int field)
{
    int comma_count=1;
    string item;
    for(int i=0;i<record.length();i++)
    {
        if(record[i]==',')
        comma_count++;
        else if(comma_count==field)
        item=item+record[i];
    }
    return item;
}
bool verify(string user_name,string password,string name[],string pass[],int idx)
{
    int count=0;
    for(int j=0;j<idx;j++)
    {
        if(user_name==name[j]&&password==pass[j])
        {
        count++;
        break;
        }
        
    }
    if(count==0)
    return false;
    else if(count==1)
    return true;
}
bool verify_customer(string user_name,string password,string name[],string pass[],int idx,string customer_names[],string& o_name)
{
    int count=0;
    for(int j=0;j<idx;j++)
    {
        if(user_name==name[j]&&password==pass[j])
        {
            o_name=customer_names[j];
        count++;
        break;
        }
        
    }
    if(count==0)
    return false;
    else if(count==1)
    return true;
}
void lines()
{
    size=0;
    string line;
    fstream file;
    file.open("users.txt",ios::in);
    while (!file.eof())
    {
        getline(file,line);
        size++;
    }
    file.close();
}
void admin_dash_board(string id)
{
    set_discount();
    string choice;
    int n=1;
    cout<<"\n\n Logged in as ADMIN "<<id;
    _sleep(2000);
    cout<<"\n\n\t\t\t\t\t\t\t\tWelcome Back To FRISCH";
    A_dash:
    cout<<"\n\t\t\tADMIN DASH BOARD\n";
    _sleep(1000);
    cout<<"select from the following: "<<"\n1.ADD FRUITS with prices per kg\n2.Show fruit categories with prices\n3.Erase previous categories and add new ones\n4.Review or Edit Discount percentage\n5.To update price of a category\n6.To delete a category\nANY other key for mainmenu\n";
    cin>>choice;
   if(choice=="1")
   {
    add_fruit();
    goto A_dash;
   }
   else if(choice=="2")
   {
    show_categories();
    goto A_dash;
   }
   else if(choice=="3")
   {
    string n;
    add_new_categories();
    more:
    add_fruit();

    cout<<"\n Want to add more categories?? press 1 to continue or any other key instead: ";
    cin>>n;
    if(n=="1")
    goto more;
    else
    goto A_dash;
   }
   else if(choice=="4")
   {
    set_discount();
    discount_per();

    goto A_dash;
   }
   else if(choice=="5"||choice=="6"){
   update("categories",choice);
   goto A_dash;
   }
   

}
void add_fruit()
{
    
        string fruit,flag;float price_per_kg;  
        cin.ignore();      
        cout<<"Enter name of new category: ";
        getline(cin,fruit);
        price:
        cout<<endl<<"Enter price per kilogram :";
        getline(cin,flag);
        try
        {
            price_per_kg=stoi(flag);
        }
        catch(const std::invalid_argument)
        {
            cout<<"\nplease enter valid price";
            goto price;
        }
        
        fstream file;
        file.open("categories.txt",ios::app);
        file<<endl<<fruit<<","<<price_per_kg;
        file.close();
        


}
void add_new_categories()
{
    string fruit,flag;int price_per_kg;  
        cin.ignore();      
        cout<<"Enter name of new category: ";
        getline(cin,fruit);
        price:
        cout<<endl<<"Enter price per kilogram :";
         getline(cin,flag);
        try
        {
            price_per_kg=stoi(flag);
        }
        catch(const std::invalid_argument)
        {
            cout<<"\nplease enter valid price";
            goto price;
        }
        fstream file;
        file.open("categories.txt",ios::out);
        file<<endl<<fruit<<","<<price_per_kg;
        file.close();

}
void show_categories()
{
     int j=0;
    string line;
    fstream file;
    file.open("categories.txt",ios::in);
    while (!file.eof())
    {
        getline(file,line);
        j++;
    }
    file.close();
    string fruit[j],price[j];
    int idx=0;
    read_fruit(fruit,price,idx);
    cout<<"\ncategories\t\t\tPrice per kg or per dozen or per box\n\n";
    for(int i=0;i<idx;i++)
    {
        cout<<left<<setw(10)<<fruit[i]<<"\t\t\t"<<price[i];
        cout<<endl;
    }
}
void read_fruit(string fruit[],string price[],int& idx)
{
      string line;
    fstream file;
    file.open("categories.txt",ios::in);
    while(!file.eof())
    {
        getline(file,line);
        fruit[idx]=getfield(line,1);
        price[idx]=getfield(line,2);
        idx++;
    }
}
void discount_per()
{
    string ch,flag;
    float n;
    cout<<endl<<"The current Discount percentage is "<<discount<<"%";
    cout<<"\npress 1 to change Discount percentage or any other key to exit: ";
    cin>>ch;
    if(ch=="1")
    {
        price:
        cout<<"Enter Discount percentage : ";
         getline(cin>>ws,flag);
        try
        {
            n=stoi(flag);
        }
        catch(const std::invalid_argument)
        {
            cout<<"\nPlease enter valid percentage\n";
            goto price;
        }
        fstream file;
        file.open("discount_percent.txt",ios::out);
        file<<n;
        file.close();
        cout<<"The Discount percentage is set to "<<n<<"%";
    }

}
void update(string file_name,string choice)
{
    int l=lines_categ();
    int t=0;
    int n=0,d;
    bool found=false;
    fstream file;
    fstream temp;
    file.open(file_name+".txt",ios::in);
    temp.open("temp.txt",ios::out);
    string name,fruit,line,n_price;
    float price;
    if(choice=="5")
    cout<<"\nEnter name of category to UPDATE: ";
    if(choice=="6")
    cout<<"\nEnter name of category to DELETE: ";

    getline(cin>>ws,name);
    while(!file.eof())
    {
        d=0;
        if(n>0&&t<l-1)
        temp<<endl;
        getline(file,line);
        t++;
        fruit=getfield(line,1);
        price=getfield_price(line,2);
        if(fruit==name&&choice=="5")
        {
            price:
            found=true;
            cout<<endl<<"current price is "<<price;
            cout<<"\nEnter New price :";
            getline(cin>>ws,n_price);
            try{
                price=stoi(n_price);
            }
            catch(const std::invalid_argument)
            {
                cout<<"\nPlease enter valid price";
                goto price;
            }
            cout<<"\nnew price of "<<fruit<<" is set to "<<price<<" Rs per Kg";
        }
        if(fruit==name&&choice=="6")
        {

            found=true;
            d=1;
            n=0;
        }
        else if(t==l&&d==0)
        {
            temp<<endl;
        }
        if(d==0)
        {
        temp<<fruit<<","<<price;
        n++;
        }
    }
    file.close();
    temp.close();
    remove((file_name+".txt").c_str());
    rename("temp.txt",(file_name+".txt").c_str());
    if(found==false)
    cout<<endl<<name<<" not Found";
}
int lines_categ()
{
    int l=0;
    string line;
    fstream file;
    file.open("categories.txt",ios::in);
    while (!file.eof())
    {
        getline(file,line);
        l++;
    }
    file.close();
    return l;
}

void customer_dash_board(string id,string o_name)
{
    system("cls");
    set_discount();
    string choice;
    int n=1;
    cout<<"\n\n Logged in as user  "<<id;
    _sleep(2000);
    cout<<"\n\n\t\t\t\t\t\t\t\tWelcome Back To FRISCH"<<endl<<"\t\t\t\t\t\t\t\t@"<<o_name;
    A_dash:
    cout<<"\n\t\t\tCustomer DASH BOARD\n";
    _sleep(1000);
    cout<<"select from the following: "<<"\n1.Show All Fruit Categories\n2.Buy fruits\n3.See your history\n0.mainmenu\n";
    cin>>choice;
   if(choice=="1")
   {
    show_categories();
    goto A_dash;
   }
   else if(choice=="2")
   {
    int n=0;
    n_of_categories(n,"categories");
    string cate[n];  //this array will store all the fruit categories.
    check_item(cate);
    cout<<"\n We are providing "<<n<<" different categories in fruits \n";
    show_categories();
    string select_fruit[n];float quantity[n];
    int items=0;
    select_items(select_fruit,quantity,n,items,cate);
    display_item:
    cout<<"\nitem="<<items;
    cout<<"\nDear "<<o_name<<" You have selected the following items with the following quantities ";

    for(int i=0;i<items;i++)
    {
        cout<<endl<<select_fruit[i]<<"\t\t\t"<<quantity[i];
    }
    char flag;
    cout<<endl<<"Want to add another item?\npress 1 to continue or any other key instead: ";
    cin>>flag;
    if(flag=='1')
    {
        select_more_items(select_fruit,quantity,n,items,cate);
        goto display_item;
    }
    float price[items];
    find_prices(select_fruit,price,items);

     fstream file;
    file.open(o_name+".txt",ios::app);
    file<<"\n\n\nA NEW TURN :-";
    file<<"\n\nSelected items\t\tQuantity ";
     float total_bill=0;
    for(int i=0;i<items;i++)
    {
        
        total_bill=total_bill+(quantity[i]*price[i]*1.0);
        file<<endl<<select_fruit[i]<<"\t\t\t\t"<<quantity[i]<<"\t\t\tRate="<<price[i];
    }
    file<<endl<<"Total bill= "<<total_bill<<" Rs";
    cout<<"\nYour estimated Bill is = "<<total_bill<<" Rs";
    total_bill=total_bill-(total_bill/100.0*discount);
    cout<<"\nTo days Discount percentage is "<<discount<<"%";
    file<<endl<<"Including Discount of "<<discount<<"%";
    file<<endl<<"Discounted Bill is "<<total_bill<<" Rs";
    file.close();
    _sleep(1500);
    cout<<"\n Dear "<<o_name<<" pay a total bill of "<<total_bill<<" Rs";
    char c;
    cout<<"\npress any key to continue: ";
    cin>>c;
    goto A_dash;
   }
   else if(choice=="3")
   {
    string line;
    fstream file;
    file.open(o_name+".txt",ios::in);
    while(!file.eof())
    {
        getline(file,line);
        cout<<line<<endl;
    }
    file.close();
    cout<<"\nPress any key to continue: ";
    cin.get();
    goto A_dash;
   }
   else if(choice=="0")
   {

   }
   else
   {
    cout<<"\nINVALID CHOICE";
    goto A_dash;
   }
   

}
void n_of_categories(int& n,string name)
{
    string line;
    name=name+".txt";
    fstream file;
    file.open(name,ios::in);
    while(!file.eof())
    {
        getline(file,line);
        n++;
    }
}
void select_items(string select_fruit[],float quantity[],int n,int& items,string cate[])
{
    string m;
    string crash;
     for(int i=0;i<n;i++)
    {
        label0:
        char ch='a';
        cout<<"\nSelect a Fruit item: ";
        getline(cin>>ws,select_fruit[i]);
        for(int j=0;j<n;j++)
        {
            if(select_fruit[i]==cate[j])
            {
                ch='b';
                break;
            }
            
        }
        if(ch!='b')
        {
            cout<<"\n"<<select_fruit[i]<<" is not available or check your spelling \nSelect again";
            goto label0;

        }
        price:
        cout<<"\nEnter Qunatity : ";
        getline(cin>>ws,crash);
           try{
                quantity[i]=stoi(crash);
            }
            catch(const std::invalid_argument)
            {
                cout<<"\nPlease enter valid quantity";
                goto price;
            }
        items++;
        cout<<"\nWant to add an item?\nPress 1 to add item or any other key instead: ";
        cin>>m;
        if(m!="1")
        break;

    }

}
   void select_more_items(string select_fruit[],float quantity[],int n,int& items,string cate[])
   {
    show_categories();
    string m;
    string crash;
    for(items;items<n;items++)
    {
        again:
        int flag=0;
         cout<<"\nSelect a Fruit item: ";
        getline(cin>>ws,select_fruit[items]);
         for(int j=0;j<n;j++)
        {
            
            if(select_fruit[items]==cate[j])
            {
                flag++;
                break;
            }
        }
        if(flag==0)
        {
            cout<<"\n"<<select_fruit[items]<<" is not available or check your spelling \nSelect again";
            goto again;

        }
        price:
        cout<<"\nEnter Qunatity : ";
        getline(cin>>ws,crash);
           try{
                quantity[items]=stoi(crash);
            }
            catch(const std::invalid_argument)
            {
                cout<<"\nPlease enter valid price";
                goto price;
            }
        cout<<"\nWant to add an item?\nPress 1 to add item or any other key instead: ";
        getline(cin>>ws,m);
        if(m!="1")
        break;
    }
    if(m=="1")
    cout<<"\nNo more categories.";
    else if(m!="1")
    items++;
   }
 void find_prices(string select_fruit[],float price[],int items)
 {
    string line,fruit;
    fstream file;
    file.open("categories.txt",ios::in);
    while(!file.eof())
    {
        getline(file,line);
       fruit=getfield(line,1);
       for(int i=0;i<items;i++)
       {
        if(select_fruit[i]==fruit)
        {
            price[i]=getfield_price(line,2);
        }
       }
    }
 }
float getfield_price(string record,int field)
{
    int comma_count=1;
    string item;
    for(int i=0;i<record.length();i++)
    {
        if(record[i]==',')
        comma_count++;
        else if(comma_count==field)
        item=item+record[i];
    }
    float price=stoi(item);  //this will store  a string value containnig integer data into a float variable. 
    return price;
}
void check_item(string cate[])
{
    int n=0;
    string line;
    fstream file;
    file.open("categories.txt",ios::in);
    while(!file.eof())
    {
        getline(file,line);
        cate[n]=getfield(line,1);
        n++;
    }
}
void flag(string cate[],string id,int field)
{
    int n=0;
    string line;
    fstream file;
    file.open(id+".txt",ios::in);
    cin.ignore();
    while(!file.eof())
    {
        getline(file,line);
        cate[n]=getfield(line,field);
        n++;
    }
}