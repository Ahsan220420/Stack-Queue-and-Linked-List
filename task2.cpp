#include <iostream>
#include <string>

struct StudentNode {
    int rollNo;
    std::string name;
    double marks;
    StudentNode* next;

    StudentNode(int r, std::string n, double m) {
        rollNo = r;
        name = n;
        marks = m;
        next = nullptr;
    }
};

class StudentManagementSystem {
private:
    StudentNode* head;

public:
    StudentManagementSystem() {
        head = nullptr;
    }

    void insertAtBeginning(int rollNo, std::string name, double marks) {
        StudentNode* newNode = new StudentNode(rollNo, name, marks);
        newNode->next = head;
        head = newNode;
    }

    void insertAtEnd(int rollNo, std::string name, double marks) {
        StudentNode* newNode = new StudentNode(rollNo, name, marks);
        if (!head) {
            head = newNode;
            return;
        }
        StudentNode* temp = head;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    void insertAfterRoll(int targetRoll, int rollNo, std::string name, double marks) {
        StudentNode* temp = head;
        while (temp && temp->rollNo != targetRoll) {
            temp = temp->next;
        }
        if (!temp) {
            std::cout << "Error: Roll number " << targetRoll << " not found.\n";
            return;
        }
        StudentNode* newNode = new StudentNode(rollNo, name, marks);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void deleteRecord(int rollNo) {
        if (!head) {
            std::cout << "Error: List is empty.\n";
            return;
        }
        if (head->rollNo == rollNo) {
            StudentNode* temp = head;
            head = head->next;
            delete temp;
            std::cout << "Record deleted successfully.\n";
            return;
        }
        StudentNode* prev = nullptr;
        StudentNode* curr = head;
        while (curr && curr->rollNo != rollNo) {
            prev = curr;
            curr = curr->next;
        }
        if (!curr) {
            std::cout << "Error: Student record not found.\n";
            return;
        }
        prev->next = curr->next;
        delete curr;
        std::cout << "Record deleted successfully.\n";
    }

    void displayRecords() {
        if (!head) {
            std::cout << "No student records available.\n";
            return;
        }
        std::cout << "Roll No\t\tName\t\tMarks\n";
        std::cout << "-------------------------------------\n";
        StudentNode* temp = head;
        while (temp) {
            std::cout << temp->rollNo << "\t\t" << temp->name << "\t\t" << temp->marks << "\n";
            temp = temp->next;
        }
    }

    StudentNode* searchStudent(int rollNo) {
        StudentNode* temp = head;
        while (temp) {
            if (temp->rollNo == rollNo) {
                std::cout << "Found - Roll No: " << temp->rollNo 
                          << ", Name: " << temp->name 
                          << ", Marks: " << temp->marks << "\n";
                return temp;
            }
            temp = temp->next;
        }
        std::cout << "Error: Student not found.\n";
        return nullptr;
    }

    void updateStudent(int rollNo, std::string newName, double newMarks) {
        StudentNode* student = searchStudent(rollNo);
        if (student) {
            if (newName != "") {
                student->name = newName;
            }
            if (newMarks >= 0) {
                student->marks = newMarks;
            }
            std::cout << "Record updated successfully.\n";
        }
    }

    void calculateStatistics() {
        if (!head) {
            std::cout << "No records available to calculate statistics.\n";
            return;
        }
        double highest = head->marks;
        double lowest = head->marks;
        double total = 0;
        int count = 0;
        StudentNode* temp = head;
        while (temp) {
            if (temp->marks > highest) highest = temp->marks;
            if (temp->marks < lowest) lowest = temp->marks;
            total += temp->marks;
            count++;
            temp = temp->next;
        }
        std::cout << "Highest Marks: " << highest << "\n";
        std::cout << "Lowest Marks: " << lowest << "\n";
        std::cout << "Average Marks: " << (total / count) << "\n";
    }

    ~StudentManagementSystem() {
        while (head) {
            StudentNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    StudentManagementSystem sms;
    int choice;
    while (true) {
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Insert Student\n";
        std::cout << "2. Delete Student\n";
        std::cout << "3. Display All Records\n";
        std::cout << "4. Search Student\n";
        std::cout << "5. Update Student\n";
        std::cout << "6. Show Statistics\n";
        std::cout << "7. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            int roll, pos;
            std::string name;
            double marks;
            std::cout << "Enter Roll No: ";
            std::cin >> roll;
            std::cout << "Enter Name: ";
            std::cin >> name;
            std::cout << "Enter Marks: ";
            std::cin >> marks;
            std::cout << "Position: 1. Beginning  2. End  3. After specific Roll No: ";
            std::cin >> pos;
            if (pos == 1) sms.insertAtBeginning(roll, name, marks);
            else if (pos == 2) sms.insertAtEnd(roll, name, marks);
            else if (pos == 3) {
                int t_roll;
                std::cout << "Enter target Roll No: ";
                std::cin >> t_roll;
                sms.insertAfterRoll(t_roll, roll, name, marks);
            }
        } else if (choice == 2) {
            int roll;
            std::cout << "Enter Roll No to delete: ";
            std::cin >> roll;
            sms.deleteRecord(roll);
        } else if (choice == 3) {
            sms.displayRecords();
        } else if (choice == 4) {
            int roll;
            std::cout << "Enter Roll No to search: ";
            std::cin >> roll;
            sms.searchStudent(roll);
        } else if (choice == 5) {
            int roll;
            std::string name;
            double marks;
            std::cout << "Enter Roll No to update: ";
            std::cin >> roll;
            std::cout << "Enter new Name (or '.' to skip): ";
            std::cin >> name;
            std::cout << "Enter new Marks (or -1 to skip): ";
            std::cin >> marks;
            sms.updateStudent(roll, name == "." ? "" : name, marks);
        } else if (choice == 6) {
            sms.calculateStatistics();
        } else if (choice == 7) {
            break;
        } else {
            std::cout << "Invalid Choice!\n";
        }
    }
    return 0;
}