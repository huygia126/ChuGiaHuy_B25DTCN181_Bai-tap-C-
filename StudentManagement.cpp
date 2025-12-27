#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// Base class cho quản lý (sử dụng đa hình)
class IManageable {
public:
    virtual void display() = 0;
    virtual void addNew() = 0;
    virtual void deleteItem() = 0;
    virtual void update() = 0;
    virtual ~IManageable() {}
};

// Class Lớp học
class Class {
private:
    string classId;
    string className;
    string major;
    string classType; // CNTT hoặc ngoại ngữ

public:
    // Constructor
    Class() {}
    Class(string id, string name, string maj, string type) 
        : classId(id), className(name), major(maj), classType(type) {}

    // Getters
    string getClassId() const { return classId; }
    string getClassName() const { return className; }
    string getMajor() const { return major; }
    string getClassType() const { return classType; }

    // Setters
    void setClassId(string id) { classId = id; }
    void setClassName(string name) { className = name; }
    void setMajor(string maj) { major = maj; }
    void setClassType(string type) { classType = type; }

    // Hiển thị thông tin lớp
    void displayInfo() const {
        cout << "Ma lop: " << classId << endl;
        cout << "Ten lop: " << className << endl;
        cout << "Chuyen nganh: " << major << endl;
        cout << "Phan loai: " << classType << endl;
        cout << "-----------------------------------" << endl;
    }
};

// Class Sinh viên
class Student {
private:
    string studentId;
    string studentName;
    string dateOfBirth;
    string email;
    string phoneNumber;

public:
    // Constructor
    Student() {}
    Student(string id, string name, string dob, string em, string phone) 
        : studentId(id), studentName(name), dateOfBirth(dob), email(em), phoneNumber(phone) {}

    // Getters
    string getStudentId() const { return studentId; }
    string getStudentName() const { return studentName; }
    string getDateOfBirth() const { return dateOfBirth; }
    string getEmail() const { return email; }
    string getPhoneNumber() const { return phoneNumber; }

    // Setters
    void setStudentId(string id) { studentId = id; }
    void setStudentName(string name) { studentName = name; }
    void setDateOfBirth(string dob) { dateOfBirth = dob; }
    void setEmail(string em) { email = em; }
    void setPhoneNumber(string phone) { phoneNumber = phone; }

    // Hiển thị thông tin sinh viên
    void displayInfo() const {
        cout << "Ma sinh vien: " << studentId << endl;
        cout << "Ten sinh vien: " << studentName << endl;
        cout << "Ngay sinh: " << dateOfBirth << endl;
        cout << "Email: " << email << endl;
        cout << "So dien thoai: " << phoneNumber << endl;
        cout << "-----------------------------------" << endl;
    }
};

// Class quản lý lớp học (kế thừa và đa hình)
class ClassManager : public IManageable {
private:
    vector<Class> classes;

public:
    // Hiển thị danh sách lớp học
    void display() override {
        if (classes.empty()) {
            cout << "\nDanh sach lop hoc trong!\n" << endl;
            return;
        }
        cout << "\n========== DANH SACH LOP HOC ==========" << endl;
        for (size_t i = 0; i < classes.size(); i++) {
            cout << "Lop thu " << (i + 1) << ":" << endl;
            classes[i].displayInfo();
        }
    }

    // Thêm lớp học mới
    void addNew() override {
        string id, name, major, type;
        cout << "\n========== THEM LOP HOC MOI ==========" << endl;
        cout << "Nhap ma lop: ";
        cin.ignore();
        getline(cin, id);
        
        // Kiểm tra mã lớp đã tồn tại chưa
        for (const auto& c : classes) {
            if (c.getClassId() == id) {
                cout << "Ma lop đa ton tai!" << endl;
                return;
            }
        }

        cout << "Nhap ten lop: ";
        getline(cin, name);
        cout << "Nhap chuyen nganh: ";
        getline(cin, major);
        cout << "Nhap phan loai (CNTT/ngoai ngu): ";
        getline(cin, type);

        classes.push_back(Class(id, name, major, type));
        cout << "Them lop hoc thanh cong!" << endl;
    }

    // Xóa lớp học
    void deleteItem() override {
        if (classes.empty()) {
            cout << "\nDanh sach lop hoc trong!" << endl;
            return;
        }

        string id;
        cout << "\n========== XOA LOP HOC ==========" << endl;
        cout << "Nhap ma lop can xoa: ";
        cin.ignore();
        getline(cin, id);

        auto it = find_if(classes.begin(), classes.end(), 
            [&id](const Class& c) { return c.getClassId() == id; });

        if (it != classes.end()) {
            classes.erase(it);
            cout << "Xoa lop hoc thanh cong!" << endl;
        } else {
            cout << "Khong tim thay lop hoc voi ma: " << id << endl;
        }
    }

    // Cập nhật lớp học
    void update() override {
        if (classes.empty()) {
            cout << "\nDanh sach lop hoc trong!" << endl;
            return;
        }

        string id;
        cout << "\n========== CAP NHAT LOP HOC ==========" << endl;
        cout << "Nhap ma lop can cap nhat: ";
        cin.ignore();
        getline(cin, id);

        auto it = find_if(classes.begin(), classes.end(), 
            [&id](const Class& c) { return c.getClassId() == id; });

        if (it != classes.end()) {
            string name, major, type;
            cout << "Nhap ten lop moi: ";
            getline(cin, name);
            cout << "Nhap chuyen nganh moi: ";
            getline(cin, major);
            cout << "Nhap phan loai moi (CNTT/ngoai ngu): ";
            getline(cin, type);

            it->setClassName(name);
            it->setMajor(major);
            it->setClassType(type);
            cout << "Cap nhat lop hoc thanh cong!" << endl;
        } else {
            cout << "Khong tim thay lop hoc voi ma: " << id << endl;
        }
    }
};

