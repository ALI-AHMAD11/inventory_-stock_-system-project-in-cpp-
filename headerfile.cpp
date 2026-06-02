// inventory_system.cpp
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <fstream>
#include <ctime>
#include <utility>
#include <cctype>
#include "headerfile.h"


using namespace std;

// helpers 
void pause()
{

cout<<CYAN<<endl<<"Press Enter to continue....."<<RESET;


cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

cin.get();
}
//recursion

int recursion(int n)
{


    if(n<=0)
    {
    return 0;

}


return 1+recursion(n-1);

}

// pointers

void clrstk(int *arr,int size)
{

    for(int i=0;i<size;i++)

    { 
    *(arr+i)=0;
}

}

// file handling

void savefile()

{

    ofstream out(datafile);

    if(!out)

    {
            cout<<RED<<"ERROr: could not open file to save"<<endl<<RESET;
    return;
}

  
out<<itmcount<<endl;

  for(int i=0;i<itmcount;i++)
{
   
    // to look attraxtive

    out<<itmname[i]<<","<<itmqty[i]<<","<<fixed<<setprecision(2)<<itmprice[i]<<endl;

}

out.close();

cout<<GREEN<<"Saved to "<<datafile<<" successfully."<<endl<<RESET;

}


void load()

{
        ifstream in(datafile);
    
        if(!in){
            cout<<YELLOW<<"No existing data file found. Starting with empty inventory."<<endl<<RESET;
         return;
    }
    
    int count=0;
    
        string line;
    
     if(!getline(in,line))
        return;
   try{
        count=stoi(line);
  
    }
  
    catch(...) {
  
        cout<<RED<<"Data file corrupted or invalid header."<<endl<<RESET;
  
        in.close();
  
        return;
  
    }
  
      itmcount=0;
    
    
          for(int i=0;i<count && getline(in,line);i++)
    {
    
        string name;
    
            int qty =0;
     
            double price =0.0;
     
           size_t p1=line.find(',');
    
       size_t p2=string::npos;

           if(p1!=string::npos) 
   
           {
   
            p2 = line.find(',', p1 + 1);
      }
   
   
      if(p1==string::npos||p2==string::npos) 
   
      {   
   
        continue;
    }
   
    name=line.substr(0, p1);
   
   
     try{
    
        qty=stoi(line.substr(p1+1,p2-p1-1));
    
            price=stod(line.substr(p2+1));
        }
        
        catch(...) 
        {
            continue;
        }

        if(itmcount<maxitm) 
        {
            itmname[itmcount]=name;

                itmqty[itmcount]=qty;
            itmprice[itmcount]=price;
                
            itmcount++;
        }
     }
   
     in.close();
   
     cout<<GREEN<<"Loaded "<<itmcount<<" items from '"<<datafile<<"'.\n"<<RESET;
}
// features
// to find by name
int findindex(const string &name)
{
    for(int i=0;i<itmcount;i++)
    {
   
        if(itmname[i]==name)
         return i;
    }
            return -1;
}
//search by partial name
vector<int> partialsearchbyname(const string &part)
{
    vector<int>res;

         string lowerPart=part;

    transform(lowerPart.begin(),lowerPart.end(),lowerPart.begin(),::tolower);

    for (int i=0;i<itmcount;i++)
    {
        string lowerName=itmname[i];

                transform(lowerName.begin(),lowerName.end(),lowerName.begin(),::tolower);
        if(lowerName.find(lowerPart)!=string::npos)res.push_back(i);
    }
                return res;
}


