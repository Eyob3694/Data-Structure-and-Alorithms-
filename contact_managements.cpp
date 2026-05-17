#include <iostream>
#include <fstream>
using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
    string group;

    Contact* left;
    Contact* right;
};

/* ================= STACK ================= */

struct StackNode {
    string name;
    string phone;
    StackNode* next;
};

StackNode* top = nullptr;

Contact* arr[100];


/*==================== Refine The Call =======================*/
void collectByName(Contact* root, string name, Contact* arr[], int &count) {
    if (root == nullptr) return;

    collectByName(root->left, name, arr, count);

    if (root->name == name) {
        arr[count++] = root;
    }

    collectByName(root->right, name, arr, count);
}



int selectContact(Contact* arr[], int count) {
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". "
             << arr[i]->name << " | "
             << arr[i]->phone << " | "
             << arr[i]->group << endl;
    }

    int choice;
    cout << "Select: ";
    cin >> choice;

    if (choice < 1 || choice > count)
        return -1;

    return choice - 1;
}

void push(string name, string phone) {
    StackNode* newNode = new StackNode;

    newNode->name = name;
    newNode->phone = phone;

    newNode->next = top;
    top = newNode;
}
Contact* searchBynames(Contact* root, string name) {
    if (root == nullptr) return nullptr;

    if (root->name == name)
        return root;

    Contact* left = searchBynames(root->left, name);
    if (left != nullptr) return left;

    return searchBynames(root->right, name);
}
void displayHistory() {
    StackNode* temp = top;

    cout << "\nCALL HISTORY:\n";
    while (temp != nullptr) {
        cout << temp->name << " ---- " << temp->phone << endl;
        temp = temp->next;
    }
}

/* ================= CONTACT BST ================= */

Contact* createNode(string name, string phone, string email, string group) {
    Contact* newNode = new Contact;

    newNode->name = name;
    newNode->phone = phone;
    newNode->email = email;
    newNode->group = group;

    newNode->left = nullptr;
    newNode->right = nullptr;

    return newNode;
}

bool check_duplicate(Contact* root, string phone) {
    if (root == nullptr) return false;

    if (root->phone == phone) return true;

    return check_duplicate(root->left, phone) ||
           check_duplicate(root->right, phone);
}

bool isNumberOnly(string phone) {
    if (phone.empty()) return false;

    for (char c : phone) {
        if (c < '0' || c > '9')
            return false;
    }
    return true;
}

bool isValidEmail(string email) {
    if (email.empty()) return true;   // optional field

    if (email.find('@') == string::npos) return false;

    if (email.length() < 4) return false;

    if (email.substr(email.length() - 4) != ".com") return false;

    return true;
}

Contact* insert(Contact* root, string name, string phone, string email, string group) {
    int n;

    if (root == nullptr)
        return createNode(name, phone, email, group);

    // duplicate phone check (optional logic, NOT BST logic)
    if (check_duplicate(root, phone)) {
        cout << "Duplicate phone detected.\n";
        cout << "Save anyway? 1.Yes 0.No: ";
        cin >> n;

        while (n != 1 && n != 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cin >> n;
        }

        if (n == 0) return root;
    }

    // BST RULE (ONLY NAME)
    if (name < root->name)
        root->left = insert(root->left, name, phone, email, group);

    else
        root->right = insert(root->right, name, phone, email, group);

    return root;
}
Contact* insertFromFile(Contact* root, string name, string phone, string email, string group) {
    if (root == nullptr)
        return createNode(name, phone, email, group);

    if (name < root->name)
        root->left = insertFromFile(root->left, name, phone, email, group);
    else if (name > root->name)
        root->right = insertFromFile(root->right, name, phone, email, group);

    return root;
}

/* ================= SEARCH ================= */

void searchByName(Contact* root, string target) {
    if (root == nullptr) return;

    searchByName(root->left, target);

    if (root->name == target) {
        cout << root->name << " | "
             << root->phone << " | "
             << root->email << " | "
             << root->group << endl;
    }

    searchByName(root->right, target);
}

