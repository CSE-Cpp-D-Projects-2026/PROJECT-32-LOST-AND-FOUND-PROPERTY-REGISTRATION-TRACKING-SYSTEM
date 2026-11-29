#include <iostream>
#include <string>
#include <cstring>
using namespace std;

class Loc {
public:
    int id;
    string nm, tp;

    void get() {
        cout << "Loc ID: ";
        cin >> id;
        cin.ignore();
        cout << "Name: ";
        getline(cin, nm);
        cout << "Type (Building/Hall/Desk): ";
        getline(cin, tp);
    }

    void show() {
        cout << id << " | " << nm << " | " << tp << "\n";
    }
};

Loc locs[50];
int lc = 0;

int findLoc(int id) {
    for (int i = 0; i < lc; i++) {
        if (locs[i].id == id) {
            return i;
        }
    }
    return -1;
}

void addLoc() {
    if (lc >= 50) {
        cout << "Location limit reached.\n";
        return;
    }

    Loc x;
    x.get();

    if (x.id <= 0 || findLoc(x.id) != -1) {
        cout << "Invalid or duplicate ID.\n";
        return;
    }

    if (x.nm == "" || x.tp == "") {
        cout << "Empty field not allowed.\n";
        return;
    }

    locs[lc] = x;
    lc++;
    cout << "Location added.\n";
}

void viewLocs() {
    if (lc == 0) {
        cout << "No locations.\n";
        return;
    }
    for (int i = 0; i < lc; i++) {
        locs[i].show();
    }
}
class Usr {
public:
    int id;
    string nm, ph, ref;

    void get() {
        cout << "User ID: ";
        cin >> id;
        cin.ignore();
        cout << "Name: ";
        getline(cin, nm);
        cout << "Phone: ";
        getline(cin, ph);
        cout << "Report Ref: ";
        getline(cin, ref);
    }

    void show() {
        cout << id << " | " << nm << " | " << ph << " | Ref:" << ref << "\n";
    }
};

Usr usrs[100];
int uc = 0;

int findUsr(int id) {
    for (int i = 0; i < uc; i++) {
        if (usrs[i].id == id) return i;
    }
    return -1;
}

void addUsr() {
    if (uc >= 100) {
        cout << "User limit reached.\n";
        return;
    }
    Usr x;
    x.get();
    if (x.id <= 0 || findUsr(x.id) != -1) {
        cout << "Invalid or duplicate ID.\n";
        return;
    }
    if (x.nm == "" || x.ph == "" || x.ref == "") {
        cout << "Empty field not allowed.\n";
        return;
    }
    usrs[uc] = x;
    uc++;
    cout << "User added.\n";
}

void viewUsrs() {
    if (uc == 0) {
        cout << "No users.\n";
        return;
    }
    for (int i = 0; i < uc; i++) {
        usrs[i].show();
    }
}
class Itm {
public:
    int id, lid, uid;
    char cat[30], dsc[60], ft[60], dt[15], tp[10], st[25];

    void get() {
        cout << "Item ID: ";
        cin >> id;
        cout << "Location ID: ";
        cin >> lid;
        cout << "User ID: ";
        cin >> uid;
        cin.ignore();
        cout << "Type (Lost/Found): ";
        cin.getline(tp, 10);
        cout << "Category: ";
        cin.getline(cat, 30);
        cout << "Description: ";
        cin.getline(dsc, 60);
        cout << "Features: ";
        cin.getline(ft, 60);
        cout << "Date (YYYY-MM-DD): ";
        cin.getline(dt, 15);
        strcpy(st, "Open");
    }

    void show() {
        cout << id << " | " << tp << " | " << cat << " | " << dsc << " | " << ft
             << " | " << dt << " | LocID:" << lid << " | UsrID:" << uid << " | " << st << "\n";
    }
};

Itm itms[200];
int ic = 0;

int findItm(int id) {
    for (int i = 0; i < ic; i++) {
        if (itms[i].id == id) return i;
    }
    return -1;
}

void addItm() {
    if (ic >= 200) {
        cout << "Item limit reached.\n";
        return;
    }
    Itm x;
    x.get();
    if (x.id <= 0 || findItm(x.id) != -1) {
        cout << "Invalid or duplicate Item ID.\n";
        return;
    }
    if (findLoc(x.lid) == -1) {
        cout << "Location ID not found.\n";
        return;
    }
    if (findUsr(x.uid) == -1) {
        cout << "User ID not found.\n";
        return;
    }
    if (strcmp(x.tp, "Lost") != 0 && strcmp(x.tp, "Found") != 0) {
        cout << "Type must be Lost or Found.\n";
        return;
    }
    if (strlen(x.cat) == 0 || strlen(x.dsc) == 0) {
        cout << "Category and description required.\n";
        return;
    }
    itms[ic] = x;
    ic++;
    cout << "Item registered.\n";
}

void viewItms() {
    if (ic == 0) {
        cout << "No items.\n";
        return;
    }
    for (int i = 0; i < ic; i++) {
        itms[i].show();
    }
}

void updStat() {
    int id, opt;
    cout << "Item ID: ";
    cin >> id;
    int idx = findItm(id);
    if (idx == -1) {
        cout << "Item not found.\n";
        return;
    }
    if (strcmp(itms[idx].st, "Returned") == 0) {
        cout << "Already returned.\n";
        return;
    }
    cout << "1.Open 2.Potential Match 3.Under Verification 4.Unclaimed\nChoice: ";
    cin >> opt;
    switch (opt) {
        case 1: strcpy(itms[idx].st, "Open"); break;
        case 2: strcpy(itms[idx].st, "Potential Match"); break;
        case 3: strcpy(itms[idx].st, "Under Verification"); break;
        case 4: strcpy(itms[idx].st, "Unclaimed"); break;
        default: cout << "Invalid status.\n"; return;
    }
    cout << "Status updated.\n";
}
int main() {
    int ch;
    do {
        cout << "\n--- LOST & FOUND SYSTEM ---\n";
        cout << "1. Add Location\n2. View Locations\n";
        cout<<"3. Add User\n4. View Users\n"
        cout << "5. Register Item\n6. View Items\n7. Update Item Status\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                addLoc();
                break;
            case 2:
                viewLocs();
                break;
            case 3: 
                addUsr(); 
                break;    
            case 4: 
                viewUsrs(); 
                break;    
            case 5: 
                addItm(); 
                break;
            case 6: 
                viewItms(); 
                break;
            case 7: 
                updStat(); 
                break;    
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Wrong option.\n";
        }
    } while (ch != 0);

    return 0;
}