void additm() {

    //CHECK if inventory is already full 

    if (itmcount >= maxitm) {

        cout << RED << "Inventory is full. \n" << RESET;

        return;

    }
//clear input  buffer before taking new line input

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

                 cout << "Enter item name: ";

        string name  ;

    //to read full line 

     getline(cin, name);

     //check condition for empty item

    if (name.empty()) {

              cout << RED << "Name cant change.\n" << RESET;
        
        return;
    }
     //take the integer inputs

         cout << "Enter quantity: ";

    int qty;
    
    if (!(cin >> qty))

     { cin.clear(); 

                cin.ignore(numeric_limits<streamsize> :: max(), '\n');

         cout<<  RED<<"INVALID QUANTITY .\n"<<  RESET; return; }


         //take price input 


    cout << "Enter price: ";
    
        double price; if (!(cin >> price))

    { cin.clear();

             cin.ignore(numeric_limits<streamsize>::max() , '\n');

         cout<< RED<<"Invalid PRice.\n" <<RESET;
            return;
         }

    // items with same name

    int idx =   findindex(name);


    if (idx != -1)  {

        //ask to update

        cout << YELLOW << "item already exist ID: " << idx << "). Do you want to (1) increase qty (2) cancel? ! Enter 1 or 2: " << RESET;

            int opt; cin >> opt;

        if (opt == 1) {

            //increase existing quantitiyand uodated price 

            itmqty[idx] += qty;

                    itmprice[idx] = price; // update price latest one 

            cout << GREEN << "Update existing items\n" << RESET;

             return;

        } else {

                cout << YELLOW << "ADD CANCELLED.\n" << RESET;

            return;
        }
    }



    itmname[itmcount] =  name;

            itmqty[itmcount] =  qty;

    
            
itmprice[itmcount] = price;

        itmcount++; //increment total number of items 


    cout << GREEN << "Item added successfully.\n" << RESET;
}

//to delete item


void dltitm() {
    

    cin.ignore(numeric_limits<streamsize>::max(), '\n');



    cout <<" Enter item name to delete : ";

            string name; getline(cin, name);

        int idx = findindex(name);

    //if not found will show error 
     
    if (idx == -1) { 

        cout << RED << "Error: not found .\n" << RESET;

        
return;

    }

    // shift left to remove

    for (int i = idx; i < itmcount - 1; ++i) {

            itmname[i] = itmname[i+1];

        itmqty[i] = itmqty[i+1];


itmprice[i] = itmprice[i+1];

    }

    itmcount--;

    cout << GREEN << "items deleted successfully.\n" << RESET;
}

//update things

void updateitm() {

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter name to update : ";


        string name; getline(cin, name);

int idx = findindex(name);

    if (idx == -1) {

            cout << RED << "Error1 not found!  \n" << RESET;

 return;

    }

        cout << CYAN << "Updating item '" << itmname[idx] << "' (ID " << idx << ")\n" << RESET;

    



    cout << "Enter the new name: ";

string newName; getline(cin, newName);
    
         if (!newName.empty()) itmname[idx] = newName;


    //update quantity

    cout << "Enter new qty(-1 to keep): ";

    int q; 

if (!(cin >> q))

     { cin.clear();

             cin.ignore(numeric_limits<streamsize>::max(), '\n');

 cout<<RED<<"Invalid input .\n"<<RESET; 
 
    return;
         }

    if (q >= 0) 
    
        itmqty[idx] = q;


    //uppdate prices 

    cout << "Enter new price(-1 to keep): ";

        double p; 
    if (!(cin >> p))
    
    {
            cin.clear();

 cin.ignore(numeric_limits<streamsize>::max(), '\n'
        );


          cout<<RED<<"Invalid input .\n"<<RESET;
          
            return;
         }

    if (p >= 0) 

    itmprice[idx] = p;

    cout << GREEN << "Item update.\n" << RESET;

}

 //function to reduce stock quantity of an item 

void redstk() {

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
cout << "Enter name of itm to reduce: ";

    string name;
         getline(cin, name);

    int idx = findindex(name);

    if (idx == -1) {


            cout << RED << "error not found : \n" << RESET;

        return;
    }
        cout << "Amount to reduce : ";

    int amt;

     if (!(cin >> amt))

      { 
            cin.clear();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
         
             cout<<RED<<"Invalid number.\n"<<RESET; 

         return; }

    if (amt <= 0)

     { cout << YELLOW << "No change.\n" << RESET;

         return;
     }

     // check availibility

    if (amt > itmqty[idx]) {

cout << RED << "Error not enough stock.\n" << RESET;
return;

    }

    //reduce  quantity
 itmqty[idx] -= amt;

        cout << GREEN << "Updated.\n" << RESET;

}


//display inventory