Contact* searchByPhone(Contact* root, string phone) {
    if (root == nullptr) return nullptr;

    if (root->phone == phone)
        return root;

    Contact* left = searchByPhone(root->left, phone);
    if (left != nullptr) return left;

    return searchByPhone(root->right, phone);
}

void smartSearch(Contact* root, string input) {
    if (isNumberOnly(input)) {
        Contact* result = searchByPhone(root, input);

        if (result != nullptr) {
            cout << "Found:\n";
            cout << result->name << " | "
                 << result->phone << " | "
                 << result->email << " | "
                 << result->group << endl;
        } else {
            cout << "Not Found\n";
        }
    } else {
        cout << "Searching by name:\n";
        searchByName(root, input);
    }
}

/* ================= DISPLAY ================= */

void display(Contact* root) {
    if (root == nullptr) return;

    // Left subtree
    display(root->left);

    // Current node
    cout << "----------------------\n";
    cout << "Name  : " << root->name << endl;
    cout << "Phone : " << root->phone << endl;
    cout << "Email : " << (root->email.empty() ? "N/A" : root->email) << endl;
    cout << "Group : " << (root->group.empty() ? "N/A" : root->group) << endl;

    // Right subtree
    display(root->right);
}

/* ================= FILE ================= */

void saveToFile(Contact* root, ofstream &file) {
    if (root == nullptr) return;

    file << root->name << ","
         << root->phone << ","
         << root->email << ","
         << root->group << endl; 

    saveToFile(root->left, file);
    saveToFile(root->right, file);
}

Contact* loadFromFile(Contact* root, string filename) {
    ifstream file(filename);

    string name, phone, email, group;

    while (getline(file, name, ',')) {
        getline(file, phone, ',');
        getline(file, email, ','); 
        getline(file, group);

        root = insertFromFile(root, name, phone, email, group);
    }

    return root;
}

void updateContact(Contact* root, string name) {
    int m;
    if (root == nullptr) {
        cout << "Not found\n";
        return;
    }

    if (root->name == name) {
        cout << "Current Data:\n";
        cout << root->name << " | " << root->phone << " | " << root->email << " | " << root->group << endl;
        while(true) {
            cout<<"1. Rename"<<endl;
            cout<<"2. Update "<<endl;
            cout<<"3. Update e-mail"<<endl;
            cout<<"4. Update group"<<endl;
            cout <<"select from the number: ";
            cin>>m;
            cout<<"-----------Enter_ 0 _to_Exit---------------------"<<endl;
            switch(m) {
                case 1:
                  cout <<"Enter new Name: "; cin >> root->name;
                  break;
                case 2:
                    cout << "\nEnter new phone: ";
                    cin >> root->phone;
                    while (!isNumberOnly(root->phone)) {
                          cout << "Invalid phone. Enter digits only: ";
                    cin >>root->phone;
                    }
                    break;
                case 3:
                    cout << "Enter new group: ";
                    cin.ignore();
                    getline(cin,root->email);
                    while (!root->email.empty() && !isValidEmail(root->email)) {
                            cout << "Invalid email. Enter again or leave empty: ";
                    getline(cin, root->email);
                  }
                  break;
                case 4:
                   cout << "Group (optional): ";
                   getline(cin, root->group);
                   break;
                case 0:
                  return;
            }
       }
    }

    if (name < root->name)
        updateContact(root->left, name);
    else
        updateContact(root->right, name);
}
/* ================= DELETE ================= */

Contact* findMin(Contact* root) {
    while (root->left != nullptr)
        root = root->left;
    return root;
}

