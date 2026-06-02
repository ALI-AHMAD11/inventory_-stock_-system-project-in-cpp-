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

int itmcount = 0;
string itmname[maxitm];
int itmqty[maxitm];
double itmprice[maxitm];


int main()
{
    //load existing data

    load();
    cout<<GREEN<<"Welcome to Inventory System!"<<RESET;
    if(!passcode())
    {
        cout<<RED<<"Authentication Failed. Exiting."<<endl<<RESET;
        return 0;
    }

    int choice = 0;
while (true)
{
    //menu
cout<<"\n"<<CYAN<<"     INVENTORY MANAGEMENT SYSTEM     \n"<<RESET;
cout<<"1 - Add Items\n";
cout<<"2 - Delete Item\n";
cout<<"3 - Update Item\n";
cout<<"4 - reduce Stock\n";
cout<<"5 - Search (exact)\n";
cout<<"6 - Partial Search\n";
cout<<"7 - Display Inventory(Unsorted)\n";
cout<<"8 - Display Inventory(sorted )\n";
cout<<"9 - Low Stock Alert\n";
cout<<"10 - Clear All Stock\n";
cout<<"11 - Export Report\n";
cout<<"12 - Load from file \n";
cout<<"13 - Save to file \n";
cout<<"14 - Billing: Add to cart\n";
cout<<"15 - Billing: Checkout (generate bill)\n";
cout<<"16 - Show recursion demo\n";
cout<<"17 - Exit (save & quit)\n";
cout<<CYAN<<"---------------------------------------------"<<RESET<<endl;
cout<<"Enter Your Choice: "<<endl;
if (!(cin>>choice))
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout<<RED<<"Invalid input. Try again.\n"<<RESET;
    continue;
}
switch (choice)
{

    case 1:
   { additm();
    break;
   }
   case 2:
   {
    dltitm();
    break;
   }
   case 3:
   {
   updateitm();
   break;
   }
   case 4:
   {
    redstk();
    break;
   }
   case 5:
   {
    cin.ignore(numeric_limits<streamsize>:: max(), '\n');
    cout<<"Enter exact name to search: ";
    string name;
    getline(cin, name);
    int idx = findindex(name);
    if (idx == -1)
    {
        cout<<RED<<"Not found.\n"<<RESET;
    }
    else
    cout<<GREEN<<"Found: "<<idx<<". "<<itmname[idx]<<" Qty: "<< itmqty[idx]<<" Price: "<<itmprice[idx]<<endl<<RESET;
    break;
    
   }
   case 6:
   {
    partialsearch();
    break;
   }
   case 7:
   {
    disinvent(false);
    break;
   }
   case 8:
   {
    //sorted 
    disinvent(true);
    break;
   }
   case 9:
   {
    lowstk();
    break;
   }
   case 10:
   {
    clrstk(itmqty, itmcount);
    cout<<GREEN<<"All stocks set to 0."<<endl<<RESET;
    break;
   }
   case 11:
   {
    exptrpt();
    break;
   }
   case 12:
   {
    load();
    break;

    
   }
   case 13:
   {
    savefile();
    break;

   }
   case 14:
   {
    addcart();
    break;
   }
   case 15:
   {
    chkout();
    break;
   }
   case 16:
   {
    cout<<"Recusrion demo = "<<recursion(5)<<endl;
    break;
   }
   case 17:
   {//ask to save
    cout<<"Save before Exit? (y/n)";
    char ch;
    cin>>ch;
    if (ch == 'y' || ch == 'Y')
    {
        savefile();
    }
    cout<<GREEN<<"Bye!\n"<<RESET;
    return 0;

    default:
    cout<<RED<<"Invalid choice.\n"<<RESET;
    break;
   }
}
//small pause between operations
cout<<"\n";
pause();

}
return 0;


}