void disinvent(bool sorted = false) {

    if (itmcount == 0) {

             cout << YELLOW << "Inventory is empty.\n" << RESET;

 return;
    }

    //origina;


    vector<int> indices(itmcount);

    for (int i = 0; i < itmcount; ++i)
     indices[i] = i;

    //sorted alphabetically


    if (sorted) {

        sort(indices.begin(), indices.end(), [](int a, int b) 

        {
            string A = itmname[a], B = itmname[b];

                 transform(A.begin(), A.end(), A.begin(), ::tolower);

    transform(B.begin(), B.end(), B.begin(), ::tolower);

            return A < B;
        }
    );

    } else {

        for (int i = 0; i < itmcount; ++i)
             indices[i] = i;

    }

     // Print formatted table


    cout << "\n" << MAG << "===== Inventory (" << itmcount << " items) =====\n" << RESET;

cout << left << setw(5) << "ID" << setw(30) << "Name" << setw(10) << "Qty" << setw(10) << "Price\n";

            cout << string(60, '-') << "\n";

    // Display all items based on index order

    for (int k = 0; k < (int)indices.size(); ++k) {

 int i = indices[k];

             cout << setw(5) << i << setw(30) << itmname[i] << setw(10) << itmqty[i] << setw(10) << fixed << setprecision(2) << itmprice[i] << "\n";
    }
    cout << string(60, '-') << "\n";
}


//low stock

void lowstk() {

cout << "Show itms below QTY THRESHOLD: ";

        int thr; 

    if (!(cin >> thr))

     { 
                cin.clear();

         cin.ignore(numeric_limits<streamsize>::max(), '\n');

         
            cout<<RED<<"INVALID.\n"<<RESET;
          
          return;
         }

    bool any = false;

    cout << YELLOW << "\n--- Low stock (Qty < " << thr << ") ---\n" << RESET;

    //itms on alert
    for (int i = 0; i < itmcount; ++i) {

        if (itmqty[i] < thr) {

                cout << i << ". " << itmname[i] << "  Qty: " << itmqty[i] << "  Price: " << itmprice[i] << "\n";
            any = true;
        }
    }
    
    if (!any)
     cout << GREEN << "No itm is under threshold .\n" << RESET;
}

void partialsearch()
{
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    cout<<"Enter part of name to search: ";
    string part;
    getline(cin,part);
    auto res = partialsearchbyname(part);
    if(res.empty())
{
    cout<<RED<<"NO matching items found.\n"<<RESET;
    return;
}
cout<<CYAN<<"Matches: \n"<<RESET;
for( int idx : res)
{
    cout<<idx<<". "<<itmname[idx]<<" QTY: "<<itmqty[idx]<<" Price: "<<itmprice[idx]<<"\n";

}
}

void exptrpt()
{
    ofstream out{reportfile};
    if(!out)
    {
        cout<<RED<<"Cannot open report file.\n"<<RESET;
        return;
    }
    out<<left<<setw(5)<<"ID"<<setw(30)<<"Name:"<<setw(10)<<"Qty:"<<setw(10)<<endl;
    out<< string(60, '-')<<endl;
    for(int i = 0; i< itmcount ; ++i)
    {
        out<<setw(5)<< i <<setw(30)<<itmname[i]<<setw(10)<<itmqty[i]<<setw(10)<<fixed<<setprecision(2)<<itmprice[i]<<endl;

    }
    out.close();
    cout<<GREEN<<"Report exported to "<<reportfile<<endl<<RESET;


}
// billing system