Contact* deleteByPointer(Contact* root, Contact* target) {
    if (root == nullptr) return nullptr;

    if (root == target) {

        // no child
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        }

        // one child
        if (!root->left) {
            Contact* temp = root->right;
            delete root;
            return temp;
        }

        if (!root->right) {
            Contact* temp = root->left;
            delete root;
            return temp;
        }

        // two children
        Contact* temp = findMin(root->right);

        root->name = temp->name;
        root->phone = temp->phone;
        root->email = temp->email;
        root->group = temp->group;

        root->right = deleteByPointer(root->right, temp);
    }
    else {
        root->left = deleteByPointer(root->left, target);
        root->right = deleteByPointer(root->right, target);
    }

    return root;
}

/* ================= GROUP ================= */

void displayByGroup(Contact* root, string targetGroup) {
    if (root == nullptr) return;

    displayByGroup(root->left, targetGroup);

    if (root->group == targetGroup) {
        cout << root->name << " - " << root->phone << endl;
    }

    displayByGroup(root->right, targetGroup);
}

/* ================= MAIN ================= */

int main() {
    cout << "------------CONTACT MANAGEMENT SYSTEM----------------\n";

    Contact* root = nullptr;
    root = loadFromFile(root, "contacts.txt");

    int choice;
    string name, phone, email, group, searchVar, groupName;

    while (true) {
        cout << "\n1.Add \n2.Search \n3.Delete \n4.Display \n5.Call \n6.History \n7.Update \n8.Group \n9.Save & Exit\n";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Name: "; 
            cin.ignore();
            getline(cin, name);
            while(name.empty()) {
                cout <<"Give name: ";
                getline(cin, name);
            }
            
            
            cout << "Phone: "; cin >> phone;

            while (!isNumberOnly(phone)) {
                cout << "Invalid phone. Enter digits only: ";
                cin >> phone;
            }

          cout << "Email (optional): ";
          cin.ignore();
          getline(cin, email);
          while (!email.empty() && !isValidEmail(email)) {
                    cout << "Invalid email. Enter again or leave empty: ";
                    getline(cin, email);
                  }
            
            cout << "Group (optional): ";
            getline(cin, group);

            root = insert(root, name, phone, email, group);
            break;

        case 2:
            cout << "Enter name or phone: ";
            cin >> searchVar;
            smartSearch(root, searchVar);
            break;

   case 3: {
    cout << "Enter name to delete: ";
    cin >> name;

    Contact* arr[100];
    int count = 0;

    collectByName(root, name, arr, count);

    if (count == 0) {
        cout << "Not found\n";
    }
    else if (count == 1) {
        root = deleteByPointer(root, arr[0]);
        cout << "Deleted successfully\n";
    }
    else {
        int idx = selectContact(arr, count);

        if (idx != -1) {
            root = deleteByPointer(root, arr[idx]);
            cout << "Deleted selected contact\n";
        }
    }

    break;
}
        case 4:
            display(root);  
            break;

        case 5: {
    cout << "Enter name or phone: ";
    cin >> searchVar;

    Contact* arr[100];
    int count = 0;

    if (isNumberOnly(searchVar)) {
        Contact* result = searchByPhone(root, searchVar);

        if (result != nullptr) {
            push(result->name, result->phone);
            cout << "Calling " << result->name << endl;
        } else {
            cout << "Not found\n";
        }
    }
    else {
        collectByName(root, searchVar, arr, count);

        if (count == 0) {
            cout << "No contact found\n";
        }
        else if (count == 1) {
            push(arr[0]->name, arr[0]->phone);
            cout << "Calling " << arr[0]->name << endl;
        }
        else {
            int idx = selectContact(arr, count);

            if (idx != -1) {
                push(arr[idx]->name, arr[idx]->phone);
                cout << "Calling " << arr[idx]->name << endl;
            }
        }
    }
    break;
}
        case 6:
            displayHistory();
            break;
        
        case 7:
           cout << "Enter name to update: ";
           cin >> name;
           updateContact(root, name);
           break;
        case 8:
            cout << "Group: ";
            cin >> groupName;
            displayByGroup(root, groupName);
            break;
        case 9: {
            ofstream file("contacts.txt");
            saveToFile(root, file);
            return 0;
        }
        default:
           return 0;
        }
    }
}