// Class quản lý sinh viên (kế thừa và đa hình)
class StudentManager : public IManageable {
private:
    vector<Student> students;

public:
    // Hiển thị danh sách sinh viên
    void display() override {
        if (students.empty()) {
            cout << "\nDanh sach sinh viên trong!\n" << endl;
            return;
        }
        cout << "\n========== DANH SACH SINH VIEN ==========" << endl;
        for (size_t i = 0; i < students.size(); i++) {
            cout << "Sinh vien thu " << (i + 1) << ":" << endl;
            students[i].displayInfo();
        }
    }

    // Thêm sinh viên mới
    void addNew() override {
        string id, name, dob, email, phone;
        cout << "\n========== THEM SINH VIEN MOI ==========" << endl;
        cout << "Nhap ma sinh vien: ";
        cin.ignore();
        getline(cin, id);
        
        // Kiểm tra mã sinh viên đã tồn tại chưa
        for (const auto& s : students) {
            if (s.getStudentId() == id) {
                cout << "Ma sinh vien da ton tai!" << endl;
                return;
            }
        }

        cout << "Nhap ten sinh vien: ";
        getline(cin, name);
        cout << "Nhap ngay sinh: ";
        getline(cin, dob);
        cout << "Nhap email: ";
        getline(cin, email);
        cout << "Nhap so dien thoai: ";
        getline(cin, phone);

        students.push_back(Student(id, name, dob, email, phone));
        cout << "Them sinh vien thanh cong!" << endl;
    }

    // Xóa sinh viên
    void deleteItem() override {
        if (students.empty()) {
            cout << "\nDanh sach sinh vien trong!" << endl;
            return;
        }

        string id;
        cout << "\n========== XÓA SINH VIÊN ==========" << endl;
        cout << "Nhap ma sinh vien can xoa: ";
        cin.ignore();
        getline(cin, id);

        auto it = find_if(students.begin(), students.end(), 
            [&id](const Student& s) { return s.getStudentId() == id; });

        if (it != students.end()) {
            students.erase(it);
            cout << "Xoa sinh vien thanh cong!" << endl;
        } else {
            cout << "Khong tim thay sinh vien với ma: " << id << endl;
        }
    }

    // Cập nhật sinh viên
    void update() override {
        if (students.empty()) {
            cout << "\nDanh sach sinh vien trống!" << endl;
            return;
        }

        string id;
        cout << "\n========== CAP NHAT SINH VIEN ==========" << endl;
        cout << "Nhap ma sinh vien can cap nhat: ";
        cin.ignore();
        getline(cin, id);

        auto it = find_if(students.begin(), students.end(), 
            [&id](const Student& s) { return s.getStudentId() == id; });

        if (it != students.end()) {
            string name, dob, email, phone;
            cout << "Nhap ten sinh vien moi: ";
            getline(cin, name);
            cout << "Nhap ngay sinh moi: ";
            getline(cin, dob);
            cout << "Nhap email moi: ";
            getline(cin, email);
            cout << "Nhap so dien thoai moi: ";
            getline(cin, phone);

            it->setStudentName(name);
            it->setDateOfBirth(dob);
            it->setEmail(email);
            it->setPhoneNumber(phone);
            cout << "Cap nhat sinh vien thanh cong!" << endl;
        } else {
            cout << "Khong tim thay sinh vien voi ma: " << id << endl;
        }
    }
};

// Hàm hiển thị menu con và xử lý (sử dụng đa hình)
void showSubMenu(IManageable* manager, const string& objectName) {
    int choice;
    do {
        cout << "\n========== QUAN LY " << objectName << " ==========" << endl;
        cout << "1. Hien thi" << endl;
        cout << "2. Them moi" << endl;
        cout << "3. Xoa" << endl;
        cout << "4. Cap nhat" << endl;
        cout << "0. Quay lai menu chinh" << endl;
        cout << "Chon chuc nang: ";
        cin >> choice;

        switch (choice) {
            case 1:
                manager->display();
                break;
            case 2:
                manager->addNew();
                break;
            case 3:
                manager->deleteItem();
                break;
            case 4:
                manager->update();
                break;
            case 0:
                cout << "Quay lai menu chinh..." << endl;
                break;
            default:
                cout << "Lua chon khong hop le!" << endl;
        }
    } while (choice != 0);
}

// Hàm main
int main() {
    ClassManager classManager;
    StudentManager studentManager;
    int choice;

    cout << "========================================" << endl;
    cout << "   HE THONG QUAN LY SINH VIEN" << endl;
    cout << "         RIKKEI EDU" << endl;
    cout << "========================================" << endl;

    do {
        cout << "\n========== MENU CHINH ==========" << endl;
        cout << "1. Quan ly lop hoc" << endl;
        cout << "2. Quan ly sinh vien" << endl;
        cout << "0. Thoat" << endl;
        cout << "Chon chuc nang: ";
        cin >> choice;

        switch (choice) {
            case 1:
                showSubMenu(&classManager, "LOP HOC");
                break;
            case 2:
                showSubMenu(&studentManager, "SINH VIEN");
                break;
            case 0:
                cout << "Cam on cau da su dung he thong!" << endl;
                break;
            default:
                cout << "Lua chon ko hop le!" << endl;
        }
    } while (choice != 0);

    return 0;
}

