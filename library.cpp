#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <queue>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool available;
    int issuedTo;
};

struct Member {
    int id;
    string name;
    string contact;
};

vector<Book> books;
vector<Member> members;
unordered_map<int, queue<int>> waitingList;
vector<string> actions;

void logAction(const string &s){ actions.push_back(s); }

void addBook(){
    Book b;
    cout << "\nEnter Book ID: ";
    cin >> b.id;
    cout << "Enter Title: ";
    cin.ignore();
    getline(cin, b.title);
    cout << "Enter Author: ";
    getline(cin, b.author);
    b.available = true;
    b.issuedTo = -1;
    books.push_back(b);
    logAction("Added book ID: " + to_string(b.id));
    cout << "Book added.\n";
}

void displayBooks(){
    cout << "\n--- Books ---\n";
    for(auto &b: books){
        cout << "ID: " << b.id << " | Title: " << b.title << " | Author: " << b.author
             << " | Available: " << (b.available? "Yes":"No");
        if(!b.available) cout << " | IssuedTo: " << b.issuedTo;
        cout << "\n";
    }
}

void addMember(){
    Member m;
    cout << "\nEnter Member ID: ";
    cin >> m.id;
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, m.name);
    cout << "Enter Contact: ";
    getline(cin, m.contact);
    members.push_back(m);
    logAction("Added member ID: " + to_string(m.id));
    cout << "Member added.\n";
}

void displayMembers(){
    cout << "\n--- Members ---\n";
    for(auto &m: members){
        cout << "ID: " << m.id << " | Name: " << m.name << " | Contact: " << m.contact << "\n";
    }
}

Book* findBookById(int id){
    for(auto &b: books) if(b.id==id) return &b;
    return nullptr;
}

Member* findMemberById(int id){
    for(auto &m: members) if(m.id==id) return &m;
    return nullptr;
}

void searchBook(){
    int id;
    cout << "\nEnter Book ID to search: ";
    cin >> id;
    Book* b = findBookById(id);
    if(b){
        cout << "ID: " << b->id << " | Title: " << b->title << " | Author: " << b->author
             << " | Available: " << (b->available? "Yes":"No");
        if(!b->available) cout << " | IssuedTo: " << b->issuedTo;
        cout << "\n";
        logAction("Searched book ID: " + to_string(id));
    } else {
        cout << "Book not found.\n";
    }
}

void updateBook(){
    int id;
    cout << "\nEnter Book ID to update: ";
    cin >> id;
    Book* b = findBookById(id);
    if(b){
        cout << "Enter new Title: ";
        cin.ignore();
        getline(cin, b->title);
        cout << "Enter new Author: ";
        getline(cin, b->author);
        logAction("Updated book ID: " + to_string(id));
        cout << "Book updated.\n";
    } else {
        cout << "Book not found.\n";
    }
}

void removeBook(){
    int id;
    cout << "\nEnter Book ID to delete: ";
    cin >> id;
    for(size_t i=0;i<books.size();++i){
        if(books[i].id==id){
            books.erase(books.begin()+i);
            waitingList.erase(id);
            logAction("Deleted book ID: " + to_string(id));
            cout << "Book deleted.\n";
            return;
        }
    }
    cout << "Book not found.\n";
}

void issueBook(){
    int bid, mid;
    cout << "\nEnter Book ID to issue: ";
    cin >> bid;
    Book* b = findBookById(bid);
    if(!b){ cout << "Book not found.\n"; return; }
    cout << "Enter Member ID: ";
    cin >> mid;
    Member* m = findMemberById(mid);
    if(!m){ cout << "Member not found.\n"; return; }
    if(b->available){
        b->available = false;
        b->issuedTo = mid;
        logAction("Issued book ID " + to_string(bid) + " to member ID " + to_string(mid));
        cout << "Book issued to member.\n";
    } else {
        waitingList[bid].push(mid);
        logAction("Member ID " + to_string(mid) + " added to waiting list for book ID " + to_string(bid));
        cout << "Book not available. Member added to waiting list.\n";
    }
}

