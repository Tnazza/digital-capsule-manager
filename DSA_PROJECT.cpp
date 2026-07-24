#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX = 100;

struct Capsule {
	string title, message, category, password;
	int expiry;
	Capsule* next;
};

class CapsuleList {
public:
	Capsule* head;
	Capsule* deletedStack[MAX];
	int deletedTop;

	CapsuleList() {
		head = nullptr;
		deletedTop = -1;
	}

	void addCapsule(string t, string m, int e, string cat = "", string pass = "") {
		Capsule* newNode = new Capsule{ t, m, cat, pass, e, head };
		head = newNode;
	}

	void deleteByTitleDirect(string t) {
		Capsule* curr = head;
		Capsule* prev = nullptr;
		while (curr) {
			if (curr->title == t) {
				if (prev) prev->next = curr->next;
				else head = curr->next;
				delete curr;
				return;
			}
			prev = curr;
			curr = curr->next;
		}
	}

	void displayAll() {
		Capsule* temp = head;
		cout << "\n--- All Capsules ---\n";
		while (temp) {
			cout << "Title: " << temp->title << ", Message: " << temp->message << ", Expiry: " << temp->expiry;
			if (!temp->category.empty()) cout << ", Category: " << temp->category;
			if (!temp->password.empty()) cout << ", Password Protected";
			cout << endl;
			temp = temp->next;
		}
	}

	bool deleteByKeyword(string key) {
		Capsule* curr = head;
		Capsule* prev = nullptr;
		while (curr) {
			if (curr->title.find(key) != string::npos || curr->message.find(key) != string::npos) {
				Capsule* backup = new Capsule(*curr);
				if (deletedTop < MAX - 1) {
					deletedStack[++deletedTop] = backup;
				}
				if (prev) prev->next = curr->next;
				else head = curr->next;
				delete curr;
				cout << "Deleted capsule with keyword: " << key << endl;
				return true;
			}
			prev = curr;
			curr = curr->next;
		}
		return false;
	}

	bool deleteByTitle(string t) {
		Capsule* curr = head;
		Capsule* prev = nullptr;
		while (curr) {
			if (curr->title == t) {
				Capsule* backup = new Capsule(*curr);
				if (deletedTop < MAX - 1) {
					deletedStack[++deletedTop] = backup;
				}
				if (prev) prev->next = curr->next;
				else head = curr->next;
				delete curr;
				return true;
			}
			prev = curr;
			curr = curr->next;
		}
		return false;
	}

	void restoreLastDeleted() {
		if (deletedTop >= 0) {
			Capsule* node = new Capsule(*deletedStack[deletedTop--]);
			node->next = head;
			head = node;
			cout << "Undo: Restored capsule titled '" << node->title << "'\n";
		}
		else {
			cout << "Nothing to undo.\n";
		}
	}

	void exportToFile(string filename) {
		ofstream fout(filename);
		Capsule* temp = head;
		while (temp) {
			fout << temp->title << "," << temp->message << "," << temp->expiry << "," << temp->category << "," << temp->password << endl;
			temp = temp->next;
		}
		fout.close();
	}

	bool importFromFile(string filename) {
		ifstream fin(filename);
		if (!fin) {
			cout << "File '" << filename << "' not found.\n";
			return false;
		}
		string t, m, cat, pass, expiryStr;
		int count = 0;
		while (getline(fin, t, ',') && getline(fin, m, ',') && getline(fin, expiryStr, ',') && getline(fin, cat, ',') && getline(fin, pass)) {
			int e = stoi(expiryStr);
			addCapsule(t, m, e, cat, pass);
			count++;
		}
		fin.close();
		if (count == 0)
			cout << "File loaded but no capsules were found.\n";
		else
			cout << count << " capsules imported successfully from " << filename << ".\n";
		return true;
	}

};

struct Action {
	string type;    
	Capsule capsule; 
};

class ActionStack {
	Action stack[MAX];
	int top;
public:
	ActionStack() : top(-1) {}
	bool isEmpty() { return top == -1; }
	bool isFull() { return top == MAX - 1; }
	void push(const Action& act) {
		if (!isFull()) stack[++top] = act;
	}
	Action pop() {
		if (!isEmpty()) return stack[top--];
		return Action{ "", Capsule{} };
	}
	void printLog() {
		cout << "\n--- Action Log ---\n";
		for (int i = 0; i <= top; ++i)
			cout << stack[i].type << ": " << stack[i].capsule.title << endl;
	}
};

