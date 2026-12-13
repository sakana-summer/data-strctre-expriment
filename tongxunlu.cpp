#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;

typedef struct phone
{
    char name[20];
    char birthday[20];
    char telephone[20];
    char address[50];
}phone;

typedef struct phonebook
{
    phone data;             
    struct phonebook* next; 
}phonebook;

phonebook* createPhonebook() {
    phonebook* head = new phonebook;
    head->next = NULL;
    return head;
}

void menu() {
    cout << "1. 添加联系人" << endl;
    cout << "2. 删除联系人" << endl;
    cout << "3. 查找联系人" << endl;
    cout << "4. 显示所有联系人" << endl;
    cout << "5. 退出" << endl;
}

void outputphonebook(phonebook* head) {
    phonebook* p = head->next; 
    if (p == NULL) {
        cout << "通讯录为空！" << endl;
        return;
    }

    while (p != NULL) { 
        cout << "姓名：" << p->data.name << endl;
        cout << "生日：" << p->data.birthday << endl;
        cout << "电话：" << p->data.telephone << endl;
        cout << "地址：" << p->data.address << endl;
        cout << "--------------------" << endl;
        p = p->next; 
    }
}

phonebook* serchbyname(phonebook* head, char* name)
{
    phonebook* p = head->next;
    while (p != NULL) {
        if (strcmp(p->data.name, name) == 0) {
            return p; 
        }
        p = p->next;
    }
    return NULL;
}

phonebook* serchbytelephone(phonebook* head, char* telephone)
{
    phonebook* p = head->next;
    while (p != NULL) {
        if (strcmp(p->data.telephone, telephone) == 0) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

phonebook* serchbybirthday(phonebook* head, char* birthday)
{
    phonebook* p = head->next;
    while (p != NULL) {
        if (strcmp(p->data.birthday, birthday) == 0) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

phonebook* serchbyaddress(phonebook* head, char* address)
{
    phonebook* p = head->next;
    while (p != NULL) {
        if (strcmp(p->data.address, address) == 0) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}
bool InsertContact(phonebook* head) {
    phone newContact;
    cout << "请输入联系人姓名：";
    cin >> newContact.name;
    cout << "请输入联系人生日：";
    cin >> newContact.birthday;
    cout << "请输入联系人电话：";
    cin >> newContact.telephone;
    cout << "请输入联系人地址：";
    cin >> newContact.address;
    phonebook* newNode = new phonebook;
    newNode->data = newContact; 
    newNode->next = NULL;       
    phonebook* p = head;
    while (p->next != NULL) { 
        p = p->next;
    }
    p->next = newNode; 

    cout << "添加成功" << endl;
    return true;
}

bool DeleteContact(phonebook* head, char* name) {
    phonebook* p = head; 

    while (p->next != NULL) { 
        if (strcmp(p->next->data.name, name) == 0) {
            phonebook* temp = p->next; 
            p->next = temp->next;      
            delete temp;               
            cout << "删除成功" << endl;
            return true;
        }
        p = p->next;
    }
    cout << "未找到联系人" << endl;
    return false;
}

void SearchContact(phonebook* head, char* name) {
    phonebook* contact = serchbyname(head, name);
    if (contact != NULL) {
        cout << "姓名：" << contact->data.name << endl;
        cout << "生日：" << contact->data.birthday << endl;
        cout << "电话：" << contact->data.telephone << endl;
        cout << "地址：" << contact->data.address << endl;
    }
    else {
        cout << "未找到联系人" << endl;
    }
}

void ShowAllContacts(phonebook* head) {
    outputphonebook(head);
}

void exitProgram() {
    cout << "退出程序" << endl;
    exit(0);
}

int main()
{
    phonebook* pb = createPhonebook();
    int choice;

    while (true) {
        menu();
        cout << "请输入操作选项：";
        cin >> choice;

        switch (choice) {
        case 1: {
            InsertContact(pb);
            break;
        }
        case 2: {
            char name[20];
            cout << "请输入要删除的联系人姓名：";
            cin >> name;
            DeleteContact(pb, name);
            break;
        }
        case 3: {
            char searchName[20];
            cout << "请输入要查找的联系人姓名：";
            cin >> searchName;
            SearchContact(pb, searchName);
            break;
        }
        case 4: {
            ShowAllContacts(pb);
            break;
        }
        case 5: {
            exitProgram();
            break;
        }
        default: {
            cout << "无效的操作选项，请重新输入" << endl;
            break;
        }
        }
    }
    return 0;
}