void returnBook(){
    int bid;
    cout << "\nEnter Book ID to return: ";
    cin >> bid;
    Book* b = findBookById(bid);
    if(!b){ cout << "Book not found.\n"; return; }
    if(b->available){
        cout << "Book is already available in library.\n";
        return;
    }
    int prevHolder = b->issuedTo;
    if(waitingList.count(bid) && !waitingList[bid].empty()){
        int nextMember = waitingList[bid].front();
        waitingList[bid].pop();
        b->issuedTo = nextMember;
        b->available = false;
        logAction("Returned book ID " + to_string(bid) + " and auto-issued to member ID " + to_string(nextMember));
        cout << "Book returned and issued to next waiting member (ID " << nextMember << ").\n";
    } else {
        b->available = true;
        b->issuedTo = -1;
        logAction("Returned book ID " + to_string(bid) + " from member ID " + to_string(prevHolder));
        cout << "Book returned and now available.\n";
    }
}

void requestBook(){
    int bid, mid;
    cout << "\nEnter Book ID to request: ";
    cin >> bid;
    Book* b = findBookById(bid);
    if(!b){ cout << "Book not found.\n"; return; }
    cout << "Enter Member ID: ";
    cin >> mid;
    Member* m = findMemberById(mid);
    if(!m){ cout << "Member not found.\n"; return; }
    waitingList[bid].push(mid);
    logAction("Member ID " + to_string(mid) + " requested book ID " + to_string(bid));
    cout << "Request placed. You are in waiting list position " << waitingList[bid].size() << ".\n";
}

void showWaitingList(){
    cout << "\n--- Waiting Lists ---\n";
    for(auto &p : waitingList){
        cout << "Book ID " << p.first << " : ";
        queue<int> q = p.second;
        while(!q.empty()){
            cout << q.front();
            q.pop();
            if(!q.empty()) cout << " -> ";
        }
        cout << "\n";
    }
}

void sortBooks(){
    int choice;
    cout << "\nSort Books By:\n1. ID\n2. Title\n3. Author\nChoose: ";
    cin >> choice;
    if(choice==1) sort(books.begin(), books.end(), [](const Book &a,const Book &b){ return a.id < b.id; });
    else if(choice==2) sort(books.begin(), books.end(), [](const Book &a,const Book &b){ return a.title < b.title; });
    else if(choice==3) sort(books.begin(), books.end(), [](const Book &a,const Book &b){ return a.author < b.author; });
    else { cout << "Invalid option.\n"; return; }
    logAction("Sorted books");
    cout << "Books sorted.\n";
}

void showActions(){
    cout << "\n--- Recent Actions ---\n";
    for(auto &s: actions) cout << s << "\n";
}

int main(){
    int choice;
    while(true){
        cout << "\n=============================\n";
        cout << " LIBRARY MANAGEMENT SYSTEM\n";
        cout << "=============================\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search Book\n";
        cout << "4. Update Book\n";
        cout << "5. Delete Book\n";
        cout << "6. Add Member\n";
        cout << "7. Display Members\n";
        cout << "8. Issue Book\n";
        cout << "9. Return Book\n";
        cout << "10. Request Book (Waiting List)\n";
        cout << "11. Show Waiting Lists\n";
        cout << "12. Sort Books\n";
        cout << "13. Recent Actions\n";
        cout << "14. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;
        switch(choice){
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: updateBook(); break;
            case 5: removeBook(); break;
            case 6: addMember(); break;
            case 7: displayMembers(); break;
            case 8: issueBook(); break;
            case 9: returnBook(); break;
            case 10: requestBook(); break;
            case 11: showWaitingList(); break;
            case 12: sortBooks(); break;
            case 13: showActions(); break;
            case 14: return 0;
            default: cout << "Invalid choice.\n";
        }
    }
    return 0;
}