struct QNode {
	Capsule* data;
	QNode* next;
};

class ExpiryQueue {
	QNode* front, *rear;
public:
	ExpiryQueue() { front = rear = nullptr; }

	void enqueue(Capsule* c) {
		QNode* temp = new QNode{ c, nullptr };
		if (!rear) front = rear = temp;
		else rear = rear->next = temp;
	}

	void expireCapsules(int currentTime, CapsuleList& list) {
		cout << "\n--- Expired Capsules ---\n";
		QNode* prev = nullptr;
		QNode* curr = front;

		while (curr) {
			if (curr->data->expiry <= currentTime) {
				cout << "Expired: " << curr->data->title << endl;
				list.deleteByTitle(curr->data->title);

				if (curr == front) {
					front = front->next;
					delete curr;
					curr = front;
					if (!front) rear = nullptr;
				}
				else {
					prev->next = curr->next;
					delete curr;
					curr = prev->next;
					if (!curr) rear = prev;
				}
			}
			else {
				prev = curr;
				curr = curr->next;
			}
		}
	}
};

struct BSTNode {
	Capsule* data;
	BSTNode* left, *right;
};

class CapsuleBST {
public:
	BSTNode* root;
	CapsuleBST() { root = nullptr; }

	BSTNode* insert(BSTNode* node, Capsule* cap) {
		if (!node) return new BSTNode{ cap, nullptr, nullptr };
		if (cap->title < node->data->title)
			node->left = insert(node->left, cap);
		else
			node->right = insert(node->right, cap);
		return node;
	}

	void insertCapsule(Capsule* cap) {
		root = insert(root, cap);
	}

	Capsule* search(BSTNode* node, string t) {
		if (!node) return nullptr;
		if (node->data->title == t) return node->data;
		if (t < node->data->title) return search(node->left, t);
		return search(node->right, t);
	}
};

