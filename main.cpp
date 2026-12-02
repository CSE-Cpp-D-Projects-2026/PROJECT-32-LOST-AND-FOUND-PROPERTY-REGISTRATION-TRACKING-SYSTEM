#include <iostream>
#include <fstream>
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

class Clm {
public:
    int id, iid, uid;
    string chk, dec, hd, rem;

    void get() {
        cout << "Claim ID: ";
        cin >> id;
        cout << "Found Item ID: ";
        cin >> iid;
        cout << "Claimant User ID: ";
        cin >> uid;
        cin.ignore();
        cout << "Checklist (ID/Proof Checked): ";
        getline(cin, chk);
        cout << "Decision (Approved/Rejected): ";
        getline(cin, dec);
        cout << "Handover Date (YYYY-MM-DD): ";
        getline(cin, hd);
        cout << "Verification Remarks: ";
        getline(cin, rem);
    }

    void show() {
        cout << id << " | Item:" << iid << " | Usr:" << uid << " | Check:" << chk
             << " | " << dec << " | Date:" << hd << " | " << rem << "\n";
    }
};

Loc locs[50];
Usr usrs[100];
Itm itms[200];
Clm clms[100];
int lc = 0, uc = 0, ic = 0, cc = 0;

int findLoc(int id) {
    for (int i = 0; i < lc; i++) {
        if (locs[i].id == id) return i;
    }
    return -1;
}

int findUsr(int id) {
    for (int i = 0; i < uc; i++) {
        if (usrs[i].id == id) return i;
    }
    return -1;
}

int findItm(int id) {
    for (int i = 0; i < ic; i++) {
        if (itms[i].id == id) return i;
    }
    return -1;
}

int findClm(int id) {
    for (int i = 0; i < cc; i++) {
        if (clms[i].id == id) return i;
    }
    return -1;
}

void saveAll() {
    ofstream f1("locs.txt");
    if (f1) {
        f1 << lc << "\n";
        for (int i = 0; i < lc; i++) {
            f1 << locs[i].id << "\n" << locs[i].nm << "\n" << locs[i].tp << "\n";
        }
        f1.close();
    }

    ofstream f2("users.txt");
    if (f2) {
        f2 << uc << "\n";
        for (int i = 0; i < uc; i++) {
            f2 << usrs[i].id << "\n" << usrs[i].nm << "\n" << usrs[i].ph << "\n" << usrs[i].ref << "\n";
        }
        f2.close();
    }

    ofstream f3("claims.txt");
    if (f3) {
        f3 << cc << "\n";
        for (int i = 0; i < cc; i++) {
            f3 << clms[i].id << "\n" << clms[i].iid << "\n" << clms[i].uid << "\n"
               << clms[i].chk << "\n" << clms[i].dec << "\n" << clms[i].hd << "\n" << clms[i].rem << "\n";
        }
        f3.close();
    }

    ofstream bf("items.dat", ios::binary);
    if (bf) {
        bf.write((char*)&ic, sizeof(ic));
        for (int i = 0; i < ic; i++) {
            bf.write((char*)&itms[i], sizeof(Itm));
        }
        bf.close();
    }
}

void loadAll() {
    ifstream f1("locs.txt");
    if (f1) {
        f1 >> lc;
        f1.ignore();
        for (int i = 0; i < lc; i++) {
            f1 >> locs[i].id;
            f1.ignore();
            getline(f1, locs[i].nm);
            getline(f1, locs[i].tp);
        }
        f1.close();
    }

    ifstream f2("users.txt");
    if (f2) {
        f2 >> uc;
        f2.ignore();
        for (int i = 0; i < uc; i++) {
            f2 >> usrs[i].id;
            f2.ignore();
            getline(f2, usrs[i].nm);
            getline(f2, usrs[i].ph);
            getline(f2, usrs[i].ref);
        }
        f2.close();
    }

    ifstream f3("claims.txt");
    if (f3) {
        f3 >> cc;
        f3.ignore();
        for (int i = 0; i < cc; i++) {
            f3 >> clms[i].id >> clms[i].iid >> clms[i].uid;
            f3.ignore();
            getline(f3, clms[i].chk);
            getline(f3, clms[i].dec);
            getline(f3, clms[i].hd);
            getline(f3, clms[i].rem);
        }
        f3.close();
    }

    ifstream bf("items.dat", ios::binary);
    if (bf) {
        bf.read((char*)&ic, sizeof(ic));
        for (int i = 0; i < ic; i++) {
            bf.read((char*)&itms[i], sizeof(Itm));
        }
        bf.close();
    }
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
    saveAll();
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
    saveAll();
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
    saveAll();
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
    saveAll();
    cout << "Status updated.\n";
}

