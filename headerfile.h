#ifndef HEADERFILE_H
#define HEADERFILE_H

#include <vector>
#include <string>

// both could use it

const int maxitm = 200;

    const std::string datafile = "inventory.txt";

    const std::string reportfile = "report.txt";
const std::string salesfile = "sales.txt";

const std::string pass = "admin123";

//COLORS

const std::string RESET  = "\033[0m";

    const std::string RED    = "\033[31m";

    const std::string GREEN  = "\033[32m";

const std::string YELLOW = "\033[33m";

const std::string CYAN   = "\033[36m";

const std::string MAG    = "\033[35m";

// extern variables

extern int itmcount;

    extern std::string itmname[maxitm];

extern int itmqty[maxitm];

extern double itmprice[maxitm];

void pause();

    int recursion(int n);

    void clrstk(int *arr, int size);

    void savefile();
void load();

int findindex(const std::string &name);

std::vector<int> partialsearchbyname(const std::string &part);
    void additm();
        void dltitm();
    void updateitm();

    void redstk();
  
    void disinvent(bool);

        void lowstk();
void partialsearch();

    void exptrpt();

void addcart();
        void chkout();
    
    void sortitmalphabetic();
 bool passcode();

    #endif