void mainMenu(CapsuleList& list, CapsuleBST& bst, ExpiryQueue& queue, ActionStack& undo, ActionStack& redo, int& virtualTime) {
	while (true) {
		cout << "\n========================================\n";
		cout << "          * TIME CAPSULE MANAGER *       \n";
		cout << "========================================\n";
		cout << "* Press |1| to Add Capsule\n";
		cout << "* Press |2| to View All Capsules\n";
		cout << "* Press |3| to Search Capsule by Title\n";
		cout << "* Press |4| to Advance Time\n";
		cout << "* Press |5| to Delete Capsule by Keyword\n";
		cout << "* Press |6| to Undo Last Action\n";
		cout << "* Press |7| to Redo Last Action\n";
		cout << "* Press |8| to Export Capsules to File\n";
		cout << "* Press |9| to View Action Log\n";
		cout << "* Press |10| to Exit\n";
		cout << "----------------------------------------\n";
		cout << "Choose your option: ";

		int choice;
		cin >> choice;
		cin.ignore();

		if (choice == 1) {
			string t, m, cat, pass;
			int e;
			cout << "Title: "; getline(cin, t);
			cout << "Message: "; getline(cin, m);
			cout << "Expiry Level: "; cin >> e; cin.ignore();
			cout << "Category (optional): "; getline(cin, cat);
			cout << "Password (optional): "; getline(cin, pass);

			list.addCapsule(t, m, e, cat, pass);
			Capsule* newCap = list.head;
			queue.enqueue(newCap);
			bst.insertCapsule(newCap);

			undo.push({ "ADD", *newCap });
			while (!redo.isEmpty()) redo.pop();

			cout << "\n>>> Capsule added successfully.\n";
		}
		else if (choice == 2) {
			if (!list.head) cout << "\n>>> No capsules to display.\n";
			else list.displayAll();
		}
		else if (choice == 3) {
			string t;
			cout << "Enter Title to Search: "; getline(cin, t);
			Capsule* found = bst.search(bst.root, t);
			if (found) cout << "\n>>> Found: " << found->title << " | " << found->message << endl;
			else cout << "\n>>> Capsule not found.\n";
		}
		else if (choice == 4) {
			cout << "Advance Time by: ";
			int inc; cin >> inc;
			virtualTime += inc;
			queue.expireCapsules(virtualTime, list);
			cout << "\n>>> Time advanced to: " << virtualTime << endl;
		}
		else if (choice == 5) {
			string key;
			cout << "Keyword to Delete: "; getline(cin, key);
			Capsule* deletedCapsule = nullptr;
			Capsule* curr = list.head;
			while (curr) {
				if (curr->title.find(key) != string::npos || curr->message.find(key) != string::npos) {
					deletedCapsule = new Capsule(*curr);
					break;
				}
				curr = curr->next;
			}
			if (deletedCapsule && list.deleteByKeyword(key)) {
				undo.push({ "DELETE", *deletedCapsule });
				while (!redo.isEmpty()) redo.pop();
				cout << "\n>>> Capsule deleted with keyword: " << key << endl;
			}
			else cout << "\n>>> No matching capsule found.\n";
		}
		else if (choice == 6) {  // Undo
			if (!undo.isEmpty()) {
				Action action = undo.pop();
				if (action.type == "ADD") {
					list.deleteByTitleDirect(action.capsule.title);
					redo.push({ "ADD", action.capsule });
					cout << "\n>>> Undo: Removed capsule '" << action.capsule.title << "'\n";
				}
				else if (action.type == "DELETE") {
					list.addCapsule(action.capsule.title, action.capsule.message, action.capsule.expiry,
						action.capsule.category, action.capsule.password);
					redo.push({ "DELETE", action.capsule });
					cout << "\n>>> Undo: Restored capsule '" << action.capsule.title << "'\n";
				}
			}
			else cout << "\n>>> Nothing to undo.\n";
		}
		else if (choice == 7) {  // Redo
			if (!redo.isEmpty()) {
				Action action = redo.pop();
				if (action.type == "ADD") {
					list.addCapsule(action.capsule.title, action.capsule.message, action.capsule.expiry,
						action.capsule.category, action.capsule.password);
					undo.push({ "ADD", action.capsule });
					cout << "\n>>> Redo: Added capsule '" << action.capsule.title << "'\n";
				}
				else if (action.type == "DELETE") {
					list.deleteByTitleDirect(action.capsule.title);
					undo.push({ "DELETE", action.capsule });
					cout << "\n>>> Redo: Deleted capsule '" << action.capsule.title << "'\n";
				}
			}
			else cout << "\n>>> Nothing to redo.\n";
		}
		else if (choice == 8) {
			list.exportToFile("capsuleFile.txt");
			cout << "\n>>> Capsules exported to capsuleFile.txt\n";
		}
		else if (choice == 9) {
			undo.printLog();
		}
		else if (choice == 10) {
			cout << "\n>>> Done successfully. Exiting...\n";
			break;
		}
		else {
			cout << "\n>>> Invalid choice. Try again.\n";
		}
	}
}



int main() {
	CapsuleList list;
	CapsuleBST bst;
	ExpiryQueue queue;
	ActionStack undo, redo;

	int virtualTime = 0;

	cout << "\n========================================\n";
	cout << "       Welcome to Time Capsule Manager       \n";
	cout << "========================================\n";
	cout << "Please choose an option:\n";
	cout << " * Press |1| Import Capsules from File\n";
	cout << " * Press |2| Add Manually\n";
	cout << "----------------------------------------\n";
	cout << "Your choice: ";

	int opt;
	cin >> opt;
	cin.ignore();

	if (opt == 1) {
		string fileName;
		bool loaded = false;
		while (!loaded) {
			cout << "Enter file name : ";
			getline(cin, fileName);
			loaded = list.importFromFile(fileName);
		}

		Capsule* temp = list.head;
		while (temp) {
			bst.insertCapsule(temp);
			queue.enqueue(temp);
			temp = temp->next;
		}
		cout << "\n>>> Capsules imported successfully.\n";
	}
	else if (opt == 2) {
		cout << "\n>>> Starting with an empty capsule list.\n";
	}
	else {
		cout << "\n>>> Invalid option. Starting fresh by default.\n";
	}

	mainMenu(list, bst, queue, undo, redo, virtualTime);

	return 0;
}