void srchItm() {
    int op, lid, f = 0;
    string k, d1, d2;
    cout << "Search by: 1.Category 2.LocationID 3.Keyword 4.DateRange\nChoice: ";
    cin >> op;
    cin.ignore();
    switch (op) {
        case 1:
            cout << "Category: ";
            getline(cin, k);
            for (int i = 0; i < ic; i++) {
                if (string(itms[i].cat) == k) {
                    itms[i].show();
                    f = 1;
                }
            }
            break;
        case 2:
            cout << "Location ID: ";
            cin >> lid;
            for (int i = 0; i < ic; i++) {
                if (itms[i].lid == lid) {
                    itms[i].show();
                    f = 1;
                }
            }
            break;
        case 3:
            cout << "Keyword: ";
            getline(cin, k);
            for (int i = 0; i < ic; i++) {
                if (string(itms[i].dsc).find(k) != string::npos || string(itms[i].ft).find(k) != string::npos) {
                    itms[i].show();
                    f = 1;
                }
            }
            break;
        case 4:
            cout << "From (YYYY-MM-DD): ";
            getline(cin, d1);
            cout << "To (YYYY-MM-DD): ";
            getline(cin, d2);
            for (int i = 0; i < ic; i++) {
                if (string(itms[i].dt) >= d1 && string(itms[i].dt) <= d2) {
                    itms[i].show();
                    f = 1;
                }
            }
            break;
        default:
            cout << "Invalid search option.\n";
            return;
    }
    if (f == 0) cout << "No matching records.\n";
}

void findMatch() {
    int f = 0;
    for (int i = 0; i < ic; i++) {
        if (strcmp(itms[i].tp, "Lost") != 0 || strcmp(itms[i].st, "Returned") == 0) continue;
        for (int j = 0; j < ic; j++) {
            if (strcmp(itms[j].tp, "Found") != 0 || strcmp(itms[j].st, "Returned") == 0) continue;
            if (strcmp(itms[i].cat, itms[j].cat) == 0) {
                cout << "Match -> Lost #" << itms[i].id << " (" << itms[i].dsc << ") <-> Found #"
                     << itms[j].id << " (" << itms[j].dsc << ")\n";
                if (strcmp(itms[i].st, "Open") == 0) strcpy(itms[i].st, "Potential Match");
                if (strcmp(itms[j].st, "Open") == 0) strcpy(itms[j].st, "Potential Match");
                f = 1;
            }
        }
    }
    if (f == 1) saveAll();
    else cout << "No potential matches found.\n";
}

void addClm() {
    if (cc >= 100) {
        cout << "Claim limit reached.\n";
        return;
    }
    Clm x;
    x.get();
    if (x.id <= 0 || findClm(x.id) != -1) {
        cout << "Invalid or duplicate Claim ID.\n";
        return;
    }
    int idx = findItm(x.iid);
    if (idx == -1) {
        cout << "Item not found.\n";
        return;
    }
    if (strcmp(itms[idx].st, "Returned") == 0) {
        cout << "Duplicate handover not allowed.\n";
        return;
    }
    if (findUsr(x.uid) == -1) {
        cout << "User not found.\n";
        return;
    }
    if (x.dec != "Approved" && x.dec != "Rejected") {
        cout << "Invalid decision.\n";
        return;
    }
    if (x.chk == "" || x.rem == "") {
        cout << "Checklist and remarks required.\n";
        return;
    }
    clms[cc] = x;
    cc++;
    if (x.dec == "Approved") strcpy(itms[idx].st, "Returned");
    else strcpy(itms[idx].st, "Under Verification");
    saveAll();
    cout << "Claim processed.\n";
}

void viewClms() {
    if (cc == 0) {
        cout << "No claims.\n";
        return;
    }
    for (int i = 0; i < cc; i++) {
        clms[i].show();
    }
}

void reports() {
    int op, f = 0;
    cout << "\n1.Lost Reports 2.Found Inventory 3.Potential Matches 4.Returned 5.Unclaimed\nChoice: ";
    cin >> op;
    switch (op) {
        case 1:
            for (int i = 0; i < ic; i++)
                if (strcmp(itms[i].tp, "Lost") == 0) { itms[i].show(); f = 1; }
            break;
        case 2:
            for (int i = 0; i < ic; i++)
                if (strcmp(itms[i].tp, "Found") == 0) { itms[i].show(); f = 1; }
            break;
        case 3:
            for (int i = 0; i < ic; i++)
                if (strcmp(itms[i].st, "Potential Match") == 0) { itms[i].show(); f = 1; }
            break;
        case 4:
            for (int i = 0; i < ic; i++)
                if (strcmp(itms[i].st, "Returned") == 0) { itms[i].show(); f = 1; }
            break;
        case 5:
            for (int i = 0; i < ic; i++)
                if (strcmp(itms[i].st, "Unclaimed") == 0) { itms[i].show(); f = 1; }
            break;
        default:
            cout << "Invalid report option.\n";
            return;
    }
    if (f == 0) cout << "No records found for this report.\n";
}

int main() {
    loadAll();
    int ch;
    do {
        cout << "\n--- LOST & FOUND SYSTEM ---\n";
        cout << "1. Add Location\n2. View Locations\n3. Add User\n4. View Users\n";
        cout << "5. Register Item\n6. View Items\n7. Update Item Status\n";
        cout << "8. Search Items\n9. Find Potential Matches\n10. Process Claim/Handover\n";
        cout << "11. View Claims\n12. Reports\n0. Save & Exit\nChoice: ";
        cin >> ch;
        switch (ch) {
            case 1: addLoc(); break;
            case 2: viewLocs(); break;
            case 3: addUsr(); break;
            case 4: viewUsrs(); break;
            case 5: addItm(); break;
            case 6: viewItms(); break;
            case 7: updStat(); break;
            case 8: srchItm(); break;
            case 9: findMatch(); break;
            case 10: addClm(); break;
            case 11: viewClms(); break;
            case 12: reports(); break;
            case 0: saveAll(); cout << "Saved. Bye!\n"; break;
            default: cout << "Wrong option.\n";
        }
    } while (ch != 0);
    return 0;
}