int cartCount = 0;
string cartNames[maxitm];
int cartQty[maxitm];
double cartPrice[maxitm];
void clearCart()
{
    cartCount = 0;
}
void addcart()
{
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    cout<<"Enter item name or ID to add to cart: ";
    string input;
    getline(cin,input);
    int idx = -1;
    // if input is numeric treat as id
    bool numeric = true;
    for(char c : input )
    if(!isdigit(c))
    {
        numeric = false;
        break;
    }
    if(numeric && !input.empty())
    {
        idx = stoi(input);
        if(idx< 0 || idx>= itmcount)
        {
            cout<<RED<<"Invalid ID."<<endl<<RESET;
            return;

        }
    }
        else {
            idx = findindex(input);
            if(idx == -1)
            {
                //try partial matches
            auto res = partialsearchbyname(input);
            if(res.size() == 1 )
            idx = res[0];
            else if(res.size() > 1)
            {
                cout<<YELLOW<<"Multiple matches: "<<endl<<RESET;
                for(int r: res )
                cout<<r<<". "<<itmname[r]<<" QTY: "<<itmqty[r]<<endl;
                cout<<"Enter ID of desired item: ";
                int choose;
                if(!(cin>> choose ))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(),'\n');
                    cout<<RED<<"Invalid.\n"<<RESET;
                    return;
                }
                idx = choose;
                if(idx < 0 || idx>= itmcount )
                {
                    cout<<RED<<"Invalid ID chosen.\n"<<RESET;
                    return;
                }
            }
                else
                {
                    cout<<RED<<"item not found.\n"<<RESET;
                    return;
                }


            
            }
        }
        cout<<"Enter quantity to add to cart: ";
        int q;
        if(!(cin>>q))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout<<RED<<"Invalid qty.\n"<<RESET;
            return;
        }
        if(  q <= 0)
        {
            cout<<YELLOW<<"No items added.\n"<<RESET;
            return;
        }
        if(q>itmqty[idx])
        {
            cout<<RED<<"Not enough stock.\n"<<RESET;
            return;
        }
        // add to cart
        for (int i = 0 ; i< cartCount ; ++i)
        {
            if(cartNames[i]== itmname[idx] )
            {
                cartQty[i] +=q;
                cout<<GREEN<<"added to existing cart items.\n"<<RESET;
                return;

            }

        }
        //new cart items
        cartNames[cartCount] = itmname[idx];
        cartQty[cartCount] = q;
        cartPrice[cartCount] = itmprice[idx];
        cartCount++;
        cout<<GREEN<<"added to cart.\n"<<RESET;

    }
    void chkout()
    {
        if(cartCount == 0)
        {
            cout<<YELLOW<<"Cart Empty.\n"<<RESET;
            return;
        }
        double total = 0;
        cout<<MAG<<"\n    Bill    \n"<<RESET;
        cout<<left<<setw(30)<<"Item"<<setw(8)<<"Qty:"<<setw(10)<<"Units: "<<setw(10)<<"total"<<endl;
        cout<<string(60, '-')<<endl;
        for(int i = 0; i<cartCount; ++i)
        {
            double line = cartQty[i]*cartPrice[i];
            cout<<left<<setw(30)<<cartNames[i]<<cartQty[i]<<setw(10)<<fixed<<setprecision(2)<<cartPrice[i]<<setw(10)<<line<<endl;
            total += line;

            //reduce stock in inventory
            int idx = findindex(cartNames[i]);
            if (idx != -1)
            {
                itmqty[idx] -= cartQty[i];
            }
            
        }
        cout<<string(60, '-')<<endl;
        cout<<GREEN<<"Total: "<<total<<RESET<<endl;

        //save bill
        ofstream sales(salesfile, ios::app);
        if (sales)
        {
            time_t now = time(nullptr);
            sales<<"    Sale at "<<ctime(&now);
            for(int i = 0 ; i< cartCount ; ++i)
            {
                sales << cartNames[i]<<","<<cartQty[i]<<","<<fixed<<setprecision(2)<<cartPrice[i]<<endl;
                
            }
            sales << "Total: "<<fixed<<setprecision(2)<<total<<endl;
            sales.close();
            cout<<GREEN<<"sale recorded to "<<salesfile<<endl<<RESET;


        }
        clearCart();
        
    }
    // sorting

    void sortitmalphabetic()
    {
        for(int i = 0 ; i < itmcount - 1 ; ++i)
        {
            int minIdx = i;
            for(int j = i+1 ; j < itmcount; ++j)
            {
                string a = itmname[j], b = itmname[minIdx];
                transform(a.begin(), a.end(),a.begin(), ::tolower);
                transform(b.begin(), b.end(),b.begin(), ::tolower);
                if (a<b)
                {
                   minIdx = j;
                }
                
            }
            if (minIdx != i)
            {
                swap(itmname[i], itmname[minIdx]);
                swap(itmqty[i], itmqty[minIdx]);
                swap(itmprice[i], itmprice[minIdx]);
            }
            
        }
        cout<<RED<<"Items sorted alphabetically."<<endl<<RESET;


    }

    //Password
    bool passcode()
    {
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        int tries = 5;
        while (tries-- >0)
        {
            cout<<"Enter admin password: ";
            string pass;
            getline(cin,pass);
            if (pass == pass)
            {
                cout<<GREEN<<"Access Granted."<<endl<<RESET;
                 return true;

            }
            else
            {
                cout<<RED<<"Wrong Password. "<<tries<<" tries left.\n"<<RESET;

            }
            
        }
        
        return false;
    }
